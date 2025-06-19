

var
 login:boolean=false;

function SimpleFormat(const Template: PChar; const Args: array of PChar): PChar;
var
  i, j, k, tLen: Integer;
  Output: array[0..4095] of AnsiChar;
  ArgIndex: Integer;
begin
  Result:='';
  FillChar(Output, SizeOf(Output), #0);
  Result:=@Output[0];
  i := 0;
  j := 0;
  tLen := StrLen(Template);

  while (i < tLen) and (j < High(Output)) do
  begin
    if (Template[i] = '$') and (Template[i+1] = 'S') then
    begin
      // $S, $S1, $S2 gibi
      Inc(i, 2);
      if (Template[i] in ['0'..'9']) then
      begin
        ArgIndex := Ord(Template[i]) - Ord('0');
        Inc(i);
      end
      else
        ArgIndex := 0;

      if (ArgIndex <= High(Args)) then
      begin
        k := 0;
        while (Args[ArgIndex][k] <> #0) and (j < High(Output)) do
        begin
          Output[j] := Args[ArgIndex][k];
          Inc(j);
          Inc(k);
        end;
      end;
    end
    else
    begin
      Output[j] := Template[i];
      Inc(i);
      Inc(j);
    end;
  end;

  Output[j] := #0;
  //GetMem(Result, j + 1);
 // StrCopy(Result, Output);
end;




procedure ParseHTTPRequest(const data: array of byte; var FileName: array of AnsiChar);
var
  i, j: Integer;
begin
  FillChar(FileName[0], 255, #0);

  i := 4;  // 'GET ' sonrasý
  j := 0;

  // Atla: ilk karakter '/' ise onu geç
  if data[i] = Ord('/') then
    Inc(i);

  // Dosya adýný al, boþluk veya sýfýra kadar
  while (data[i] <> 32) and (data[i] <> 0) and (j < High(FileName)) do
  begin
    FileName[j] := AnsiChar(data[i]);
    Inc(i);
    Inc(j);
  end;



  // Eðer dosya adý boþsa, 'index.htm' varsayýlan olarak ata
 // if FileName[0] = #0 then
  //  StrCat(FileName, 'login.htm');
end;




function GetContentTypeFromExtension(const FileName: PChar): PChar;
var
  ext: PChar;
begin
  ext := StrRScan(FileName, '.');
  if ext = nil then
    Result := 'application/octet-stream'
  else if StrComp(ext, '.htm') = 0 then
    Result := 'text/html'
  else if StrComp(ext, '.css') = 0 then
    Result := 'text/css'
  else if StrComp(ext, '.js') = 0 then
    Result := 'application/javascript'
  else if StrComp(ext, '.ico') = 0 then
    Result := 'image/x-icon'
  else if StrComp(ext, '.bmp') = 0 then
    Result := 'image/bmp'
  else if StrComp(ext, '.jpg') = 0 then
    Result := 'image/jpg'
  else

    Result := 'application/octet-stream';
end;



procedure ParseHTTPPostRequest(const data: array of byte; var FileName: array of AnsiChar; var BodyData: array of AnsiChar);
var
  i, j, len: Integer;
  HeaderEnd: Integer;
begin
  FillChar(FileName[0], 255, #0);
  FillChar(BodyData[0], 255, #0);

  i := 5; // 'POST ' sonrasý
  j := 0;

  // '/' ile baþlayan path'i al
  if data[i] = Ord('/') then
    Inc(i);

  while (data[i] <> 32) and (data[i] <> 0) and (j < High(FileName)) do
  begin
    FileName[j] := AnsiChar(data[i]);
    Inc(i);
    Inc(j);
  end;

  if FileName[0] = #0 then
    StrLCopy(FileName, 'index.htm', 11);

  // Gövde verisini bul: \r\n\r\n sonrasý baþlar
  len := Length(data);      //  Length
  HeaderEnd := -1;

  for i := 0 to len -4  do
  begin
    if (data[i] = 13) and (data[i+1] = 10) and (data[i+2] = 13) and (data[i+3] = 10) then
    begin
      HeaderEnd := i + 4;
      Break;
    end;
  end;

  // BodyData'ya kopyala (null-terminator dahil)
  if HeaderEnd > 0 then
  begin
    j := 0;
    while (HeaderEnd < len) and (j < Length(BodyData) - 1) do  //  Length(BodyData)
    begin
      BodyData[j] := AnsiChar(data[HeaderEnd]);
      Inc(HeaderEnd);
      Inc(j);
    end;
    BodyData[j] := #0; // null-terminator ekle
  end;
end;


procedure ParseURLEncodedData(const BodyData: array of AnsiChar; var Username, Password: array of AnsiChar);
var
  i, j: Integer;
  key, value: array[0..63] of AnsiChar;
  inKey: Boolean;
  keyPtr, valPtr: PAnsiChar;
begin
  FillChar(Username[0], Length(Username), #0);
  FillChar(Password[0], Length(Password), #0);

  i := 0;
  inKey := True;
  keyPtr := @key;
  valPtr := @value;
  FillChar(key, SizeOf(key), #0);
  FillChar(value, SizeOf(value), #0);

  while (BodyData[i] <> #0) do
  begin
    if BodyData[i] = '=' then
    begin
      inKey := False;
      Inc(i);
      Continue;
    end
    else if BodyData[i] = '&' then
    begin
      // key-value çifti bitti, kontrol et
      if StrComp(key, 'username') = 0 then
        StrLCopy(Username, value, Length(Username)-1)
      else if StrComp(key, 'password') = 0 then
        StrLCopy(Password, value, Length(Password)-1);

      // Sýfýrla
      FillChar(key, SizeOf(key), #0);
      FillChar(value, SizeOf(value), #0);
      keyPtr := @key;
      valPtr := @value;
      inKey := True;

      Inc(i);
      Continue;
    end;

    if inKey then
    begin
      keyPtr^ := BodyData[i];
      Inc(keyPtr);
    end
    else
    begin
      valPtr^ := BodyData[i];
      Inc(valPtr);
    end;

    Inc(i);
  end;

  // son key-value çifti (sonra '&' gelmezse)
  if StrComp(key, 'username') = 0 then
    StrLCopy(Username, value, Length(Username)-1)
  else if StrComp(key, 'password') = 0 then
    StrLCopy(Password, value, Length(Password)-1);
end;



procedure FindURLEncodedData(const BodyData: array of AnsiChar; const KeyName: PChar; var Output: array of AnsiChar);
var
  i: Integer;
  key, value: array[0..63] of AnsiChar;
  keyLen, valLen: Integer;
  inKey: Boolean;
begin
  FillChar(Output[0], Length(Output), #0);
  FillChar(key, SizeOf(key), #0);
  FillChar(value, SizeOf(value), #0);
  i := 0;
  inKey := True;
  keyLen := 0;
  valLen := 0;

  while BodyData[i] <> #0 do
  begin
    if BodyData[i] = '=' then
    begin
      inKey := False;
      Inc(i);
      Continue;
    end
    else if BodyData[i] = '&' then
    begin
      key[keyLen] := #0;
      value[valLen] := #0;

      if StrComp(key, KeyName) = 0 then
      begin
        StrLCopy(Output, value, Length(Output) - 1);
        Exit;
      end;

      FillChar(key, SizeOf(key), #0);
      FillChar(value, SizeOf(value), #0);
      keyLen := 0;
      valLen := 0;
      inKey := True;
      Inc(i);
      Continue;
    end;

    if inKey then
    begin
      if keyLen < High(key) then
      begin
        key[keyLen] := BodyData[i];
        Inc(keyLen);
      end;
    end
    else
    begin
      if valLen < High(value) then
      begin
        value[valLen] := BodyData[i];
        Inc(valLen);
      end;
    end;

    Inc(i);
  end;

  // son key-value çifti
  key[keyLen] := #0;
  value[valLen] := #0;

  if StrComp(key, KeyName) = 0 then
    StrLCopy(Output, value, Length(Output) - 1);
end;




procedure IntToCharArray(Value: Integer; var Buffer: array of Char);
var
  I, Digit: Integer;
  Temp: array[0..9] of Char;
  Count: Integer;
begin
  Count := 0;
  if Value = 0 then
  begin
    Buffer[0] := '0';
    Buffer[1] := #0;
    Exit;
  end;

  while Value > 0 do
  begin
    Digit := Value mod 10;
    Temp[Count] := Char(Ord('0') + Digit);
    Inc(Count);
    Value := Value div 10;
  end;

  // Sayýyý ters çevirerek Buffer'e kopyala
  for I := 0 to Count - 1 do
    Buffer[I] := Temp[Count - I - 1];

  Buffer[Count] := #0; // Null terminator ekle
end;











