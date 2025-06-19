unit Unit1;

interface

{$IMAGEBASE $00010000}

type
 DWORD=LongWord;
 PDWORD = ^DWORD;
 PByteArray = ^TByteArray;
 TByteArray = array[0..$FFFFFF] of Byte;

  PLoader_Header=^TLoader_Header;
  TLoader_Header=Record
    Address:Cardinal;
    Size:Cardinal;
  end;

type
  PBootSector32 = ^TBootSector32 ;
  TBootSector32 = packed record
    BS_jmpBoot: array[0..2] of Byte;
    BS_OEMName: array[0..7] of Byte;
    BPB_BytsPerSec: Word;
    BPB_SecPerClus: Byte;
    BPB_RsvdSecCnt: Word;
    BPB_NumFATs: Byte;
    BPB_RootEntCnt: Word;
    BPB_TotSec16: Word;
    BPB_Media: Byte;
    BPB_FATSz16: Word;
    BPB_SecPerTrk: Word;
    BPB_NumHeads: Word;
    BPB_HiddSec: LongWord;
    BPB_TotSec32: LongWord;
    BPB_FATSz32: LongWord;
    BPB_ExtFlags: Word;
    BPB_FSVer: Word;
    BPB_RootClus: LongWord;
    BPB_FSInfo: Word;
    BPB_BkBootSec: Word;
    BPB_Reserved: array[0..11] of Byte;
    BS_DrvNum: Byte;
    BS_Reserved1: Byte;
    BS_BootSig: Byte;
    BS_VolID: LongWord;
    BS_VolLab: array[0..10] of Byte;
    BS_FilSysType: array[0..7] of Byte;
  end;

  type
  PDirectoryEntry=^TDirectoryEntry;
  TDirectoryEntry = packed record
    Name: array[0..10] of Char; // 8+3 = 11 karakterlik dosya adý ve uzantý
    Attributes: Byte;                // Dosya öznitelikleri (örneðin, dizin, dosya vb.)
    Reserved: Byte;
    CreateTimeTenth: Byte;
    CreateTime: Word;
    CreateDate: Word;
    LastAccessDate: Word;
    FirstClusterHigh: Word;   // Cluster numarasýnýn yüksek kýsmý (FAT32'de)
    WriteTime: Word;
    WriteDate: Word;
    FirstClusterLow: Word;    // Cluster numarasýnýn düþük kýsmý
    FileSize: LongWord;       // Dosya boyutu
  end;

type
  PFile = ^TFile;
  TFile = record
    Name: array[0..11] of Char;
    IsDirectory: Boolean;
    FileSize: LongWord;
    Cluster: LongWord;
  end;

CONST
  IMAGE_DIRECTORY_ENTRY_EXPORT     = 0;
  SIZE_OF_80387_REGISTERS          = 80;
  IMAGE_NUMBEROF_DIRECTORY_ENTRIES = 16;
  MAX_API_STRING_LENGTH            = 150;
  IMAGE_DOS_SIGNATURE              = $5A4D;
  IMAGE_NT_SIGNATURE               = $00004550;
  MIN_KERNEL_SEARCH_BASE           = $70000000;
  IMAGE_SIZEOF_SHORT_NAME                  = 8;

