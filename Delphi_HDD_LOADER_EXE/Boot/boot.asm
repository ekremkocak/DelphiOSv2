[org 0x7C00]
[bits 16]

jmp boot

oem_identifier:      	db "ECDER OS"
bytes_per_sector:    	dw 512
sectors_per_cluster: 	db 1
reserved_sectors:    	dw 32   			
num_of_fats:         	db 2    			
num_of_dir_entries:  	dw 0	  			
total_sectors:       	dw 0					
media_descriptor:    	db 0xF8
sectors_per_fat:     	dw 0
sectors_per_track:   	dw 32
num_of_heads:        	dw 64
hidden_sectors:      	dd 0
large_sector: 			dd 0x00020000 

ebpb_sectors_per_fat:	dd 0x000003F1
ebpb_flags:				dw 0
version:				dw 0
root_start:				dd 2
info_sector:			dw 1
backup_sector:			dw 6
reserved_bytes: 		times 12 db 0
drive_number: 			db 0x80
reserved:				db 0
signature:				db 0x29
vol_id:					dd 0
vol_label:				db "ECO OS BOOT"
sys_id:					db "FAT32   "

;STAGE2_NAME db "STAGE2  BIN"
KERNEL_NAME db "KERNEL  SYS"
FOUND_CLUSTER: dw 0   ; Bulunan Dosyanýn Cluster Numarasý
FILE_SIZE: dd 0       ; Dosya Boyutu
IMAGE_RMODE_BASE equ 0x9000
IMAGE_RMODE_SIZE  equ 0x9004 
IMAGE_PMODE_BASE dd 0 ;
IMAGE_PMODE_SIZE dd 0

%include "disk.asm"
;%include "String.asm"
%include "gdt.asm"

boot:
	mov bp, 0x8000
	mov sp, bp
	mov ax, 0
	mov ds, ax
	mov [drive_number], dl

	; FAT32'nin FAT tablo baþlangýcýný bul
	mov ax, [ebpb_sectors_per_fat]
	mov bx, 2
	mul bx
	xor bx, bx
	add ax, [reserved_sectors]
	add ax, [hidden_sectors]

	; Root Directory'yi oku
	mov [dap_lba_lo], ax
	mov word [dap_sector_count], 1
	mov bx, IMAGE_RMODE_BASE
	mov word [dap_offset], IMAGE_RMODE_BASE
	call read_sectors_lba

	
 
    mov cx, 512 / 32 
	mov di, IMAGE_RMODE_BASE

searchRoot:
    push    cx
    mov     cx, 0x000b
    mov     si, KERNEL_NAME
    push    di
    rep cmpsb
    pop     di
   je      .file_found
    pop     cx
    add     di, 0x0020
    loop    searchRoot
   jmp     .error

.error:
	;mov si, msg_not_found
	;call print_string
	hlt

.file_found:
    mov bx, di          ; BX, doðru dizin giriþini iþaret etmeli
    add bx, 0x1A
    mov ax, word [bx]      ; Cluster LOW
    mov dx, word [bx+0x14] ; Cluster HIGH
    shl dx, 16             ; High kýsmýný yukarý kaydýr
    or ax, dx              ; AX = Tam cluster numarasý
    mov [FOUND_CLUSTER], ax
   ; Cluster'ý Sektör Numarasýna Çevir
    call cluster_to_lba
    mov [dap_lba_lo], ax
    mov eax, dword [di + 0x1C]  ; Dosya boyutunu oku
    mov [FILE_SIZE], eax
   
    ; Dosya Boyutunu 512'ye Bölerek Kaç Sektör Okunacaðýný Bul
    mov bx, 512
    cmp bx, 0
    je .error  ; Hata kontrolü
    div bx     ; Dosya boyutunu 512’ye böl

    cmp dx, 0
    je .load_file
    add ax, 1

.load_file:
    mov word [dap_sector_count], ax
	call read_sectors_lba

    cli                ; Kesmeleri kapat
    lgdt [gdt_descriptor]  ; GDT'yi yükle

    mov eax, cr0
    or eax, 0x1        ; CR0'un PE bitini (Bit 0) set ederek korumalý moda geç
    mov cr0, eax
    jmp CODE_SEG:protected_mode_start  ; CS'yi yeni segmentle yükleyerek korumalý moda geç

 [bits 32]
   protected_mode_start:
    mov ax, DATA_SEG; Veri segmentini (0x10, yani GDT'deki ikinci giriþ) yükle
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    mov esp, 0x90000  ; Yýðýn iþaretçisini ayarla (rastgele boþ bellek alaný)

    call BEGIN_PM

 BEGIN_PM:

    mov bx, IMAGE_RMODE_BASE         ; Header'daki base adresi oku
    movzx esi, bx                   ; BX'deki deðeri ESI'ye taþý
    mov eax, [esi]                   ; Kernel base adresini al
    mov [IMAGE_PMODE_BASE], eax      ; Kernel base adresini sakla

    ; 2. Kernel boyutunu header'dan oku
    mov bx, IMAGE_RMODE_SIZE         ; Header'daki kernel boyutunu oku
    movzx esi, bx                   ; BX'deki deðeri ESI'ye taþý
    mov eax, [esi]                   ; Kernel boyutunu al
    mov [IMAGE_PMODE_SIZE], eax      ; Kernel boyutunu sakla

    ; 3. Kernel kodunu header'dan sonraki kýsmýný kopyala
    mov esi, IMAGE_RMODE_BASE + 8    ; Header'dan sonraki kernel kodunun adresi (4 byte atla)
    mov edi, [IMAGE_PMODE_BASE]      ; Protected Mode base adresi -> Hedef adres
    mov ecx, [IMAGE_PMODE_SIZE]      ; Kernel kodunun boyutunu al
    rep movsb                        ; Veriyi kopyala

    ; 4. Kernel kodunu çalýþtýr
    jmp [IMAGE_PMODE_BASE]           ; Kernel kodunu çalýþtýr

    hlt               ; Sonsuza kadar bekle
	






msg_not_found: db "Stage2.bin Not Found!", 0

times 510 - ($-$$) db 0
dw 0xAA55
