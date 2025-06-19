
const
  IMAGE_NUMBEROF_DIRECTORY_ENTRIES        = 16;
  IMAGE_DIRECTORY_ENTRY_EXPORT     = 0;
  IMAGE_DIRECTORY_ENTRY_BASERELOC = 5;
  IMAGE_REL_BASED_HIGHLOW = 3;




  
 type
 PImageDosHeader = ^TImageDosHeader;
  TImageDosHeader = packed record      { DOS .EXE header                  }
     e_magic: Word;                     { Magic number                     }
      e_cblp: Word;                      { Bytes on last page of file       }
      e_cp: Word;                        { Pages in file                    }
      e_crlc: Word;                      { Relocations                      }
      e_cparhdr: Word;                   { Size of header in paragraphs     }
      e_minalloc: Word;                  { Minimum extra paragraphs needed  }
      e_maxalloc: Word;                  { Maximum extra paragraphs needed  }
      e_ss: Word;                        { Initial (relative) SS value      }
      e_sp: Word;                        { Initial SP value                 }
      e_csum: Word;                      { Checksum                         }
      e_ip: Word;                        { Initial IP value                 }
      e_cs: Word;                        { Initial (relative) CS value      }
      e_lfarlc: Word;                    { File address of relocation table }
      e_ovno: Word;                      { Overlay number                   }
      e_res: array [0..3] of Word;       { Reserved words                   }
      e_oemid: Word;                     { OEM identifier (for e_oeminfo)   }
      e_oeminfo: Word;                   { OEM information; e_oemid specific}
      e_res2: array [0..9] of Word;      { Reserved words                   }
      _lfanew: LongInt;                  { File address of new exe header   }
  end;



type
  PImageFileHeader = ^TImageFileHeader;
  TImageFileHeader = packed record
   Machine: Word;
    NumberOfSections: Word;
    TimeDateStamp: DWORD;
    PointerToSymbolTable: DWORD;
    NumberOfSymbols: DWORD;
    SizeOfOptionalHeader: Word;
    Characteristics: Word;
  end;

  PImageDataDirectory=^TImageDataDirectory;
  TImageDataDirectory = packed record
    VirtualAddress: LongInt;
    Size: LongInt;
  end;

  TImageOptionalHeader = packed record
    { Standard fields. }
    Magic: Word;
    MajorLinkerVersion: Byte;
    MinorLinkerVersion: Byte;
    SizeOfCode: DWORD;
    SizeOfInitializedData: DWORD;
    SizeOfUninitializedData: DWORD;
    AddressOfEntryPoint: DWORD;
    BaseOfCode: DWORD;
    BaseOfData: DWORD;
    { NT additional fields. }
    ImageBase: DWORD;
    SectionAlignment: DWORD;
    FileAlignment: DWORD;
    MajorOperatingSystemVersion: Word;
    MinorOperatingSystemVersion: Word;
    MajorImageVersion: Word;
    MinorImageVersion: Word;
    MajorSubsystemVersion: Word;
    MinorSubsystemVersion: Word;
    Win32VersionValue: DWORD;
    SizeOfImage: DWORD;
    SizeOfHeaders: DWORD;
    CheckSum: DWORD;
    Subsystem: Word;
    DllCharacteristics: Word;
    SizeOfStackReserve: DWORD;
    SizeOfStackCommit: DWORD;
    SizeOfHeapReserve: DWORD;
    SizeOfHeapCommit: DWORD;
    LoaderFlags: DWORD;
    NumberOfRvaAndSizes: DWORD;
    DataDirectory: packed array[0..IMAGE_NUMBEROF_DIRECTORY_ENTRIES-1] of TImageDataDirectory;
  end;

  TImageNtHeaders = packed record
     Signature: DWORD;
    FileHeader: TImageFileHeader;
    OptionalHeader: TImageOptionalHeader;
  end;
  PImageNtHeaders = ^TImageNtHeaders;


   TISHMisc = packed record
    case Integer of
      0: (PhysicalAddress: DWORD);
      1: (VirtualSize: DWORD);
  end;

   PImageExportDirectory         =^TImageExportDirectory;
  TImageExportDirectory         = PACKED RECORD
    Characteristics: DWord;
      TimeDateStamp: DWord;
      MajorVersion: Word;
      MinorVersion: Word;
      Name: DWord;
      Base: DWord;
      NumberOfFunctions: DWord;
      NumberOfNames: DWord;
      AddressOfFunctions: ^PDWORD;
      AddressOfNames: ^PDWORD;
      AddressOfNameOrdinals: ^PWord;
  END;


  PImageSectionHeader = ^TImageSectionHeader;
  TImageSectionHeader = packed record
    Name: packed array[0..8-1] of Byte;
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

  type
  TImageBaseRelocation = packed record
    VirtualAddress: DWORD;
    SizeOfBlock: DWORD;
  end;
  PImageBaseRelocation = ^TImageBaseRelocation;