TYPE
  PImageDosHeader               =^TImageDosHeader;
  TImageDosHeader               = PACKED RECORD
    e_magic                     : WORD;
    e_cblp                      : WORD;
    e_cp                        : WORD;
    e_crlc                      : WORD;
    e_cparhdr                   : WORD;
    e_minalloc                  : WORD;
    e_maxalloc                  : WORD;
    e_ss                        : WORD;
    e_sp                        : WORD;
    e_csum                      : WORD;
    e_ip                        : WORD;
    e_cs                        : WORD;
    e_lfarlc                    : WORD;
    e_ovno                      : WORD;
    e_res                       : ARRAY [0..3] OF WORD;
    e_oemid                     : WORD;
    e_oeminfo                   : WORD;
    e_res2                      : ARRAY [0..9] OF WORD;
    _lfanew                     : LongInt;
  END;

  PImageFileHeader              =^TImageFileHeader;
  TImageFileHeader              = PACKED RECORD
    Machine                     : WORD;
    NumberOfSections            : WORD;
    TimeDateStamp               : LongWord;
    PointerToSymbolTable        : LongWord;
    NumberOfSymbols             : LongWord;
    SizeOfOptionalHeader        : WORD;
    Characteristics             : WORD;
  END;

  PImageDataDirectory           =^TImageDataDirectory;
  TImageDataDirectory           = RECORD
    VirtualAddress              : LongWord;
    Size                        : LongWord;
  END;

  PImageOptionalHeader          =^TImageOptionalHeader;
  TImageOptionalHeader          = PACKED RECORD
    Magic                       : WORD;
    MajorLinkerVersion          : Byte;
    MinorLinkerVersion          : Byte;
    SizeOfCode                  : LongWord;
    SizeOfInitializedData       : LongWord;
    SizeOfUninitializedData     : LongWord;
    AddressOfEntryPoint         : LongWord;
    BaseOfCode                  : LongWord;
    BaseOfData                  : LongWord;
    ImageBase                   : LongWord;
    SectionAlignment            : LongWord;
    FileAlignment               : LongWord;
    MajorOperatingSystemVersion : WORD;
    MinorOperatingSystemVersion : WORD;
    MajorImageVersion           : WORD;
    MinorImageVersion           : WORD;
    MajorSubsystemVersion       : WORD;
    MinorSubsystemVersion       : WORD;
    Win32VersionValue           : LongWord;
    SizeOfImage                 : LongWord;
    SizeOfHeaders               : LongWord;
    CheckSum                    : LongWord;
    Subsystem                   : WORD;
    DllCharacteristics          : WORD;
    SizeOfStackReserve          : LongWord;
    SizeOfStackCommit           : LongWord;
    SizeOfHeapReserve           : LongWord;
    SizeOfHeapCommit            : LongWord;
    LoaderFlags                 : LongWord;
    NumberOfRvaAndSizes         : LongWord;
    DataDirectory               : PACKED ARRAY[0..IMAGE_NUMBEROF_DIRECTORY_ENTRIES-1] OF TImageDataDirectory;
  END;

  PImageNtHeaders               =^TImageNtHeaders;
  TImageNtHeaders               = PACKED RECORD
    Signature                   : LongWord;
    FileHeader                  : TImageFileHeader;
    OptionalHeader              : TImageOptionalHeader;
  END;

  PImageExportDirectory         =^TImageExportDirectory;
  TImageExportDirectory         = PACKED RECORD
    Characteristics             : LongWord;
    TimeDateStamp               : LongWord;
    MajorVersion                : WORD;
    MinorVersion                : WORD;
    Name                        : LongWord;
    Base                        : LongWord;
    NumberOfFunctions           : LongWord;
    NumberOfNames               : LongWord;
    AddressOfFunctions          :^PLongWord;
    AddressOfNames              :^PLongWord;
    AddressOfNameOrdinals       :^PWord;
  END;

  type
  TISHMisc = packed record
    case Integer of
      0: (PhysicalAddress: DWORD);
      1: (VirtualSize: DWORD);
  end;

  PImageSectionHeader = ^TImageSectionHeader;
  _IMAGE_SECTION_HEADER = packed record
    Name: packed array[0..IMAGE_SIZEOF_SHORT_NAME-1] of Byte;
    Misc: TISHMisc;
    VirtualAddress: DWORD;
    SizeOfRawData: DWORD;
    PointerToRawData: DWORD;
    PointerToRelocations: DWORD;
    PointerToLinenumbers: DWORD;
    NumberOfRelocations: Word;
    NumberOfLinenumbers: Word;
    Characteristics: DWORD;
  end;
  {$EXTERNALSYM _IMAGE_SECTION_HEADER}
  TImageSectionHeader = _IMAGE_SECTION_HEADER;
  IMAGE_SECTION_HEADER = _IMAGE_SECTION_HEADER;
  {$EXTERNALSYM IMAGE_SECTION_HEADER}



var

   Loader_Header:TLoader_Header;
   f: file;
   fsize: cardinal;
   fnc: pointer;

   BytsPerSec: Word;
   SecPerClus: Byte;
   RsvdSecCnt: Word;
   NumFATs: Byte;
   RootEntCnt: Word;
   TotSec32: LongWord;
   FATSz32: LongWord;
   RootClus: LongWord;



   procedure loader_Begin();

   procedure Main();

