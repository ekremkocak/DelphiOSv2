
Const
  EOC_MIN: LongWord = $0FFFFFF8;
  FREE_CLUSTER = $00000000;  // Boþ cluster deðeri
  EOC = $0FFFFFFF;           // Sonlandýrýcý cluster deðeri (FAT32 için)

  
  const
  faReadOnly  = $00000001;
  faHidden    = $00000002;
  faSysFile   = $00000004;
  faVolumeID  = $00000008;
  faDirectory = $00000010;
  faArchive   = $00000020;
  faSymLink   = $00000040;
  faAnyFile   = $0000003F;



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

 Type
 PDap=^TDap;
 TDap = packed record
    Size: Byte;
    Reserved1: Byte;
    SectorCount: Byte;
    Reserved2: Byte;
    Offset: Word;
    Segment: Word;
    lba1:Cardinal;
    lba2:Cardinal;

  end;

  type
  PFile = ^TFile;
  TFile = record
    Name: array[0..11] of Char;
    IsDirectory: Boolean;
    FileSize: LongWord;
    Cluster: LongWord;
    Next, Child,Parent: PFile;
    X,Y:SmallInt;
    MemAddress:LongWord;
  end;

 
var
  Dap: PDap =Pointer($9000);
  BytsPerSec: Word;
  SecPerClus: Byte;
  RsvdSecCnt: Word;
  NumFATs: Byte;
  RootEntCnt: Word;
  TotSec32: LongWord;
  FATSz32: LongWord;
  RootClus: LongWord;
  RootFile: PFile=nil;
  RootHome: PFile=nil;
  TotalSize, UsedSize, FreeSize: Integer;
 // InitrdRoot: PInitrd=nil;


procedure ReadSector1(LBA: LongWord;var  Buffer: array of byte; Sector: Integer = 1; IsSecondary: Boolean = False);
var
  Regs: TReg16;
  DriveNum: Word;