procedure AddImage(FileName:Pchar;Base: Pointer; Size: DWORD);
var
  Node: PImageNode;
begin
  Node:=PImageNode(MemAlloc(SizeOf(TImageNode)));
  Move(FileName[0],Node^.FileName[0],StrLen(FileName));
  Node^.Base := Base;
  Node^.Size := Size;
  Node^.Next := ImageListHead;
  Node^.Prev := nil;
  if ImageListHead <> nil then
     ImageListHead^.Prev := Node;
  ImageListHead := Node;
end;

function FindImageBase(Base: Pointer): PImageNode;Overload;
begin
  Result := ImageListHead;
  while (Result <> nil) and (Result^.Base <> Base) do
    Result := Result^.Next;
end;

function FindImage(FileName: PChar): PImageNode;Overload;
begin
  Result := ImageListHead;
  while (Result <> nil) and (StrComp(Result^.FileName,FileName) = 0)  do
    Result := Result^.Next;
end;

function CountImages: Integer;
var
  Count: Integer;
  Node: PImageNode;
begin
  Count := 0;
  Node := ImageListHead;
  while Node <> nil do
  begin
    Inc(Count);
    Node := Node^.Next;
  end;
  Result := Count;
end;

procedure UnloadImage(Address: Pointer);
var
  Node: PImageNode;
begin
  Node := ImageListHead;
  while Node <> nil do
  begin
    if Node^.Base = Address then
    begin
      // Liste baðlantýlarýný düzelt
      if Node^.Prev <> nil then
        Node^.Prev^.Next := Node^.Next
      else
        ImageListHead := Node^.Next;

      if Node^.Next <> nil then
         Node^.Next^.Prev := Node^.Prev;

      // Belleði serbest býrak
      FreeMem(Node^.Base, Node^.Size);
      FreeMem(Node, SizeOf(TImageNode));
      Node:=nil;

      Exit; // bulundu ve silindi, çýkabiliriz
    end;
    Node := Node^.Next;
  end;
end;


procedure UnloadAllImages;
var
  Node, NextNode: PImageNode;
begin
  Node := ImageListHead;
  while Node <> nil do
  begin
    NextNode := Node^.Next;
    FreeMem(Node^.Base, Node^.Size);
    FreeMem(Node, SizeOf(TImageNode));
    Node:=nil;
    Node := NextNode;
  end;
  ImageListHead := nil;
end;



procedure SafeJump(Address: DWORD);
asm
  mov eax, Address
  call eax
end;





procedure OpenExeFile(const FileName: PChar);
var
  ExeFile: TFile;
  BytesRead: DWORD;
  DosHeader: PImageDosHeader;
  NTHeaders: PImageNtHeaders;
  Sections: PImageSectionHeader;
  Reloc: PImageBaseRelocation;
  Entry: PWord;
  Buffer, ImageBuf: PByteArray;
  i, SecNo, NumEntries: Integer;
  secoff, secsize, rawoff, lastoff: DWORD;
  RelocRVA, RelocSize, RelocOffset: DWORD;
  OriginalImageBase, Offset, RelocType: DWORD;
  NewImageBase: DWORD;

  function RVAToOffset(RVA: DWORD): DWORD;
  var
    j: Integer;
    Sec: PImageSectionHeader;
  begin
    Sec := Sections;
    for j := 0 to NTHeaders^.FileHeader.NumberOfSections - 1 do
    begin
      if (RVA >= Sec^.VirtualAddress) and
         (RVA < Sec^.VirtualAddress + Sec^.Misc.VirtualSize) then
      begin
        Result := RVA - Sec^.VirtualAddress + Sec^.PointerToRawData;
        Exit;
      end;
      Inc(Sec);
    end;
    Result := 0;
  end;