implementation

procedure loader_Begin();
asm
  mov esp, $9000                          // esp'yi kernel_stack_top olarak ayarla
 // push eax
 // push ebx
  call Main
  cli
  hlt
end;

 const
  Screen=PChar($B8000);
   Black = 0;
   Blue = 1;
   Green = 2;
   Cyan = 3;
   Red = 4;
   Magenta = 5;
   Brown = 6;
   LightGray = 7;
   DarkGray = 8;
   LightBlue = 9;
   LightGreen = 10;
   LightCyan = 11;
   LightRed = 12;
   LightMagenta = 13;
   Yellow = 14;
   White = 15;





{$I ../Interrupts/Ports.inc}

function MakeColor(FG, BG: Byte ):Char;
begin
    result := Char(FG or BG shl 4);
end;


procedure Cls(C:Byte);
var
 i: integer;
begin
  i:=0;
  while i< 80 * 25 * 2 do
  begin
      Screen[i]:=' ';
      Screen[i+1]:= MakeColor(C,C);
      inc(i,2);
   end;
end;


procedure WriteChar(X, Y: integer; text:Char;Color:Byte);
var
 address: Word;
begin
    address:= X*2 + Y * 160;
    Screen[address]:= text;
    Screen[address+1]:=  MakeColor(Color,Blue);
end;


procedure WriteLn(X, Y: integer;Text : PCHAR; Color:Byte=White);
var
 address: Word;
 i: integer;
begin
  i:=0;
  repeat
    address:= X*2 + Y * 160;
    Screen[address]:= (text[i]);
    Screen[address+1]:= MakeColor(Color,Blue);
    inc(x);
    i:=i + 1;
   until text[i] = #0
end;

Procedure WriteInt(x,y,i: Integer;c:byte=White);
var
        buffer: array [0..11] of Char;
        str: PChar;
        digit: cardinal;
        minus: Boolean;
begin
        str := @buffer[11];
        str^ := #0;
        if (i < 0) then begin
                digit := -i;
                minus := True;
        end else begin
                digit := i;
                minus := False;
        end;
        repeat
                Dec(str);
                str^ := Char((digit mod 10) + Byte('0'));
                digit := digit div 10;
        until (digit = 0);
        if (minus) then begin
                Dec(str);
                str^ := '-';
        end;

       WriteLn(x,y,str,C);
end;





procedure ReadSector(LBA: LongWord; Buffer: PByteArray; SectorCount: Integer = 1; IsSecondary: Boolean = False; IsSlave: Boolean = False);
const
  IDE_PRIMARY     = $1F0;
  IDE_SECONDARY   = $170;
  IDE_DRIVE_SELECT= $06;
  IDE_SECTOR_COUNT= $02;
  IDE_LBA_LOW     = $03;
  IDE_LBA_MID     = $04;
  IDE_LBA_HIGH    = $05;
  IDE_COMMAND     = $07;
  IDE_STATUS      = $07;
  IDE_DATA        = $00;
  IDE_CMD_READ    = $20;
  IDE_STATUS_BSY  = $80;
  IDE_STATUS_DRQ  = $08;
  IDE_STATUS_ERR  = $01;
var
  BasePort : Word;
  Drive    : Byte;
  Status   : Byte;
  i, j     : LongWord;
  Offset   : LongWord;
  Data     : Word;