begin
  // E er ikinci diskten okumak isteniyorsa, 0x81 kullan
  if IsSecondary then
    DriveNum := $0081  //  kinci sabit disk
  else
    DriveNum := $0080; // Birinci sabit disk (default)

  // BIOS fonksiyonuyla sekt r  oku
  FillChar(Regs, SizeOf(Regs), #0);

  Dap^.Size := 16; // Set size to 16
  Dap^.SectorCount := Sector; // Bir blok (sekt r say s )
  Dap^.Reserved1 := 0; // Reserved Word
  Dap^.Reserved2 := 0; // Reserved Word
  Dap^.segment := Word(LongWord(@Buffer) shr 4);   // Segment: Adresin  st 16 bitini segment yapar
  Dap^.offset := Word(LongWord(@Buffer) and $F);   // Offset: Adresin alt 16 bitini offset yapar
  Dap^.lba1 := LBA;
  Dap^.lba2 := 0;

  Regs.ax := $4200;                   // BIOS "Extended Read Sectors" hizmeti
  Regs.dx := DriveNum;                // S r c  numaras  (0x80 birinci disk, 0x81 ikinci disk)
  Regs.si := $9000;
  Intr16(Regs, $13);                  // BIOS kesmesini  a  r

  // Hata kontrol
  if (Regs.ax and $FF00) <> 0 then
  begin
    // WriteLn('Hata: BIOS sekt r  okurken ba ar s z oldu.');
    Exit;
  end;
end;



procedure WriteSector1(LBA: LongWord;var Buffer: array of byte; Sector: Integer = 1; IsSecondary: Boolean = false);
var
  Regs: TReg16;
  DriveNum: Word;
begin
  // E er ikinci diskten okumak isteniyorsa, 0x81 kullan
  if IsSecondary then
    DriveNum := $0081  //  kinci sabit disk
  else
    DriveNum := $0080; // Birinci sabit disk (default)


  // BIOS fonksiyonuyla sekt re yaz
  FillChar(Regs, SizeOf(Regs), #0);

  Dap^.Size := 16; // Set size to 16
  Dap^.SectorCount := Sector; // One block
  Dap^.Reserved1 := 0; // Reserved Word
  Dap^.Reserved2 := 0; // Reserved Word
  Dap^.segment := Word(LongWord(@Buffer) shr 4);   // Segment: Adresin  st 16 bitini segment yapar
  Dap^.offset :=  Word(LongWord(@Buffer)and $F) ;   // Offset: Adresin alt 16 bitini offset yapar
  Dap^.lba1 := LBA;
  Dap^.lba2 := 0;



  // BIOS yazma hizmetini  a  r (Write Sectors)
  Regs.ax := $4300;                   // BIOS "Extended Write Sectors" hizmeti
  Regs.dx := DriveNum;                   // S r c  numaras  (Birincil sabit disk, 0x80)
  Regs.si := $9000;                   // DAP yap s
  Intr16(Regs, $13);                  // BIOS kesmesini  a  r

  // Hata kontrol 
  if (Regs.ax and $FF00) <> 0 then
  begin
    //WriteLn('Hata: BIOS sekt r  yazarken ba ar s z oldu.');
    Exit;
  end;
end;


procedure ReadSector(LBA: LongWord; var Buffer: array of byte; SectorCount: Integer = 1; IsSecondary: Boolean = False; IsSlave: Boolean = False);
const
  IDE_PRIMARY = $1F0;
  IDE_SECONDARY = $170;
  IDE_DRIVE_SELECT = $06;
  IDE_SECTOR_COUNT = $02;
  IDE_LBA_LOW = $03;
  IDE_LBA_MID = $04;
  IDE_LBA_HIGH = $05;
  IDE_COMMAND = $07;
  IDE_STATUS = $07;
  IDE_DATA = $00;
  IDE_CMD_READ = $20;
  IDE_STATUS_BSY = $80;
  IDE_STATUS_DRQ = $08;
  IDE_STATUS_ERR = $01;
var
  BasePort: Word;
  Drive: Byte;
  Status: Byte;
  i, j: Integer;
  P: PWord;
begin
  // Birincil veya ikincil IDE portunu seç
  if IsSecondary then
    BasePort := IDE_SECONDARY
  else
    BasePort := IDE_PRIMARY;

  // Sürücü seçimi (Master veya Slave)
  Drive := $E0; // Master sürücü için $E0, Slave için $F0
  if IsSlave then
    Drive := Drive or $10;  // Slave sürücüyü seç
  
  // LBA modunda sürücüyü seç
  WritePortB(BasePort + IDE_DRIVE_SELECT, Drive or ((LBA shr 24) and $0F));

  // Sektör sayýsýný ayarla
  WritePortB(BasePort + IDE_SECTOR_COUNT, SectorCount);

  // LBA adresini ayarla
  WritePortB(BasePort + IDE_LBA_LOW, Byte(LBA));
  WritePortB(BasePort + IDE_LBA_MID, Byte(LBA shr 8));
  WritePortB(BasePort + IDE_LBA_HIGH, Byte(LBA shr 16));

  // Okuma komutunu gönder
  WritePortB(BasePort + IDE_COMMAND, IDE_CMD_READ);

  // Durum bayraklarýný kontrol et
  repeat
    Status := ReadPortB(BasePort + IDE_STATUS);
  until (Status and IDE_STATUS_BSY) = 0;

  // Hata kontrolü
  if (Status and IDE_STATUS_ERR) <> 0 then
  begin
    Exit;  // Hata varsa çýk
  end;

  // Veri hazýr mý kontrol et
  if (Status and IDE_STATUS_DRQ) = 0 then
  begin
    Exit; // DRQ set deðilse veri hazýr deðil demektir
  end;

  // Veriyi oku (16-bit veri okuma)
  for i := 0 to SectorCount - 1 do
  begin
    P := @Buffer[i * 512]; // Pointer ile direkt eriþim
    for j := 0 to 255 do  // 512 byte = 256 kelime (Word)
    begin
      P^ := ReadPortW(BasePort + IDE_DATA);  // 16-bit okuma
      Inc(P);
    end;
  end;
end;

procedure WriteSector(LBA: LongWord; const Buffer: array of byte; SectorCount: Integer = 1; IsSecondary: Boolean = False; IsSlave: Boolean = False);
const
  IDE_PRIMARY = $1F0;   
  IDE_SECONDARY = $170; 
  IDE_DRIVE_SELECT = $06;
  IDE_SECTOR_COUNT = $02;
  IDE_LBA_LOW = $03;
  IDE_LBA_MID = $04;
  IDE_LBA_HIGH = $05;
  IDE_COMMAND = $07;
  IDE_STATUS = $07;
  IDE_DATA = $00;
  IDE_CMD_WRITE = $30; // ATA Yazma Komutu
  IDE_STATUS_BSY = $80;
  IDE_STATUS_DRQ = $08;
  IDE_STATUS_ERR = $01;
var
  BasePort: Word;
  Drive: Byte;
  Status: Byte;
  i, j: Integer;
  P: PWord;
begin
  // Birincil veya ikincil IDE portunu seç
  if IsSecondary then
    BasePort := IDE_SECONDARY
  else
    BasePort := IDE_PRIMARY;

  // Sürücü seçimi (Master veya Slave)
  Drive := $E0; // Master sürücü için
  if IsSlave then
    Drive := Drive or $10;  // Slave sürücüyü seç

  // LBA modunda sürücüyü seç
  WritePortB(BasePort + IDE_DRIVE_SELECT, Drive or ((LBA shr 24) and $0F));

  // Sektör sayýsýný ayarla
  WritePortB(BasePort + IDE_SECTOR_COUNT, SectorCount);

  // LBA adresini ayarla
  WritePortB(BasePort + IDE_LBA_LOW, Byte(LBA));
  WritePortB(BasePort + IDE_LBA_MID, Byte(LBA shr 8));
  WritePortB(BasePort + IDE_LBA_HIGH, Byte(LBA shr 16));

  // Yazma komutunu gönder
  WritePortB(BasePort + IDE_COMMAND, IDE_CMD_WRITE);

  // Durum bayraklarýný kontrol et (Meþgul bit sýfýrlanana kadar bekle)
  repeat
    Status := ReadPortB(BasePort + IDE_STATUS);
  until (Status and IDE_STATUS_BSY) = 0;

  // Hata kontrolü
  if (Status and IDE_STATUS_ERR) <> 0 then
  begin
    Exit;  // Hata varsa çýk
  end;

  // Veri yazmaya hazýr mý kontrol et (DRQ bit kontrolü)
  if (Status and IDE_STATUS_DRQ) = 0 then
  begin
    Exit; // DRQ set deðilse veri yazýlmaz
  end;

  // Veriyi yaz (16-bit kelime bazlý yazma)
  for i := 0 to SectorCount - 1 do
  begin
    P := @Buffer[i * 512]; // Pointer ile direkt eriþim
    for j := 0 to 255 do  // 512 byte = 256 kelime (Word)
    begin
      WritePortW(BasePort + IDE_DATA, P^);  // 16-bit veri yaz
      Inc(P);
    end;
  end;

  // Yazma iþlemi tamamlandýktan sonra "Flush Cache" komutu gönder (Veriyi diske yazdýr)
  WritePortB(BasePort + IDE_COMMAND, $E7);
  
  // Komut tamamlanana kadar bekle
  repeat
    Status := ReadPortB(BasePort + IDE_STATUS);
  until (Status and IDE_STATUS_BSY) = 0;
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


procedure Fat32ToFileName(DiskName: PChar; var FileName: array of Char);
var
  i, j: Integer;
begin
  j := 0;

  // Dosya adýný kopyala (ilk 8 karakter)
  for i := 0 to 7 do
  begin
    if DiskName[i] <> ' ' then // Boþluk olmayan karakterleri ekle
    begin
      FileName[j] := DiskName[i];
      Inc(j);
    end;
  end;

  // Uzantý var mý kontrol et (sonraki 3 karakter)
  if (DiskName[8] <> ' ') or (DiskName[9] <> ' ') or (DiskName[10] <> ' ') then
  begin
    FileName[j] := '.'; // Nokta ekle
    Inc(j);

    // Uzantýyý kopyala (3 karakter)
    for i := 8 to 10 do
    begin
      if DiskName[i] <> ' ' then // Boþluk olmayan karakterleri ekle
      begin
        FileName[j] := DiskName[i];
        Inc(j);
      end;
    end;
  end;

  FileName[j] := #0; // Null-terminator ekle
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
  ReadSector(FatSector, FatBuffer);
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
  ReadSector(FatSector, FatBuffer);
  PLongWord(@FatBuffer[EntryOffset])^ := NextCluster and $0FFFFFFF;
  WriteSector(FatSector,FatBuffer);
end;


function AllocateNewCluster(var NewCluster: LongWord): Boolean;
var
  Cluster: LongWord;
begin
  Result := False;
  for Cluster := 2 to $0FFFFFEF do
  begin
    if GetNextCluster(Cluster) = FREE_CLUSTER then
    begin
      SetNextCluster(Cluster, EOC);
      NewCluster := Cluster;
      Result := True;
      Exit;
    end;
  end;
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

  while Cluster < EOC_MIN do
  begin
    for J := 0 to (SecPerClus - 1) do
    begin
      CurrentCluster := ClusterToLBA(Cluster, J);
      ReadSector(CurrentCluster , Data);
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
              WriteSector(CurrentCluster,Data);
           end;

           Result := True;
           Exit;
         end;
      end;
    end;


    Cluster := GetNextCluster(Cluster);
  end;
end;


function ReadFileContent(Cluster: LongWord;Buffer: PByteArray; Count: Integer): LongWord;
var
  ClusterOffset: LongWord;
  BytesToRead, TotalBytesRead: LongWord;
  ClusterSize: LongWord;
  TempBuffer: array[0..511] of Byte;
  SectorRead: Integer;
  FileSize:LongWord;
begin
  TotalBytesRead := 0;
  ClusterSize := SecPerClus * BytsPerSec;
  FileSize:=Count;

  while (Cluster < EOC_MIN) and (TotalBytesRead < FileSize) do
  begin
    ClusterOffset := ClusterToLBA(Cluster);
    BytesToRead := Min(ClusterSize, FileSize - TotalBytesRead);
    while BytesToRead > 0 do
    begin
      SectorRead := Min(512, BytesToRead);
      ReadSector(ClusterOffset, TempBuffer);
      Move(TempBuffer, Buffer[TotalBytesRead], SectorRead);
      TotalBytesRead := TotalBytesRead + SectorRead;
      BytesToRead := BytesToRead - SectorRead;
      Inc(ClusterOffset);
    end;

    Cluster := GetNextCluster(Cluster);
  end;

  Result := TotalBytesRead;
end;

function WriteFileContent(ACluster: LongWord; Buffer: PAnsiChar; Count: LongInt): Integer;
var
  ClusterOffset, Cluster: LongWord;
  BytesToWrite, TotalBytesWritten: LongWord;
  ClusterSize: LongWord;
  TempBuffer: array[0..511] of Byte;
  SectorWrite: Integer;
  SectorOffset: LongWord;
  NextCluster: LongWord;
begin
  TotalBytesWritten := 0;
  ClusterSize := SecPerClus * BytsPerSec;
  Cluster := ACluster;

  while (Cluster < EOC_MIN) and (TotalBytesWritten < Count) do
  begin
    SectorOffset := 0;
    BytesToWrite := Min(ClusterSize, Count - TotalBytesWritten);

    while BytesToWrite > 0 do
    begin
      SectorWrite := Min(512, BytesToWrite);
      FillChar(TempBuffer, 512, #0); // boþ byte'larý sýfýrla
      Move(Buffer[TotalBytesWritten], TempBuffer, SectorWrite);
      ClusterOffset := ClusterToLBA(Cluster, SectorOffset);
      WriteSector(ClusterOffset, TempBuffer);
      Inc(SectorOffset);
      Dec(BytesToWrite, SectorWrite);
      Inc(TotalBytesWritten, SectorWrite);
    end;

    if TotalBytesWritten < Count then
    begin
      if GetNextCluster(Cluster) >= EOC_MIN then
      begin
        if AllocateNewCluster(NextCluster) then
        begin
          SetNextCluster(Cluster, NextCluster);
          Cluster := NextCluster;
        end
        else
          Break; // Yer kalmadý
      end
      else
        Cluster := GetNextCluster(Cluster);
    end
    else
      Break;
  end;

  Result := TotalBytesWritten;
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
      Fat32ToFileName(FoundEntry.Name, Files.Name);
      Files.IsDirectory := (FoundEntry.Attributes and faDirectory) <> 0;
      Files.FileSize := FoundEntry.FileSize;
      Files.Cluster := (FoundEntry.FirstClusterHigh shl 16) or FoundEntry.FirstClusterLow;
      Files.Next := nil;
      Files.Child := nil;
      Files.Parent:=Nil;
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

  while (Cluster < EOC_MIN) and (TotalBytesRead < FileSize) do
  begin
    ClusterOffset := ClusterToLBA(Cluster);
    BytesToRead := Min(ClusterSize, FileSize - TotalBytesRead);
    while BytesToRead > 0 do
    begin
      SectorRead := Min(512, BytesToRead);
      ReadSector(ClusterOffset, TempBuffer);
      Move(TempBuffer, Buffer[TotalBytesRead], SectorRead);
      TotalBytesRead := TotalBytesRead + SectorRead;
      BytesToRead := BytesToRead - SectorRead;
      Inc(ClusterOffset);
    end;

    Cluster := GetNextCluster(Cluster);
  end;

  Result := TotalBytesRead;
end;

function WriteFile(Files :TFile;Buffer: PAnsiChar; Count: LongInt): Integer;
var
  ClusterOffset, Cluster: LongWord;
  BytesToWrite, TotalBytesWritten: LongWord;
  ClusterSize: LongWord;
  TempBuffer: array[0..511] of Byte;
  SectorWrite: Integer;
  SectorOffset: LongWord;
  NextCluster: LongWord;
begin
  TotalBytesWritten := 0;
  ClusterSize := SecPerClus * BytsPerSec;
  Cluster := Files.Cluster;

  while (Cluster < EOC_MIN) and (TotalBytesWritten < Count) do
  begin
    SectorOffset := 0;
    BytesToWrite := Min(ClusterSize, Count - TotalBytesWritten);

    while BytesToWrite > 0 do
    begin
      SectorWrite := Min(512, BytesToWrite);
      FillChar(TempBuffer, 512, #0); // boþ byte'larý sýfýrla
      Move(Buffer[TotalBytesWritten], TempBuffer, SectorWrite);
      ClusterOffset := ClusterToLBA(Cluster, SectorOffset);
      WriteSector(ClusterOffset, TempBuffer);
      Inc(SectorOffset);
      Dec(BytesToWrite, SectorWrite);
      Inc(TotalBytesWritten, SectorWrite);
    end;

    if TotalBytesWritten < Count then
    begin
      if GetNextCluster(Cluster) >= EOC_MIN then
      begin
        if AllocateNewCluster(NextCluster) then
        begin
          SetNextCluster(Cluster, NextCluster);
          Cluster := NextCluster;
        end
        else
          Break; // Yer kalmadý
      end
      else
        Cluster := GetNextCluster(Cluster);
    end
    else
      Break;
  end;

  Result := TotalBytesWritten;
end;


function CreateFileContent(Cluster: LongWord; FileName: PChar;Attr: Byte): Boolean;
const
  Attrib_Read_Only = $01;  // Salt okunur
  Attrib_Hidden = $02;     // Gizli
  Attrib_System = $04;     // Sistem dosyasý
var
  DirectoryEntry: TDirectoryEntry;
  Data: array[0..511] of Byte;
  NewCluster, CurrentCluster: LongWord;
  EntryOffset, j: Integer;
  ConvertedName: array[0..11] of Char;
begin
  Result := False;

  while Cluster < $0FFFFFF8 do
  begin
    for j := 0 to (SecPerClus - 1) do
    begin
      CurrentCluster := ClusterToLBA(Cluster, j);
      ReadSector(CurrentCluster, Data);

      for EntryOffset := 0 to (512 div SizeOf(TDirectoryEntry)) - 1 do
      begin
        if Data[EntryOffset * SizeOf(TDirectoryEntry)] = $00 then
        begin
          if AllocateNewCluster(NewCluster) then
          begin
            FileNameToFat32(FileName, ConvertedName);
            FillChar(DirectoryEntry, SizeOf(DirectoryEntry), 0);
            Move(ConvertedName[0], DirectoryEntry.Name[0], 11);
            DirectoryEntry.Attributes :=Attr;// Attrib_Read_Only or Attrib_Hidden or Attrib_System;
            DirectoryEntry.FirstClusterLow := NewCluster and $FFFF;
            DirectoryEntry.FirstClusterHigh := NewCluster shr 16;
            DirectoryEntry.FileSize := 0;
            Move(DirectoryEntry, Data[EntryOffset * SizeOf(TDirectoryEntry)], SizeOf(TDirectoryEntry));
            WriteSector(CurrentCluster, Data);
            Result := True;
            Exit;
          end
          else
          begin
            Result := False;
            Exit;
          end;
        end;
      end;
    end;


    Cluster := GetNextCluster(Cluster);
  end;
end;


function CreateFile(FileName: PChar): Boolean;
var
  I, J: integer;
  DirectoryName: array[0..32] of char;
  Cluster: LongWord;
  FoundEntry: TDirectoryEntry;
begin
  Result := False;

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

  Result:=CreateFileContent(Cluster,PChar(@DirectoryName[0]),$20)
end;






procedure ListFiles(Parent: PFile;ParentCluster: LongWord=0);
var
  CurrentCluster: LongWord;
  Data: array[0..511] of Byte;
  FoundEntry: TDirectoryEntry;
  i, J, Y, EntryOffset: Integer;
  ChildFiles, Sibling: PFile;
  Cluster: LongWord;
begin
   Sibling := nil;

   if ParentCluster<> 0 then
     Cluster:=ParentCluster
   else
     Cluster:=Parent^.Cluster;

  while Cluster < $0FFFFFF8 do
  begin
    // Sektör baþýna cluster hesaplamasý
    for J := 0 to (SecPerClus - 1) do
    begin
      CurrentCluster := ClusterToLBA(Cluster, J);
      ReadSector(CurrentCluster, Data);

      for i := 0 to 15 do
      begin
       EntryOffset := i * SizeOf(TDirectoryEntry);

        // Giriþi al
        Move(Data[EntryOffset],FoundEntry, SizeOf(TDirectoryEntry));

        // Dizin sonu kontrolü
        if FoundEntry.Name[0] = #$00 then
          Exit; // Dizin sonuna geldik

        // Silinmiþ dosyalarý atla
        if FoundEntry.Name[0] = #$E5 then
          Continue;

      if FoundEntry.FileSize > (32767) then
         Continue;

      if (FoundEntry.Attributes and faHidden) <> 0  then
         Continue;


      ChildFiles:= PFile(MemAlloc(SizeOf(TFile)));
      Fat32ToFileName(FoundEntry.Name, ChildFiles^.Name);
      ChildFiles^.IsDirectory := (FoundEntry.Attributes and faDirectory) <> 0;
      ChildFiles^.FileSize := FoundEntry.FileSize;
      ChildFiles^.Cluster := (FoundEntry.FirstClusterHigh shl 16) or FoundEntry.FirstClusterLow;
      ChildFiles^.Next := nil;
      ChildFiles^.Child := nil;
      ChildFiles^.Parent:=Parent;


      if Parent^.Child = nil then
         Parent^.Child := childFiles
      else
      begin
      Sibling := Parent^.Child;
      while sibling^.Next <> nil do
       Sibling := Sibling^.Next;

       Sibling^.Next := ChildFiles;
     end;

     
      if ChildFiles^.IsDirectory then
      begin
         ListFiles(ChildFiles,ChildFiles^.Cluster);
      end;


     end;
   end;

    // FAT tablosundan bir sonraki cluster'ý al
    Cluster := GetNextCluster(Cluster);
  end;
end;


function FindFile(Parent: PFile; FileName: PChar): PFile;
var
  Current: PFile;
begin
  Result := nil;
  Current := Parent^.Child;

  while Current <> nil do
  begin
    if (not Current^.IsDirectory) and (StrLIComp(Current^.Name, FileName, 11) = 0) then
    begin
      Result := Current;
      Exit;
    end;
    Current := Current^.Next;
  end;
end;

function FindDrectory(Parent: PFile; FileName: PChar): PFile;
var
  Current: PFile;
begin
  Result := nil;
  Current := Parent^.Child;

  while Current <> nil do
  begin
    if (Current^.IsDirectory) and (StrLIComp(Current^.Name, FileName, 11) = 0) then
    begin
      Result := Current;
      Exit;
    end;
    Current := Current^.Next;
  end;
end;

function FindDirectory(Parent: PFile; FileName: PChar): PFile;
var
  Current, Found: PFile;
begin
  Result := nil;
  if Parent = nil then Exit;

  Current := Parent^.Child;
  while Current <> nil do
  begin
    // Eðer isim eþleþiyorsa ve bu bir dizinse sonucu döndür
    if (Current^.IsDirectory) and (StrLIComp(Current^.Name, FileName, 11) = 0) then
    begin
      Result := Current;
      Exit;
    end;

    // Eðer bu bir dizinse, içeriðinde arama yap (Recursive Çaðrý)
    if Current^.IsDirectory then
    begin
      Found := FindDirectory(Current, FileName);
      if Found <> nil then
      begin
        Result := Found;
        Exit;
      end;
    end;

    // Bir sonraki düðüme geç
    Current := Current^.Next;
  end;
end;


function FindFileRecursive(Parent: PFile; FileName: PChar): PFile;
var
  Current, Found: PFile;
begin
  Result := nil;
  Current := Parent^.Child;

  while Current <> nil do
  begin
    // Eðer dosya adý eþleþirse, sonucu döndür.  (StrComp(@Current^.Name, FileName) = 0)
    if (not Current^.IsDirectory) and  CompareMem(UpCase(@Current^.Name[0]),UpCase(FileName),11) then 
    begin
      Result := Current;
      Exit;
    end;

    // Eðer bir klasörse, içine gir ve tekrar ara.
    if Current^.IsDirectory then
    begin
      Found := FindFileRecursive(Current, FileName);
      if Found <> nil then
      begin
        Result := Found;
        Exit;
      end;
    end;

    // Bir sonraki dosyaya geç
    Current := Current^.Next;
  end;
end;


function FindFileAddr(Parent: PFile; FileName: PChar): LongWord;
var
  Current, Found: PFile;
begin
  Result :=0;
  Current := Parent^.Child;

  while Current <> nil do
  begin
    // Eðer dosya adý eþleþirse, sonucu döndür.  (StrComp(@Current^.Name, FileName) = 0)
    if (not Current^.IsDirectory) and  CompareMem(UpCase(@Current^.Name[0]),UpCase(FileName),11) then
    begin
     // FileSize:=Current^.FileSize;
      Result := Current^.MemAddress;
      Exit;
    end;

    // Eðer bir klasörse, içine gir ve tekrar ara.
    if Current^.IsDirectory then
    begin
      Found := FindFileRecursive(Current, FileName);
      if Found <> nil then
      begin
        Result := Found^.MemAddress;
        Exit;
      end;
    end;

    // Bir sonraki dosyaya geç
    Current := Current^.Next;
  end;
end;



function CountFiles(Parent: PFile): Integer;
var
  Current: PFile;
  Count: Integer;
begin
  Count := 0;
  Current := Parent^.Child;

  while Current <> nil do
  begin
     Inc(Count);
    Current := Current^.Next;
  end;

  Result := Count;
end;



procedure LoadAllFilesToMemory(Parent: PFile; var MemoryStart: LongWord);
var
  Current: PFile;
begin
  Current := Parent^.Child;

  while Current <> nil do
  begin
    // Eðer dosya ise belleðe kopyala
    if not Current^.IsDirectory then
    begin
      Current^.MemAddress := MemoryStart;  // Bellek adresini kaydet
      ReadFileContent(Current^.Cluster, PByteArray(MemoryStart), Current^.FileSize);
      Inc(MemoryStart, Current^.FileSize);  // Yeni bellek adresini güncelle
    end;

    // Eðer klasörse içine gir ve içindeki dosyalarý da yükle
    if Current^.IsDirectory then
      LoadAllFilesToMemory(Current, MemoryStart);

    Current := Current^.Next;
  end;
end;





procedure GetDiskUsage(var TotalSize, UsedSize, FreeSize: Integer);
var
  FAT: array[0..511] of Byte;  // 512 bayt = 1 sektör (Byte dizisi)
  FATStart: LongWord;
  TotalClusters, FreeClusters, UsedClusters, ClusterIndex: LongWord;
  FATEntry: LongWord;
begin
  // Toplam disk boyutu
  TotalSize := BytsPerSec * TotSec32;

  // FAT baþlangýç sektörü
  FATStart := RsvdSecCnt;

  // Toplam küme sayýsý
  TotalClusters := (TotSec32 - RsvdSecCnt - (NumFATs * FATSz32)) div SecPerClus;
  FreeClusters := 0;

  // FAT tablosunu oku
  for ClusterIndex := 2 to TotalClusters do
  begin
    // FAT sektörünü oku (array of Byte kullanýyoruz)
    ReadSector(FATStart + (ClusterIndex div (BytsPerSec div 4)), FAT);  

    // 4 baytlýk FAT giriþini al
    FATEntry := LongWord(FAT[(ClusterIndex mod (BytsPerSec div 4)) * 4]) or
                (LongWord(FAT[(ClusterIndex mod (BytsPerSec div 4)) * 4 + 1]) shl 8) or
                (LongWord(FAT[(ClusterIndex mod (BytsPerSec div 4)) * 4 + 2]) shl 16) or
                (LongWord(FAT[(ClusterIndex mod (BytsPerSec div 4)) * 4 + 3]) shl 24);

    // Boþ küme kontrolü
    if (FATEntry = 0) or (FATEntry = $FFFFFFFF) then
      Inc(FreeClusters);
  end;

  // Kullanýlan kümeler
  UsedClusters := TotalClusters - FreeClusters;

  // Alan hesaplamalarý
  FreeSize := FreeClusters * BytsPerSec * SecPerClus;
  UsedSize := UsedClusters * BytsPerSec * SecPerClus;
end;






procedure Fat32_Init();
var
 BootSector:PBootSector32;
 Buffer:array[0..511] of Byte ;
 MemStart: LongWord;

begin

    ReadSector(0,Buffer);
    BootSector:=PBootSector32(@Buffer[0]);
    BytsPerSec:=BootSector^.BPB_BytsPerSec ;
    SecPerClus:=BootSector^.BPB_SecPerClus ;
    RsvdSecCnt:=BootSector^.BPB_RsvdSecCnt ;
    NumFATs:=BootSector^.BPB_NumFATs ;
    RootEntCnt:=BootSector^.BPB_RootEntCnt ;
    TotSec32:=BootSector^.BPB_TotSec32 ;
    FATSz32:=BootSector^.BPB_FATSz32 ;
    RootClus:=BootSector^.BPB_RootClus ;
    RootFile:=nil;
    RootFile:= PFile(MemAlloc(SizeOf(TFile)));
    RootFile^.Child:=Nil;
    RootFile^.Next:=Nil;
    RootFile^.Parent:=Nil;

    GetDiskUsage(TotalSize, UsedSize, FreeSize);
    RootFile^.Cluster:=RootClus;

    ListFiles(RootFile);



    MemStart :=($20000);  // Bellek baþlangýç adresi
    LoadAllFilesToMemory(RootFile, MemStart);


   

end;
