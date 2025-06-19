; gdt.asm
; GDT

gdt_null:
	 dd   0x0  ;4 bytes
     dd   0x0  ;4 bytes

gdt_code:
	dw 0xFFFF
	dw 0x0
	db 0x0
	db 10011010b
	db 11001111b
	db 0x0
gdt_data:
	dw 0xFFFF
	dw 0x0
	db 0x0
	db 10010010b
	db 11001111b
	db 0x0

gdt_vram:
    dw 0xFFFF ; segment limiter
    dw 0x8000 ; base
    db 0x0B ; base
    db 10010010b
    db 11001111b
    db 0x0 ;base

gdt_end:

gdt_descriptor:
	dw gdt_end - gdt_null - 1
	dd gdt_null

CODE_SEG equ gdt_code - gdt_null
DATA_SEG equ gdt_data - gdt_null