begin
  // IDE portunu seç
  if IsSecondary then
    BasePort := IDE_SECONDARY
  else
    BasePort := IDE_PRIMARY;

  // Master / Slave seçimi
  Drive := $E0;
  if IsSlave then
    Drive := Drive or $10;

  // Sürücü ve LBA yüksek biti ayarla
  WritePortB(BasePort + IDE_DRIVE_SELECT, Drive or ((LBA shr 24) and $0F));

  // Sektör sayýsýný ayarla
  WritePortB(BasePort + IDE_SECTOR_COUNT, SectorCount);

  // LBA adresi gönder
  WritePortB(BasePort + IDE_LBA_LOW,  Byte(LBA));
  WritePortB(BasePort + IDE_LBA_MID,  Byte(LBA shr 8));
  WritePortB(BasePort + IDE_LBA_HIGH, Byte(LBA shr 16));

  // Okuma komutunu gönder
  WritePortB(BasePort + IDE_COMMAND, IDE_CMD_READ);

  for i := 0 to SectorCount - 1 do
  begin
    // Disk hazýr olana kadar bekle
    repeat
      Status := ReadPortB(BasePort + IDE_STATUS);
    until (Status and IDE_STATUS_BSY) = 0;

    // Hata varsa çýk
    if (Status and IDE_STATUS_ERR) <> 0 then Exit;
    if (Status and IDE_STATUS_DRQ) = 0 then Exit;

    // Veriyi oku (512 byte = 256 kelime)
    Offset := i * 512;
    for j := 0 to 255 do
    begin
      Data := ReadPortW(BasePort + IDE_DATA);
      Buffer^[Offset + j * 2]     := Byte(Data and $00FF);
      Buffer^[Offset + j * 2 + 1] := Byte(Data shr 8);
    end;
  end;
end;


procedure WriteSector(LBA: LongWord; Buffer: PByteArray; SectorCount: Integer = 1; IsSecondary: Boolean = False; IsSlave: Boolean = False);
const
  IDE_PRIMARY      = $1F0;
  IDE_SECONDARY    = $170;
  IDE_DRIVE_SELECT = $06;
  IDE_SECTOR_COUNT = $02;
  IDE_LBA_LOW      = $03;
  IDE_LBA_MID      = $04;
  IDE_LBA_HIGH     = $05;
  IDE_COMMAND      = $07;
  IDE_STATUS       = $07;
  IDE_DATA         = $00;
  IDE_CMD_WRITE    = $30; // ATA Write command
  IDE_FLUSH_CACHE  = $E7;
  IDE_STATUS_BSY   = $80;
  IDE_STATUS_DRQ   = $08;
  IDE_STATUS_ERR   = $01;
var
  BasePort : Word;
  Drive    : Byte;
  Status   : Byte;
  i, j     : LongWord;
  Offset   : LongWord;
  WordVal  : Word;
begin
  // Port seçimi
  if IsSecondary then
    BasePort := IDE_SECONDARY
  else
    BasePort := IDE_PRIMARY;

  // Sürücü (master/slave) seçimi
  Drive := $E0;
  if IsSlave then
    Drive := Drive or $10;

  // Sürücü ve LBA yüksek biti
  WritePortB(BasePort + IDE_DRIVE_SELECT, Drive or ((LBA shr 24) and $0F));

  // Sektör sayýsý
  WritePortB(BasePort + IDE_SECTOR_COUNT, SectorCount);

  // LBA adresi
  WritePortB(BasePort + IDE_LBA_LOW,  Byte(LBA));
  WritePortB(BasePort + IDE_LBA_MID,  Byte(LBA shr 8));
  WritePortB(BasePort + IDE_LBA_HIGH, Byte(LBA shr 16));

  // Yazma komutu
  WritePortB(BasePort + IDE_COMMAND, IDE_CMD_WRITE);

  for i := 0 to SectorCount - 1 do
  begin
    // Meþgul bit sýfýrlanana kadar bekle
    repeat
      Status := ReadPortB(BasePort + IDE_STATUS);
    until (Status and IDE_STATUS_BSY) = 0;

    // Hata kontrolü
    if (Status and IDE_STATUS_ERR) <> 0 then Exit;

    // DRQ set deðilse bekleme
    if (Status and IDE_STATUS_DRQ) = 0 then Exit;

    // Yazýlacak offset
    Offset := i * 512;

    // 256 kelime (512 byte) yaz
    for j := 0 to 255 do
    begin
      WordVal := Buffer^[Offset + j * 2] or (Buffer^[Offset + j * 2 + 1] shl 8);
      WritePortW(BasePort + IDE_DATA, WordVal);
    end;
  end;

  // Flush Cache (Veriyi kalýcý olarak diske yaz)
  WritePortB(BasePort + IDE_COMMAND, IDE_FLUSH_CACHE);

  // Bitene kadar bekle
  repeat
    Status := ReadPortB(BasePort + IDE_STATUS);
  until (Status and IDE_STATUS_BSY) = 0;