begin
  if not OpenFile(ExeFile, FileName) then Exit;

  // EXE'yi diske oku
  Buffer := PByteArray(MemAlloc(ExeFile.FileSize));
  BytesRead := ReadFile(ExeFile, Buffer, ExeFile.FileSize);
  if BytesRead = 0 then Exit;

  DosHeader := PImageDosHeader(@Buffer[0]);
  if DosHeader^.e_magic <> $5A4D then Exit;

  NTHeaders := PImageNtHeaders(@Buffer[DosHeader^._lfanew]);
  if NTHeaders^.Signature <> $00004550 then Exit;

  // Bellek alaný ayýr ve ImageBuf göster
  NewImageBase := DWORD(MemAlloc(NTHeaders^.OptionalHeader.SizeOfImage));
  ImageBuf := PByteArray(NewImageBase);

  // Bölümleri kopyala
  Sections := PImageSectionHeader(@Buffer[DosHeader^._lfanew +
    SizeOf(TImageNtHeaders) - SizeOf(TImageOptionalHeader) +
    NTHeaders^.FileHeader.SizeOfOptionalHeader]);
  OriginalImageBase := NTHeaders^.OptionalHeader.ImageBase;
  lastoff := 0;

  for SecNo := 0 to NTHeaders^.FileHeader.NumberOfSections - 1 do
  begin
    secoff := Sections^.VirtualAddress;
    secsize := Sections^.SizeOfRawData;
    rawoff := Sections^.PointerToRawData;
    if secsize > 0 then
    begin
      if secoff > lastoff then
        FillChar(ImageBuf[lastoff], secoff - lastoff, 0);
      Move(Buffer[rawoff], ImageBuf[secoff], secsize);
      lastoff := secoff + secsize;
    end;
    Inc(Sections);
  end;

  // .reloc iþlemleri
  Sections := PImageSectionHeader(@Buffer[DosHeader^._lfanew +
    SizeOf(TImageNtHeaders) - SizeOf(TImageOptionalHeader) +
    NTHeaders^.FileHeader.SizeOfOptionalHeader]);
  RelocRVA := NTHeaders^.OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC].VirtualAddress;
  RelocSize := NTHeaders^.OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC].Size;
  RelocOffset := RVAToOffset(RelocRVA);

  Reloc := PImageBaseRelocation(@Buffer[RelocOffset]);
  while (DWORD(@Buffer[RelocOffset + RelocSize]) > DWORD(Reloc)) and (Reloc^.SizeOfBlock > 0) do
  begin
    NumEntries := (Reloc^.SizeOfBlock - SizeOf(TImageBaseRelocation)) div 2;
    Entry := PWord(DWORD(Reloc) + SizeOf(TImageBaseRelocation));
    for i := 0 to NumEntries - 1 do
    begin
      Offset := Entry^ and $0FFF;
      RelocType := Entry^ shr 12;
      if RelocType = IMAGE_REL_BASED_HIGHLOW then
      begin
        PCardinal(@ImageBuf[Reloc^.VirtualAddress + Offset])^ :=
          PCardinal(@ImageBuf[Reloc^.VirtualAddress + Offset])^
           + (NewImageBase - OriginalImageBase);
      end;
      Inc(Entry);
    end;
    Reloc := PImageBaseRelocation(DWORD(Reloc) + Reloc^.SizeOfBlock);
  end;


  AddImage(FileName,Pointer(NewImageBase), NTHeaders^.OptionalHeader.SizeOfImage);


 
  // Temizlik ve çalýþtýrma
  FreeMem(Buffer, ExeFile.FileSize);
  SafeJump(NewImageBase + NTHeaders^.OptionalHeader.AddressOfEntryPoint);
