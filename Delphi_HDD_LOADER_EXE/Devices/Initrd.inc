type
  PTARHeader = ^TTARHeader;
  TTARHeader = record
    name: array[0..99] of Char;
    mode: array[0..7] of Char;
    uid: array[0..7] of Char;
    gid: array[0..7] of Char;
    size: array[0..11] of Char;
    mtime: array[0..11] of Char;
    chksum: array[0..7] of Char;
    typeflag: Char;
    linkname: array[0..99] of Char;
    magic: array[0..5] of Char;
    version: array[0..1] of Char;
    uname: array[0..31] of Char;
    gname: array[0..31] of Char;
    devmajor: array[0..7] of Char;
    devminor: array[0..7] of Char;
    prefix: array[0..130] of Char;
    atime: array[0..11] of Char;
    ctime: array[0..11] of Char;
  end;

type
  PInitrd = ^TInitrd;
  TInitrd = record
    Name: array[0..99] of Char;  // Dosya veya klasör adý
    Addr: LongWord;               // Dosyanýn baþlangýç adresi
    Size: Integer;               // Dosya boyutu
    Parent, Child, Next: PInitrd; // Aðaca baðlantýlar
  end;




procedure AddFileOrDir(var Parent: PInitrd; Name: PChar; Addr: LongWord; Size: Integer);
var
  NewNode, LastChild: PInitrd;
begin
   NewNode:=PInitrd(MemAlloc(SizeOf(TInitrd)));
  StrCopy(NewNode^.Name, Name);
  NewNode^.Addr := Addr;
  NewNode^.Size := Size;
  NewNode^.Parent := Parent;
  NewNode^.Child := nil;
  NewNode^.Next := nil;

  if Parent^.Child = nil then
    Parent^.Child := NewNode
  else
  begin
    LastChild := Parent^.Child;
    while LastChild^.Next <> nil do
      LastChild := LastChild^.Next;
    LastChild^.Next := NewNode;
  end;
end;

function FindFileOrDir(Root: PInitrd; Name: PChar): PInitrd;
var
  Current: PInitrd;
begin
  Result := nil;
  Current := Root^.Child;
  
  while Current <> nil do
  begin
    if StrComp(Current^.Name, Name) = 0 then
    begin
      Result := Current;
      Exit;
    end;
    Current := Current^.Next;
  end;
end;

function CountFilesAndDirs(Root: PInitrd): Integer;
var
  Current: PInitrd;
begin
  Result := 0;
  Current := Root^.Child;
  
  while Current <> nil do
  begin
    Inc(Result);
    Current := Current^.Next;
  end;
end;


function OctalToDecimal(OctalStr: array of Char): Integer;
var
  I, Value: Integer;
begin
  Value := 0;
  for I := 0 to Length(OctalStr) - 1 do
  begin
    if (OctalStr[I] < '0') or (OctalStr[I] > '7') then Break;
    Value := (Value * 8) + (Ord(OctalStr[I]) - Ord('0'));
  end;
  Result := Value;
end;


procedure ParseTAR(StartAddress: LongWord; Root: PInitrd);
var
  Header: PTARHeader;
  CurrentAddr: LongWord;
  FileSize, BlockSize: Integer;
begin
  CurrentAddr :=(StartAddress);

  while True do
  begin
    Header := PTARHeader(CurrentAddr);

    // TAR sonunda boþ blok varsa çýk
    if (Header^.name[0] = #0) then Break;

    // Dosya boyutunu Octal'den Decimal'e çevir
    FileSize := OctalToDecimal(Header^.size);

    // Dosyayý Initrd yapýsýna ekle
    AddFileOrDir(Root, Header^.name, CurrentAddr + 512, FileSize);

    // 512-byte header + içeriði atlayarak ilerle
    BlockSize := ((FileSize + 511) div 512) * 512;
    Inc(CurrentAddr, 512 + BlockSize);
  end;
end;



function Initrd_Addr(FileName:PChar):LongWord;
var
  Header: PTARHeader;
  CurrentAddr: LongWord;
  FileSize, BlockSize: Integer;
begin
  CurrentAddr :=($10000);

  while True do
  begin
    Header := PTARHeader(CurrentAddr);

    // TAR sonunda boþ blok varsa çýk
    if (Header^.name[0] = #0) then Break;

    // Dosya boyutunu Octal'den Decimal'e çevir
    FileSize := OctalToDecimal(Header^.size);

    if (StrComp(UpCase(FileName),UpCase(pChar(@Header^.name[0]))) = 0) then
    begin
      Result:=CurrentAddr + 512;
      Exit;
    end;

   

    // 512-byte header + içeriði atlayarak ilerle
    BlockSize := ((FileSize + 511) div 512) * 512;
    Inc(CurrentAddr, 512 + BlockSize);
  end;
end;


 { Initrd_Init();
    InitrdRoot:=PInitrd(MemAlloc(SizeOf(TInitrd)));
    InitrdRoot^.Name := 'root';
    InitrdRoot^.Parent := nil;
    InitrdRoot^.Child := nil;
    InitrdRoot^.Next := nil;
    ParseTAR($10000, InitrdRoot); }

{
procedure Initrd_Init();
var
  Buffer: PAnsiChar;
  Size: Integer;
  Cluster: LongWord;
  DestAddr: Pointer;
begin
  Size := ReadFile1('Initrd.tar', Cluster);
  Buffer := PAnsiChar(MemAlloc(Size));
  ReadFileContent(Cluster, Buffer, Size);

  // Bellekte $10000 adresine kopyala
  DestAddr := Pointer($10000);
  Move(Buffer^, DestAddr^, Size);
end;





}