end;


function CompareMem(P1, P2: Pointer; Length: Integer): Boolean; assembler;
asm
        PUSH    ESI
        PUSH    EDI
        MOV     ESI,P1
        MOV     EDI,P2
        MOV     EDX,ECX
        XOR     EAX,EAX
        AND     EDX,3
        SAR     ECX,2
        JS      @@1     // Negative Length implies identity.
        REPE    CMPSD
        JNE     @@2
        MOV     ECX,EDX
        REPE    CMPSB
        JNE     @@2
@@1:    INC     EAX
@@2:    POP     EDI
        POP     ESI
end;

function StrLen(Str: PChar): cardinal;
asm
 push esi
 push edi
 push ecx
 push eax
 mov edi, eax
 xor eax, eax
 xor ecx, ecx
 not ecx
 repne scasb
 pop eax
 sub edi, eax
 mov eax, edi
 dec eax
 pop ecx
 pop edi
 pop esi
end;

function Min(const x, y: LongInt): LongInt;
begin
  if x < y then
    Result := (x)
  else
    Result := (y);
end;

function UpChar( ch : Char ) : Char;
begin
  Result := ch;
  case Result of
    'a'..'z':  Dec(Result, Ord('a') - Ord('A'));
  end;
end;


function UpCase(Str: PChar): PChar; stdcall;
var
  r: cardinal;
begin
  result := Str;
  for r := 0 to StrLen(result) do
    if result[r] in ['a'..'z'] then
      Dec(result[r], Ord('a') - Ord('A'));

end;

procedure Move(const Source; var Dest; count: Integer);
var
  S, D: PChar;
  I: Integer;
begin
  S := PChar(@Source);
  D := PChar(@Dest);
  if S = D then
    Exit;
  if Cardinal(D) > Cardinal(S) then
    for I := count - 1 downto 0 do
      D[I] := S[I]
  else
    for I := 0 to count - 1 do
      D[I] := S[I];
end;

procedure FillChar(var Dest; count: Integer; Value: Char);  Overload;
var
  I: Integer;
  P: PChar;
begin
  P := PChar(@Dest);
  for I := count - 1 downto 0 do
    P[I] := Value;
end;


function ClusterToLBA(Cluster: LongWord; SectorOffset: LongWord = 0): LongWord;
var
  FirstDataSector: LongWord;
begin
  FirstDataSector := RsvdSecCnt + (NumFATs * FATSz32);
  Result := ((Cluster - 2) * SecPerClus) + FirstDataSector + SectorOffset;
end;

function GetNextCluster(CurrentCluster: LongWord): LongWord;
var
  FatOffset: LongWord;
  FatSector: LongWord;
  EntryOffset: LongWord;
  FatBuffer: array[0..511] of Byte;
begin
  FatOffset := CurrentCluster * 4;
  FatSector := RsvdSecCnt + (FatOffset div BytsPerSec);
  EntryOffset := FatOffset mod BytsPerSec;
  ReadSector(FatSector, @FatBuffer[0]);
  Result := PLongWord(@FatBuffer[EntryOffset])^ and $0FFFFFFF;
end;


procedure SetNextCluster(CurrentCluster, NextCluster: LongWord);
var
  FatOffset: LongWord;
  FatSector: LongWord;
  EntryOffset: LongWord;
  FatBuffer: array[0..511] of Byte;
begin
  FatOffset := CurrentCluster * 4;
  FatSector := RsvdSecCnt + (FatOffset div BytsPerSec);
  EntryOffset := FatOffset mod BytsPerSec;
  ReadSector(FatSector, @FatBuffer[0]);
  PLongWord(@FatBuffer[EntryOffset])^ := NextCluster and $0FFFFFFF;
  WriteSector(FatSector,@FatBuffer[0]);
end;

procedure FileNameToFat32(FileName: PChar; var FName: array of Char);
var
  i, j, NameLen, ExtLen: Integer;
  DotPos: Integer;