end;


function LoadDLLToMemory(FileName: PChar): DWORD;
var
  ExeFile: TFile;
  BytesRead: DWORD;
  DosHeader: PImageDosHeader;
  NTHeaders: PImageNtHeaders;
  Sections: PImageSectionHeader;
  ExportDir: PImageExportDirectory;
  ImageBase, ExportDirRVA, FuncRVA, EntryPoint: DWORD;
  SecNo, secoff, secsize, rawoff, lastoff: DWORD;
  Buffer: PByteArray;
  i: Integer;

begin
 if not OpenFile(ExeFile, FileName) then Exit;

  Buffer := PByteArray(MemAlloc(ExeFile.FileSize));
  BytesRead := ReadFile(ExeFile, Buffer, ExeFile.FileSize);
  if BytesRead = 0 then Exit;

  DosHeader := PImageDosHeader(@Buffer[0]);
  if DosHeader^.e_magic <> $5A4D then Exit;

  NTHeaders := PImageNtHeaders(@Buffer[DosHeader^._lfanew]);
  if NTHeaders^.Signature <> $00004550 then Exit;

  ImageBase := NTHeaders^.OptionalHeader.ImageBase;

  // Messages.Showmessage(IntToStr(ImageBase));



  // ImageBase'a yükle
  lastoff := 0;
  for SecNo := 0 to NTHeaders^.FileHeader.NumberOfSections - 1 do
  begin
    Sections := PImageSectionHeader(
      @Buffer[DosHeader^._lfanew +
              SizeOf(TImageNtHeaders) - SizeOf(TImageOptionalHeader) +
              NTHeaders^.FileHeader.SizeOfOptionalHeader +
              SecNo * SizeOf(TImageSectionHeader)]
    );

    secoff := Sections^.VirtualAddress;
    secsize := Sections^.SizeOfRawData;
    rawoff := Sections^.PointerToRawData;

    if secsize = 0 then Continue;
    if (rawoff + secsize > ExeFile.FileSize) then Continue;
    if (secoff + secsize > NTHeaders^.OptionalHeader.SizeOfImage) then Continue;

    if secoff > lastoff then
      FillChar(Pointer(ImageBase + lastoff)^, secoff - lastoff, #0);

    Move(Buffer[rawoff], Pointer(ImageBase + secoff)^, secsize);
    lastoff := secoff + secsize;
  end;

  Move(Buffer^, Pointer(ImageBase)^, NTHeaders^.OptionalHeader.SizeOfHeaders);

  FreeMem(Buffer, ExeFile.FileSize);


 Result := (ImageBase);
end;

function GetProcAddressEx(ImageBase: DWORD; FunctionName: PChar): Pointer;
var
  ExportDir: PImageExportDirectory;
  NameTable: PDWORD;
  OrdTable: PWORD;
  AddrTable: PDWORD;
  i: Integer;
  FuncNamePtr: PChar;
  FuncOrdinal: Word;
  NTHeaders: PImageNtHeaders;
  ExportDirRVA: DWORD;
begin
  Result := nil;

  NTHeaders := PImageNtHeaders(ImageBase + PImageDosHeader(ImageBase)^._lfanew);

  ExportDirRVA := NTHeaders^.OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress;
   

if ExportDirRVA = 0 then Exit;



   ExportDir := PImageExportDirectory(Pointer(ImageBase + ExportDirRVA));
  NameTable := pointer(cardinal(ExportDir^.AddressOfNames) + cardinal(ImageBase));
  OrdTable  :=  pointer(cardinal(ExportDir^.AddressOfNameOrdinals) + cardinal(ImageBase));
  AddrTable :=  pointer(cardinal(ExportDir^.AddressOfFunctions) + cardinal(ImageBase));

  for i := 0 to ExportDir^.NumberOfNames - 1 do
  begin
    FuncNamePtr := PChar(PDWORD(NameTable)^ + Cardinal(ImageBase));
    if StrComp(FuncNamePtr, FunctionName) = 0 then
    begin
      FuncOrdinal := PWORD(OrdTable)^;
      Result := Pointer(Cardinal(ImageBase) + PDWORD(Cardinal(AddrTable) + FuncOrdinal * 4)^);
      Exit;
    end;
    Inc(NameTable);
    Inc(OrdTable);
  end;

  Result := nil;
end;





{
Procedure OpenExeFile(FileName:Pchar);
var
   ExeFile :TFile;
   BytesRead: LongWord;
   DosHeader: PImageDosHeader;
   NTHeaders: PImageNtHeaders;
   Sections: PImageSectionHeader;
   imageBase, EntryPoint: LongWord;
   SecNo,secoff, secsize, rawoff, lastoff: DWORD;
   Buffer:PByteArray;
    l_relocation: PImageBaseRelocation;
begin

  if OpenFile(ExeFile,FileName) then
  begin
     Buffer := PByteArray(MemAlloc(ExeFile.FileSize));
     BytesRead:= ReadFile(ExeFile,Buffer,ExeFile.FileSize);
     if BytesRead = 0 then
     begin
        Messages.ShowMessage('Dosya okunamadý!');
        Exit;
     end;

     DosHeader := PImageDosHeader(@Buffer[0]);
     if DosHeader.e_magic <> $5A4D then // 'MZ'
     begin
       Messages.ShowMessage('Geçerli bir MZ header deðil!');
       Exit;
     end;

    // 4. NT Header kontrolü
     NTHeaders := PImageNtHeaders(@Buffer[DosHeader^._lfanew]);
     if NTHeaders^.Signature <> $00004550 then // 'PE\0\0'
     begin
       Messages.ShowMessage('Geçerli bir PE header deðil!');
       Exit;
     end;

     // 5. Entry Point ve Image Base al
     EntryPoint := NTHeaders^.OptionalHeader.AddressOfEntryPoint;
     ImageBase := NTHeaders^.OptionalHeader.ImageBase;


      lastoff := 0;
    // Process sections
     for SecNo := 0 to NTHeaders^.FileHeader.NumberOfSections - 1 do
     begin
      // Calculate section header offset
      Sections := PImageSectionHeader(@Buffer[DosHeader^._lfanew + SizeOf(TImageNtHeaders) - SizeOf(TImageOptionalHeader) + NTHeaders^.FileHeader.SizeOfOptionalHeader + SecNo * SizeOf(TImageSectionHeader)]);

      secoff := Sections^.VirtualAddress;
      secsize := Sections^.SizeOfRawData;
      rawoff := Sections^.PointerToRawData;

      // Skip empty sections
      if secsize = 0 then
      begin
        Continue;
      end;

      // Validate section data
      if (rawoff + secsize > ExeFile.FileSize) or (secoff + secsize > NTHeaders^.OptionalHeader.SizeOfImage) then
      begin
          Continue;
      end;

      // Fill gap with zeros
      if secoff < lastoff then
      begin
         Continue;
      end;

      FillChar(pointer(ImageBase +lastoff)^,secoff - lastoff,#0);
      Move(Buffer[rawoff], pointer(ImageBase +secoff)^,secsize);
      lastoff := secoff + secsize;

     end;
       FreeMem(Buffer,ExeFile.FileSize);








  RelocateImage(BUFFER,ImageBase,$10000);


      // SafeJump(ImageBase +EntryPoint);
    end;

end; }


function ReadDWORD(Buffer: PByteArray; Offset: DWORD): DWORD;
begin
  Result := Buffer[Offset] or
            (Buffer[Offset + 1] shl 8) or
            (Buffer[Offset + 2] shl 16) or
            (Buffer[Offset + 3] shl 24);
end;

function ReadWORD(Buffer: PByteArray; Offset: DWORD): WORD;
begin
  Result := Buffer[Offset] or
            (Buffer[Offset + 1] shl 8);
end;




function GetProcAddress(FileName: PChar; FunctionName: PChar):Pointer;
var
  ExeFile: TFile;
  BytesRead: DWORD;
  DosHeader: PImageDosHeader;
  NTHeaders: PImageNtHeaders;
  Sections: PImageSectionHeader;
  ExportDir: PImageExportDirectory;
  ImageBase, ExportDirRVA, FuncRVA, EntryPoint: DWORD;
  SecNo, secoff, secsize, rawoff, lastoff: DWORD;
  Buffer: PByteArray;
  i: Integer;
  NameTable: PDWORD;    // DWORD = Cardinal
  OrdTable: PWORD;
  AddrTable: PDWORD;
  FuncNamePtr: PChar;

  ExportName: pchar;
  ExportFunction: DWORD;
  ExportedAddress: DWORD;
  FuncOrdinal:DWord;

begin
  if not OpenFile(ExeFile, FileName) then Exit;

  Buffer := PByteArray(MemAlloc(ExeFile.FileSize));
  BytesRead := ReadFile(ExeFile, Buffer, ExeFile.FileSize);
  if BytesRead = 0 then Exit;

  DosHeader := PImageDosHeader(@Buffer[0]);
  if DosHeader^.e_magic <> $5A4D then Exit;

  NTHeaders := PImageNtHeaders(@Buffer[DosHeader^._lfanew]);
  if NTHeaders^.Signature <> $00004550 then Exit;

  ImageBase := NTHeaders^.OptionalHeader.ImageBase;

  // ImageBase'a yükle
  lastoff := 0;
  for SecNo := 0 to NTHeaders^.FileHeader.NumberOfSections - 1 do
  begin
    Sections := PImageSectionHeader(
      @Buffer[DosHeader^._lfanew +
              SizeOf(TImageNtHeaders) - SizeOf(TImageOptionalHeader) +
              NTHeaders^.FileHeader.SizeOfOptionalHeader +
              SecNo * SizeOf(TImageSectionHeader)]
    );

    secoff := Sections^.VirtualAddress;
    secsize := Sections^.SizeOfRawData;
    rawoff := Sections^.PointerToRawData;

    if secsize = 0 then Continue;
    if (rawoff + secsize > ExeFile.FileSize) then Continue;
    if (secoff + secsize > NTHeaders^.OptionalHeader.SizeOfImage) then Continue;

    if secoff > lastoff then
      FillChar(Pointer(ImageBase + lastoff)^, secoff - lastoff, #0);

    Move(Buffer[rawoff], Pointer(ImageBase + secoff)^, secsize);
    lastoff := secoff + secsize;
  end;

  FreeMem(Buffer, ExeFile.FileSize);

  // Export Tablosunu bul
  ExportDirRVA := NTHeaders^.OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress;
  if ExportDirRVA = 0 then Exit;

  ExportDir := PImageExportDirectory(Pointer(ImageBase + ExportDirRVA));
  NameTable := pointer(cardinal(ExportDir^.AddressOfNames) + cardinal(ImageBase));
  OrdTable  :=  pointer(cardinal(ExportDir^.AddressOfNameOrdinals) + cardinal(ImageBase));
  AddrTable :=  pointer(cardinal(ExportDir^.AddressOfFunctions) + cardinal(ImageBase));
  // Fonksiyonu ara
  ExportFunction := 0;
  for i := 0 to ExportDir^.NumberOfNames - 1 do
  begin
      FuncNamePtr := PChar(PDWORD(NameTable)^ + Cardinal(ImageBase));
      FuncOrdinal := PWORD(OrdTable)^; // ORDINAL INDEX alýnýr!
      ExportFunction := PDWORD(Cardinal(AddrTable) + FuncOrdinal * 4)^ + Cardinal(ImageBase);
      if StrComp(FuncNamePtr, FunctionName) = 0 then
      begin
        ExportedAddress := ExportFunction;
       // Messages.ShowMessage(IntToStr(DWORD(ExportFunction)));
        Break;
      end;

     Inc(PDWORD(NameTable));
     Inc(PWORD(OrdTable));
  end;

  if ExportedAddress = 0 then
  begin
    Messages.ShowMessage('Fonksiyon bulunamadý!');
    Exit;
  end;

 // Messages.ShowMessage(IntToStr(DWORD(ExportFunction)));

 Result := Pointer(ExportedAddress);
end;








