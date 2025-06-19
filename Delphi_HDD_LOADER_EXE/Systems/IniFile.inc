{$H-}  // short string modu

type
  TByteBuffer = array[0..1023] of Byte;

function ReadINI(FileContent: PChar; Key: PChar): PChar;
var
  Line, Ptr, KPtr: PChar;
  TempKey: array[0..255] of Char;
begin
  Result := Nil;
  Line := FileContent;
  
  while Line^ <> #0 do
  begin
    Ptr := Line;
    KPtr := TempKey;

    // Anahtar kýsmýný kopyala
    while (Ptr^ <> '=') and (Ptr^ <> #0) and (Ptr^ <> #13) and (Ptr^ <> #10) do
    begin
      KPtr^ := Ptr^;
      Inc(KPtr);
      Inc(Ptr);
    end;
    KPtr^ := #0;

    if (StrComp(UpCase(TempKey), UpCase(Key)) = 0) and (Ptr^ = '=') then
    begin
      Inc(Ptr); // '=' den sonrasýna geç

      // Satýr sonunu geçici olarak #0 yap
      Result := Ptr;
      while (Ptr^ <> #0) and (Ptr^ <> #13) and (Ptr^ <> #10) do
        Inc(Ptr);
      Ptr^ := #0;
      Exit;
    end;

    // Bir sonraki satýra geç
    while (Line^ <> #0) and (Line^ <> #10) do
      Inc(Line);
    if Line^ = #10 then
      Inc(Line);
  end;
end;

procedure WriteINI(var Buffer: TByteBuffer; Key, Value: PChar);
var
  TempBuf: array[0..1023] of Char;
  SrcPtr, DestPtr: PChar;
  LineStart, KeyEnd, LineEnd: PChar;
  Found: Boolean;
begin
  Move(Buffer, TempBuf, SizeOf(Buffer));
  SrcPtr := TempBuf;
  DestPtr := @Buffer;
  Found := False;

  while SrcPtr^ <> #0 do
  begin
    LineStart := SrcPtr;
    LineEnd := SrcPtr;
    while (LineEnd^ <> #0) and (LineEnd^ <> #10) and (LineEnd^ <> #13) do Inc(LineEnd);
    KeyEnd := LineStart;
    while (KeyEnd^ <> '=') and (KeyEnd < LineEnd) do Inc(KeyEnd);

    if (KeyEnd^ = '=') and (StrLComp(UpCase(LineStart), UpCase(Key), KeyEnd - LineStart) = 0) then
    begin
      StrCopy(DestPtr, Key); Inc(DestPtr, StrLen(Key));
      DestPtr^ := '='; Inc(DestPtr);
      StrCopy(DestPtr, Value); Inc(DestPtr, StrLen(Value));
      StrCopy(DestPtr, #13#10); Inc(DestPtr, 2);
      Found := True;
      while (SrcPtr^ <> #0) and (SrcPtr^ <> #10) and (SrcPtr^ <> #13) do Inc(SrcPtr);
      while (SrcPtr^ = #10) or (SrcPtr^ = #13) do Inc(SrcPtr);
    end
    else
    begin
      while (SrcPtr^ <> #0) and (SrcPtr^ <> #10) and (SrcPtr^ <> #13) do
      begin DestPtr^ := SrcPtr^; Inc(SrcPtr); Inc(DestPtr); end;
      while (SrcPtr^ = #10) or (SrcPtr^ = #13) do
      begin DestPtr^ := SrcPtr^; Inc(SrcPtr); Inc(DestPtr); end;
    end;
  end;

  if not Found then
  begin
    StrCopy(DestPtr, Key); Inc(DestPtr, StrLen(Key));
    DestPtr^ := '='; Inc(DestPtr);
    StrCopy(DestPtr, Value); Inc(DestPtr, StrLen(Value));
    StrCopy(DestPtr, #13#10);
  end;
end;


function CompareINIValue(FileName, Key, Deger: PChar): Boolean;
var
  Buffer: TByteBuffer;
  p: PChar;
  IniFile:TFile;
begin
  // Belleði temizle
  FillChar(Buffer, SizeOf(Buffer), #0);

  // Dosyayý oku
    OpenFile(IniFile,FileName);
    ReadFile(IniFile,@Buffer[0],SizeOf(Buffer));
   // Ýlgili deðeri al
  p := ReadINI(@Buffer, Key);

  // Null kontrolü ve karþýlaþtýrma
  if (p <> nil) and (StrComp(UpCase(p), UpCase(Deger)) = 0) then
    Result := True
  else
    Result := False;
end;


procedure ReadINIFile(FileName, Key: PChar; Output: pchar);
var
  Buffer:TByteBuffer;
  ValuePtr: PChar;
  IniFile:TFile;
begin
  FillChar(Buffer, SizeOf(Buffer), #0);
  OpenFile(IniFile,FileName);
  ReadFile(IniFile,@Buffer[0],SizeOf(Buffer));
  ValuePtr := ReadINI(@Buffer, Key);
  if ValuePtr <> nil then
    StrLCopy(@Output[0], ValuePtr, StrLen(ValuePtr));


end;

procedure WriteINIFile(FileName, Key, Value: PChar);
var
  Buffer: TByteBuffer;
  IniFile:TFile;
begin
  FillChar(Buffer, SizeOf(Buffer), #0);
  OpenFile(IniFile,FileName);
  ReadFile(IniFile,@Buffer[0],SizeOf(Buffer));
  WriteINI(Buffer, Key, Value);
  WriteFile(IniFile, @Buffer[0],SizeOf(Buffer));
end;