begin
  DotPos := -1;
  i := 0;
  j := 0;

  // Find the position of the dot character
  while FileName[i] <> #0 do
  begin
    if FileName[i] = '.' then
    begin
      DotPos := i;
      Break;
    end;
    Inc(i);
  end;

  // If no dot is found, the extension will be empty
  if DotPos = -1 then
    DotPos := StrLen(FileName); // No dot, extension is empty

  // Copy the filename part, ensuring it doesn't exceed 8 characters
  NameLen := Min(DotPos, 8);
  for i := 0 to NameLen - 1 do
  begin
    FName[j] := UpChar(FileName[i]);  // Convert to uppercase
    Inc(j);
  end;

  // If the filename is shorter than 8 characters, fill the remaining with spaces
  while j < 8 do
  begin
    FName[j] := ' ';
    Inc(j);
  end;

  // Skip the dot and now copy the extension part
  ExtLen := Min(StrLen(FileName) - DotPos - 1, 3); // Extension shouldn't exceed 3 characters
  for i := DotPos + 1 to DotPos + ExtLen do
  begin
    FName[j] := UpChar(FileName[i]);  // Convert to uppercase
    Inc(j);
  end;

  // If the extension is shorter than 3 characters, fill the remaining with spaces
  while j < 11 do
  begin
    FName[j] := ' ';
    Inc(j);
  end;

  FName[j] := #0;  // Null-terminator
end;



function FindFileEntry(Cluster: LongWord; filename: PChar; var FoundEntry: TDirectoryEntry;FileSize:Integer=0): Boolean;
var
  CurrentCluster: LongWord;
  Data: array[0..511] of Byte;
  i,J, EntryOffset: Integer;
  ConvertedName: array[0..11] of Char;
begin
  Result:=False;
  FileNameToFat32(filename, ConvertedName);

  while Cluster < $0FFFFFF8 do
  begin
    for J := 0 to (SecPerClus - 1) do
    begin
      CurrentCluster := ClusterToLBA(Cluster, J);
      ReadSector(CurrentCluster , @Data[0]);
      for i := 0 to 15 do
      begin
        EntryOffset := i * SizeOf(TDirectoryEntry);
        Move(Data[EntryOffset], FoundEntry, SizeOf(TDirectoryEntry));

        if FoundEntry.Name[0] = #$00 then
            Exit; // Boþ giriþ, dizin sonu
        if FoundEntry.Name[0] = #$E5 then
            Continue; // Silinmiþ giriþ

         if CompareMem(UpCase(@FoundEntry.Name[0]),UpCase(@ConvertedName[0]),11) then
         begin
            if FileSize > 0 then
            begin
              FoundEntry.FileSize:=FileSize;
              Move(FoundEntry,Data[EntryOffset], SizeOf(TDirectoryEntry));
              WriteSector(CurrentCluster,@Data[0]);
           end;

           Result := True;
           Exit;
         end;
      end;
    end;


    Cluster := GetNextCluster(Cluster);
  end;
end;


function OpenFile(var Files :TFile;FileName: PChar ):Boolean;
var
  I, J: integer;
  DirectoryName: array[0..32] of char;
  FoundEntry: TDirectoryEntry;
  CurrentCluster,Cluster: LongWord;
  FileSize:LongInt;
begin

  Cluster:=RootClus ;
  DirectoryName := '';
  I := 0;
  J := 0;
  repeat
    case FileName[i] of
      '/','\':
        begin
         if FindFileEntry(Cluster, PChar(@DirectoryName[0]),FoundEntry) then
         begin
           Cluster:=((FoundEntry.FirstClusterHigh shl 16) or FoundEntry.FirstClusterLow);
         end;

          DirectoryName := '';
          J := 0;
        end
        else
        begin
          DirectoryName[J] := FileName[i];
          Inc(J);
        end;
     end;

    Inc(i);
  until FileName[i] = #0;


 if FindFileEntry(Cluster, PChar(@DirectoryName[0]) , FoundEntry) then
 begin
      move(FoundEntry.Name[0], Files.Name[0],11);
      Files.IsDirectory := (FoundEntry.Attributes and $10) <> 0;
      Files.FileSize := FoundEntry.FileSize;
      Files.Cluster := (FoundEntry.FirstClusterHigh shl 16) or FoundEntry.FirstClusterLow;
      Result:=True;
      Exit;
  end;

 Result:=False;
