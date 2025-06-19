

var
  IpAddr: array[0..3] of Byte;
  IsIpAllocated: Boolean;

  OfferedIP: LongWord;
  ServerIP: LongWord;

  function MakeDHCPDiscoverPacket(out Packet: TDhcpPacket): Integer;forward;



procedure GetHostAddr(var Addr: array of Byte);
begin
  Move(IpAddr, Addr, Length(IpAddr));
end;

procedure DhcpDiscover();
var
  Dhcp:TDhcpPacket;
  Packet: array[0..SizeOf(TDhcpPacket)-1] of Byte absolute DHCP;
  Len: Integer;
  Timeout: LongWord;
begin
  // DISCOVER gönder
  Len := MakeDHCPDiscoverPacket(Dhcp);
  SendUDPPacket(0, $FFFFFFFF, 68, 67, Packet, Len);

  {
  DhcpState := dsDiscoverSent;
  Timeout := GetTickCount + 5000;

  // OFFER bekle (polling loop)
  while (DhcpState <> dsOfferReceived) and (GetTickCount < Timeout) do ;

  if DhcpState = dsOfferReceived then
  begin
    // REQUEST gönder
    Len := MakeDHCPRequestPacket(Packet, OfferedIP, ServerIP);
    SendUDPPacket(0, $FFFFFFFF, 68, 67, @Packet, Len);
    DhcpState := dsRequestSent;

    Timeout := GetTickCount + 5000;
    while (DhcpState <> dsAckReceived) and (GetTickCount < Timeout) do ;

    if DhcpState = dsAckReceived then
      ShowMessage('IP alýndý.')
    else
      ShowMessage('ACK gelmedi.');
  end
  else
    ShowMessage('OFFER gelmedi.'); }
end;



function GetDhcpMessageType(const Packet: TDhcpPacket): Byte;
var
  i: Integer;
begin
  i := 0;
  while i < Length(Packet.Options) do
  begin
    if Packet.Options[i] = 255 then Break;
    if Packet.Options[i] = 53 then
    begin
      Result := Packet.Options[i + 2];
      Exit;
    end;
    i := i + 2 + Packet.Options[i + 1];
  end;
  Result := 0;
end;

function GetDhcpServerIdentifier(const Packet: TDhcpPacket): LongWord;
var
  i: Integer;
begin
  i := 0;
  while i < Length(Packet.Options) do
  begin
    if Packet.Options[i] = 255 then Break;
    if Packet.Options[i] = 54 then
    begin
      Move(Packet.Options[i + 2], Result, 4);
      Exit;
    end;
    i := i + 2 + Packet.Options[i + 1];
  end;
  Result := 0;
end;




procedure DhcpHandlePacket(const Packet: TDhcpPacket);
var
  MsgType: Byte;
  STR:PCHAR;
begin
  if Packet.Op <> 2 then Exit; // sadece cevaplar

  MsgType := GetDhcpMessageType(Packet);

 // ShowMessage(IntToStr(MsgType));
  case MsgType of
    2: begin // OFFER
      Move(Packet.YiAddr, OfferedIP, 4);
      ServerIP := GetDhcpServerIdentifier(Packet);

    // ShowMessage('OK');
    end;
    5: begin // ACK
      Move(Packet.YiAddr, IpAddr, 4);
      IntToHex(htonl(Packet.YiAddr),6,str);
      IsIpAllocated := True;
     
    // ShowMessage(str);
    end;
  end;
end;


function GetDhcpOptions(var Packet: TDhcpPacket; TypeID: Byte): PByte;
var
  Options: PByte;
  CurrType, Len: Byte;
begin
  Result := nil;
  Options := @Packet.Options;
  Inc(Options, 4); // Magic Cookie'yi atla

  while Options^ <> $FF do  // Sonlandýrma iþaretine kadar döngü devam eder
  begin
    CurrType := Options^;      // Seçenek türünü al
    Inc(Options);              // Bir sonraki byte'a geç
    Len := Options^;           // Uzunluk bilgisini al
    Inc(Options);              // Veri kýsmýna geç

    if CurrType = TypeID then  // Aranan tür mü?
    begin
      Result := Options;       // Bulunan deðerin adresini döndür
      Exit;
    end;

    Inc(Options, Len);         // Bir sonraki seçeneðe geç
  end;
end;




function MakeDHCPDiscoverPacket(out Packet: TDhcpPacket): Integer;
var
  i: Integer;
  GetMac:array[0..5] of byte;
begin
  FillChar(Packet, SizeOf(Packet), #0);
  Packet.Op := 1;
  Packet.Htype := 1;
  Packet.Hlen := 6;
  Packet.Xid := $12345678;
  Packet.Flags := $8000;
  Packet.MagicCookie := $63825363;

  // MAC adresini ekle
   GetMacAddr(GetMac);
  for i := 0 to 5 do
    Packet.ChAddr[i] := GetMac[i]; // senin MAC alma fonksiyonun

  // DHCP Discover Options
  i := 0;
  Packet.Options[i] := 53; Inc(i); // Message Type
  Packet.Options[i] := 1; Inc(i);
  Packet.Options[i] := 1; Inc(i); // Discover

  // Parametre isteði listesi
  Packet.Options[i] := 55; Inc(i);
  Packet.Options[i] := 2; Inc(i);
  Packet.Options[i] := 1; Inc(i); // Subnet mask
  Packet.Options[i] := 3; Inc(i); // Router

  Packet.Options[i] := 255; // End option
  Result := SizeOf(Packet);
end;

function MakeDHCPRequestPacket(out Packet: TDhcpPacket; const OfferedIP, ServerIP: LongWord): Integer;
var
  i: Integer;
  GetMac:array[0..5] of byte;
begin
  FillChar(Packet, SizeOf(Packet), #0);
  Packet.Op := 1;
  Packet.Htype := 1;
  Packet.Hlen := 6;
  Packet.Xid := $12345678;
  Packet.Flags := $8000;
  Packet.MagicCookie := $63825363;


  GetMacAddr(GetMac);
  for i := 0 to 5 do
    Packet.ChAddr[i] := GetMac[i];

  i := 0;
  Packet.Options[i] := 53; Inc(i); // Message Type
  Packet.Options[i] := 1; Inc(i);
  Packet.Options[i] := 3; Inc(i); // Request

  // Requested IP
  Packet.Options[i] := 50; Inc(i);
  Packet.Options[i] := 4; Inc(i);
  Move(OfferedIP, Packet.Options[i], 4); Inc(i, 4);

  // Server Identifier
  Packet.Options[i] := 54; Inc(i);
  Packet.Options[i] := 4; Inc(i);
  Move(ServerIP, Packet.Options[i], 4); Inc(i, 4);

  Packet.Options[i] := 255; // End
  Result := SizeOf(Packet);
end;