end;

function ReadFile(Files :TFile;Buffer:  PByteArray;  Count: LongInt=0):Integer;
var
  ClusterOffset,Cluster: LongWord;
  BytesToRead, TotalBytesRead: LongWord;
  ClusterSize: LongWord;
  TempBuffer: array[0..511] of Byte;
  SectorRead: Integer;
  FileSize:LongWord;
begin
  TotalBytesRead := 0;
  ClusterSize := SecPerClus * BytsPerSec;
  FileSize:=Count;
  Cluster:=Files.Cluster;

  while (Cluster < $0FFFFFF8) and (TotalBytesRead < FileSize) do
  begin
    ClusterOffset := ClusterToLBA(Cluster);
    BytesToRead := Min(ClusterSize, FileSize - TotalBytesRead);
    while BytesToRead > 0 do
    begin
      SectorRead := Min(512, BytesToRead);
      ReadSector(ClusterOffset, @TempBuffer[0]);
      Move(TempBuffer, Buffer[TotalBytesRead], SectorRead);
      TotalBytesRead := TotalBytesRead + SectorRead;
      BytesToRead := BytesToRead - SectorRead;
      Inc(ClusterOffset);
    end;

    Cluster := GetNextCluster(Cluster);
  end;

  Result := TotalBytesRead;
end;





procedure Fat32_Init();
var
 BootSector:PBootSector32;
 Buffer:array[0..511] of Byte ;
begin

    ReadSector(0,@Buffer[0]);
    BootSector:=PBootSector32(@Buffer[0]);
    BytsPerSec:=BootSector^.BPB_BytsPerSec ;
    SecPerClus:=BootSector^.BPB_SecPerClus ;
    RsvdSecCnt:=BootSector^.BPB_RsvdSecCnt ;
    NumFATs:=BootSector^.BPB_NumFATs ;
    RootEntCnt:=BootSector^.BPB_RootEntCnt ;
    TotSec32:=BootSector^.BPB_TotSec32 ;
    FATSz32:=BootSector^.BPB_FATSz32 ;
    RootClus:=BootSector^.BPB_RootClus ;
end;



function GetKey():Byte;
begin
  if ((ReadPortB($64) AND 1) = 0) then
  begin
    Result:= 0;
    Exit;
  end;
  Result := ReadPortB($60);
end;

procedure Sleep(milliseconds: Cardinal);
var
i:Integer;
begin
   i := 0;
   while (milliseconds*100000 > i)do
   begin
	i:=i+1;
   end;
end;

procedure ShowBIOSMenu;
begin
  Cls(1);
  WriteLn(1,1,'=== BIOS Menusu ===');
  WriteLn(1,2,'1. Saat/Tarih');
  WriteLn(1,3,'2. Boot Sýralamasý');
  WriteLn(1,4,'3. HDD Bilgileri');
  WriteLn(1,5,'ESC: Geri Dön');

  while GetKey() <> 1 do ; // ESC (kod: 1) basýlana kadar bekle
end;








procedure Main();
var
 KernelFile :TFile;

  BytesRead: LongWord;
  FileBuffer:array[0..8096-1] of byte;
  DosHeader: PImageDosHeader;
  NTHeaders: PImageNtHeaders;
  Sections: PImageSectionHeader;
  imageBase, EntryPoint: LongWord;
  Loader_Header:TLoader_Header;
  Address:LongWord;
  i:integer;
  key:byte;



  FuncPtr: Pointer;
   SecNo:Integer;
    secoff, secsize, rawoff, lastoff: DWORD;

begin

  Cls(1);
  Fat32_Init();

   WriteLn(1, 1, 'Sistem Baslatiliyor....!');
  // WriteLn(1, 2, 'F1: BIOS Ayarlari  - ENTER: Kernel Calistir');
  // WriteLn(1, 3, '10 saniye icinde bir tusa basin...');




 {    if OpenFile(KernelFile,'kernel.exe' ) then
     begin
       BytesRead:= ReadFile(KernelFile, @FileBuffer[0],KernelFile.FileSize);
     if BytesRead = 0 then
     begin
        WriteLn(1,2,'Dosya okunamadý!');
        Exit;
     end;

     // 3. DOS header kontrolü
  DosHeader := PImageDosHeader(@FileBuffer[0]);
  if DosHeader.e_magic <> $5A4D then // 'MZ'
  begin
    WriteLn(1,1,'Geçerli bir MZ header deðil!');
    Exit;
  end;

  // 4. NT Header kontrolü
  NTHeaders := PImageNtHeaders(@FileBuffer[DosHeader^._lfanew]);
  if NTHeaders^.Signature <> $00004550 then // 'PE\0\0'
  begin
    WriteLn(1,1,'Geçerli bir PE header deðil!');
    Exit;
  end;

  // 5. Entry Point ve Image Base al
  EntryPoint := NTHeaders^.OptionalHeader.AddressOfEntryPoint;
  ImageBase := NTHeaders^.OptionalHeader.ImageBase;


  WriteInt(2,5,EntryPoint);
  WriteInt(2,6,ImageBase);




  lastoff := 0;
    // Process sections
    for SecNo := 0 to NTHeaders^.FileHeader.NumberOfSections - 1 do
    begin
      // Calculate section header offset
      Sections := PImageSectionHeader(@FileBuffer[DosHeader^._lfanew + SizeOf(TImageNtHeaders) - SizeOf(TImageOptionalHeader) + NTHeaders^.FileHeader.SizeOfOptionalHeader + SecNo * SizeOf(TImageSectionHeader)]);

      secoff := Sections^.VirtualAddress;
      secsize := Sections^.SizeOfRawData;
      rawoff := Sections^.PointerToRawData;

      WriteInt(2,7+SecNo,secoff);


      // Skip empty sections
      if secsize = 0 then
      begin
        Continue;
      end;

      // Validate section data
      if (rawoff + secsize > KernelFile.FileSize) or (secoff + secsize > NTHeaders^.OptionalHeader.SizeOfImage) then
      begin
          Continue;
      end;

      // Fill gap with zeros
      if secoff < lastoff then
      begin
         Continue;
      end;

     // for i := 0 to (secoff - lastoff) - 1 do
      begin
       // KernelBuffer[lastoff + i] := 0;
        FillChar(pointer(ImageBase +lastoff)^,secoff - lastoff,#0);
      end;

      // Copy section data
    //  Move(FileBuffer[rawoff], KernelBuffer[secoff], secsize);
     Move(FileBuffer[rawoff], pointer(ImageBase +secoff)^,secsize);
      lastoff := secoff + secsize;

    end;
       SafeJump(ImageBase +EntryPoint);
   end;

  }







  // 10 saniyelik geri sayým
 { for i := 10 downto 0 do
  begin
    WriteInt(1, 4, i); // geri sayýmý göster
    Key := GetKey();
    if Key = 59 then // F1
    begin
      ShowBIOSMenu;
    //  Exit;
    end
    else if Key = 28 then // Enter
    begin
      Break; // Kernel'e geç
    end;

    Sleep(1000); // 1 saniye bekle (Senin Delay fonksiyonun varsa)
  end; 
    }



 if OpenFile(KernelFile,'kernel.bin' ) then
 begin
    ReadFile(KernelFile,@Loader_Header,SizeOf(TLoader_Header));
    ReadFile(KernelFile, PByteArray(Loader_Header.Address-8),KernelFile.FileSize);

    asm
      jmp Loader_Header.Address
   end;

 end
 else
 begin
    WriteLn(1,1,'Dosya okunamadý!');
 end;

    while true do
    begin

    end;
end;





procedure Loader_Save();
const
  Loader_End:array[0..1] of byte=(1,1);
begin
   assignfile(f,'Kernel.sys');
   rewrite(f,1);
   fnc := @Loader_Begin;
   fsize := (cardinal(@Loader_End) - cardinal(@Loader_Begin));
   Loader_Header.Address:=cardinal(@loader_Begin);
   Loader_Header.Size:=fsize;
   blockwrite(f, Loader_Header,SizeOf(TLoader_Header));
   blockwrite(f, fnc^, fsize);
   closefile(f);
end;

initialization
   Loader_Save();


end.

