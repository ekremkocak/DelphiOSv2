const
  ETH_HEADER_SIZE = SizeOf(TEthernetHeader);
  IP_HEADER_SIZE = SizeOf(TIPHeader);
  TCP_HEADER_SIZE = SizeOf(TTCPHeader);
  IP_HEADER_MIN_SIZE = 20;
  UDP_HEADER_SIZE = SizeOf(TUDPHeader);



procedure AddSocket(NewSocket: PSocket);
begin
  NewSocket^.Next := SocketList;
  SocketList := NewSocket;
end;


function FindSocket(Port: Word): PSocket;
var
  Current: PSocket;
begin
  Current := SocketList;
  while Current <> nil do
  begin
    if (Current^.Port = Port) then
    begin
      Result := Current;
      Exit;
    end;
    Current := Current^.Next;
  end;
  Result := nil;
end;


procedure DeleteSocket(Target: PSocket);
var
  Current, Prev: PSocket;
begin
  Current := SocketList;
  Prev := nil;

  while Current <> nil do
  begin
    if Current = Target then
    begin
      if Prev = nil then
        SocketList := Current^.Next // Ýlk eleman siliniyor
      else
        Prev^.Next := Current^.Next; // Ortadan/sondan siliniyor

       FreeMem(Current,SizeOf(TSocket));
      Exit;
    end;
    Prev := Current;
    Current := Current^.Next;
  end;
end;

function CountSockets: Integer;
var
  Current: PSocket;
begin
  Result := 0;
  Current := SocketList;
  while Current <> nil do
  begin
    Inc(Result);
    Current := Current^.Next;
  end;
end;



function CreateSocket(IP: LongWord; Port: Word;Connect:TConnect=Nil;HandleTCPPacket: THandleTCPPacket=Nil;Disconnect:TDisconnect=Nil;Client:Boolean=false): PSocket;
begin
  Result:=nil;
  Result := PSocket(MemAlloc(SizeOf(TSocket)));
  if Result<> nil then
  begin
  Result^.Next := nil;
  Result^.Client := Client;
  Result^.Active := False;
  Result^.IP := IP;
  Result^.Port := Port;
  Result^.HandleTCPPacket := HandleTCPPacket;
  Result^.Connect :=Connect;
  Result^.Disconnect := Disconnect;
  end;
end;



function htonl(hostlong: LongWord): LongWord;
begin
  Result := ((hostlong and $ff) shl 24) or
            ((hostlong and $ff00) shl 8) or
            ((hostlong and $ff0000) shr 8) or
            ((hostlong and $ff000000) shr 24);
end;

function ntohl(Value: LongWord): LongWord;
begin
  Result := ((Value and $FF000000) shr 24) or
            ((Value and $00FF0000) shr 8) or
            ((Value and $0000FF00) shl 8) or
            ((Value and $000000FF) shl 24);
end;



function htons(hostshort: Word): Word;
begin
  Result := ((hostshort and $FF) shl 8) or ((hostshort and $FF00) shr 8);
end;

function ntohs(netshort: Word): Word;
begin
  Result := htons(netshort);
end;


function IPPCharToLongWord(ip: pchar): LongWord;
var
  octets: array[0..3] of Byte;
  i, j, octetValue: Integer;
begin
  j := 0;
  for i := 0 to 3 do
  begin
    octetValue := 0;
    while (ip[j] <> #0) and (ip[j] <> '.') do
    begin
      octetValue := octetValue * 10 + (Ord(ip[j]) - Ord('0'));
      Inc(j);
    end;
    Inc(j); // '.' karakterini geç
    octets[i] := octetValue;
  end;

  // Oktetleri birleþtir
  Result := (octets[0] shl 24) or (octets[1] shl 16) or (octets[2] shl 8) or octets[3];
  // Sonuç að byte sýrasýna (network byte order) çevrilir
 // Result := htonl(Result);
end;

function PCharToPort(p: pchar): Word;
var
  num: Integer;
  i: Integer;
begin
  num := 0;
  i := 0;
  while p[i] <> #0 do
  begin
    num := num * 10 + (Ord(p[i]) - Ord('0'));
    Inc(i);
  end;
  Result := Word(num);
end;



procedure GetMacAddr(out SrcMacAddr: array of byte);
begin
 if RTL8139Dev.Active  then
    Move(RTL8139Dev.Mac_Addr[0], SrcMacAddr[0], 6);

 if NE2000Dev.Active then
    Move(NE2000Dev.Mac_addr[0], SrcMacAddr[0], 6);
end;


procedure  ParsePacket(Data:array of byte;Size:Integer);
var
  EthernetHeader: TEthernetHeader;
  ArpPacket: TArpPacket;
  TCPHeader: TTCPHeader;
  IPHeader: TIPHeader;

  ip_header_length: Byte;
  tcp_header_length: Byte;
  data_offset: Integer;
  data_length: Integer;
  i:integer;
  packet:array[0..MaxPacketSize-1] of byte;
  Current: PSocket;
begin

  Move(Data[0], EthernetHeader, ETH_HEADER_SIZE);

  if ntohs(EthernetHeader.EthType) = $0806 then // ARP paketi
  begin
      HandleArpPacket(EthernetHeader, Data, Size);
  end
  else
  if ntohs(EthernetHeader.EthType) = $0800 then // IP paketi
  begin
     Move(Data[ETH_HEADER_SIZE], IPHeader, IP_HEADER_SIZE);
     ip_header_length := (IPHeader.VerIHL and $0F) * 4; // IP ba l    uzunlu unu hesapla
     if IPHeader.Protocol = 6 then // TCP
     begin
        Move(Data[ETH_HEADER_SIZE + ip_header_length], TCPHeader, TCP_HEADER_SIZE);
        tcp_header_length := (Data[ETH_HEADER_SIZE + ip_header_length + 12] shr 4) * 4;

         Current := SocketList;
         while Current <> nil do
         begin
           if not Current^.Client  and (Current^.Port=ntohs(TCPHeader.DestPort)) then
           begin

           //-----------------------------------------------------------------
                 if (TCPHeader.Flags = $02)then
                 begin
                    Current^.Connect(IPHeader,TCPHeader);
                 end
                 else
                 if (TCPHeader.Flags = $11) then
                 begin
                   Current^.Disconnect(TCPHeader);
                 end
                 else
                 if (TCPHeader.Flags = $18) then
                 begin
                    data_offset := ETH_HEADER_SIZE + ip_header_length + tcp_header_length;
                    data_length := (Size) - data_offset;
                    FillChar(packet,SizeOf(packet),#0);
                    Move(data[data_offset], packet[0], data_length);
                    if data_length > 0 then
                       Current^.HandleTCPPacket(TCPHeader,packet,data_length); // PSH + ACK
                 end;
              //-------------------------------------------------------------
             end
             else
             begin
                data_offset := ETH_HEADER_SIZE + ip_header_length + tcp_header_length;
                data_length := (Size) - data_offset;
                FillChar(packet,SizeOf(Packet),#0);
                Move(Data[data_offset],Packet[0],data_length );

                if data_length>0 then
                   Current^.HandleTCPPacket(TCPHeader,Packet,data_length); // PSH + ACK
              end;
             Current := Current^.Next;
           end;
       end;

     end;
end;


procedure HandleArpPacket(EthernetHeader: TEthernetHeader; Packet: array of byte; Len: Integer);
const
  ARP_REQUEST = $0001;
  ARP_REPLY = $0002;
  HARDWARE_TYPE_ETHERNET = $0001;
  ETHERNET_TYPE_IP = $0800;
var
  ARPHeader: TArpPacket;
  ResponsePacket: array[0..MaxPacketSize - 1] of Byte;
  RequesterMAC: array[0..5] of Byte;
  RequesterIP: TIPAddress;
  MyIP: TIPAddress;
  MyMAC: array[0..5] of Byte;
begin
  if ntohs(EthernetHeader.EthType) <> $0806 then Exit;

  FillChar(ARPHeader, SizeOf(ARPHeader), #0);
  Move(Packet[ETH_HEADER_SIZE], ARPHeader, SizeOf(TArpPacket));

  // IP adresi kontrolü
  MyIP[0] := 10;
  MyIP[1] := 0;
  MyIP[2] := 2;
  MyIP[3] := 15;

  if (ntohs(ARPHeader.Opcode) = ARP_REQUEST) and CompareMem(@ARPHeader.DstIP, @MyIP, 4) then
  begin
    move(ARPHeader.SrcMAC, RequesterMAC, 6);
    move(ARPHeader.SrcIP, RequesterIP, 4);
    GetMacAddr(MyMAC);

    // ARP cevabýný oluþtur
    FillChar(ARPHeader, SizeOf(ARPHeader), 0);
    ARPHeader.hardwaretype := htons(HARDWARE_TYPE_ETHERNET);
    ARPHeader.ProtocolType := htons(ETHERNET_TYPE_IP);
    ARPHeader.HardwareSize := 6;
    ARPHeader.ProtocolSize := 4;
    ARPHeader.Opcode := htons(ARP_REPLY);

    move(MyMAC, ARPHeader.SrcMAC, 6);
    move(MyIP, ARPHeader.SrcIP, 4);
    move(RequesterMAC, ARPHeader.DstMAC, 6);
    move(RequesterIP, ARPHeader.DstIP, 4);

    // Ethernet baþlýðý
    move(MyMAC, EthernetHeader.SrcMac, 6);
    move(RequesterMAC, EthernetHeader.DstMac, 6);
    EthernetHeader.EthType := htons($0806);

    // Paketi hazýrla ve gönder
    Move(EthernetHeader, ResponsePacket[0], ETH_HEADER_SIZE);
    Move(ARPHeader, ResponsePacket[ETH_HEADER_SIZE], SizeOf(TArpPacket));



    if RTL8139Dev.Active and Assigned(RTL8139Dev.SendPacket)  then
       RTL8139Dev.SendPacket(@ResponsePacket[0], ETH_HEADER_SIZE + SizeOf(TArpPacket));

   if NE2000Dev.Active and Assigned(NE2000Dev.SendPacket) then
       NE2000Dev.SendPacket(@ResponsePacket[0], ETH_HEADER_SIZE + SizeOf(TArpPacket));


  end;
end;


function CalcChecksum(Data: PWord; Length: Integer): Word;
var
  Sum: LongWord;
begin
  Sum := 0;
  while Length > 1 do
  begin
    Sum := Sum + Data^;
    Inc(Data);
    Dec(Length, 2);
  end;

  if Length = 1 then
    Sum := Sum + PByte(Data)^;

  Sum := (Sum shr 16) + (Sum and $FFFF);
  Sum := Sum + (Sum shr 16);

  Result := not Word(Sum);
end;





procedure SendIPPacket(srcIP, destIP: LongWord; data: array of Byte; size: Integer);
var
  ethHeader: TEthernetHeader;
  ipHeader: TIPHeader;
  packet: array[0..MaxPacketSize - 1] of Byte;
  dataSize, packetSize: Integer;
begin


  dataSize := size;
  packetSize := ETH_HEADER_SIZE + IP_HEADER_SIZE + dataSize;

  // Sabit hedef MAC adresi (örneðin, broadcast MAC)
  ethHeader.DstMAC[0] := $14;
  ethHeader.DstMAC[1] := $D4;
  ethHeader.DstMAC[2] := $24;
  ethHeader.DstMAC[3] := $CC;
  ethHeader.DstMAC[4] := $1C;
  ethHeader.DstMAC[5] := $01;


  // Kaynak MAC adresi (örneðin, belirli bir MAC)
 GetMacAddr(ethHeader.SrcMAC);

  ethHeader.EthType := htons($0800); // IPv4

  // IP baþlýðýný oluþtur
  FillChar(ipHeader, IP_HEADER_SIZE, #0);
  ipHeader.VerIHL := $45;
  ipHeader.TTL := 64;
  ipHeader.Protocol := 6; // TCP
  ipHeader.SrcIP := srcIP;
  ipHeader.DestIP := destIP;
  ipHeader.TotalLength := htons(IP_HEADER_SIZE + dataSize);
  ipHeader.HeaderChecksum := CalcChecksum(@ipHeader, IP_HEADER_SIZE);

  // Paket oluþtur
  FillChar(packet, packetSize, #0);
  Move(ethHeader, packet[0], ETH_HEADER_SIZE);
  Move(ipHeader, packet[ETH_HEADER_SIZE], IP_HEADER_SIZE);
  Move(data[0], packet[ETH_HEADER_SIZE + IP_HEADER_SIZE], dataSize);

  if RTL8139Dev.Active and Assigned(RTL8139Dev.SendPacket)  then
     RTL8139Dev.SendPacket(@Packet[0], packetSize);

 if NE2000Dev.Active and Assigned(NE2000Dev.SendPacket) then
    NE2000Dev.SendPacket(@Packet[0], packetSize);

end;


function UDPChecksum(SourceIP, DestIP: LongWord; UDPHeader: TUDPHeader; UDPData: PByte; DataLen: Integer): Word;
var
  PseudoHeader: array[0..11] of Byte;
  ChecksumBuffer: array[0..MaxPacketSize - 1] of Byte;
  Index, PseudoHeaderSize, UDPHeaderSize: Integer;
begin
  FillChar(PseudoHeader, 11, #0);

  PLongWord(@PseudoHeader[0])^ := SourceIP;
  PLongWord(@PseudoHeader[4])^ := DestIP;
  PseudoHeader[8] := 0;
  PseudoHeader[9] := 17; // Protocol (17 for UDP)
  PWord(@PseudoHeader[10])^ := htons(SizeOf(TUDPHeader) + DataLen);

  PseudoHeaderSize := SizeOf(PseudoHeader);
  UDPHeaderSize := SizeOf(TUDPHeader);

  Index := 0;
  Move(PseudoHeader, ChecksumBuffer[Index], PseudoHeaderSize);
  Inc(Index, PseudoHeaderSize);

  Move(UDPHeader, ChecksumBuffer[Index], UDPHeaderSize);
  Inc(Index, UDPHeaderSize);

  Move(UDPData^, ChecksumBuffer[Index], DataLen);
  Inc(Index, DataLen);

  Result := CalcChecksum(PWord(@ChecksumBuffer[0]), Index);
end;




// Function to calculate the IP checksum
function CalculateIPChecksum(Buffer: array of byte; Length: Integer): Word;
var
  Sum: LongWord;
  i: Integer;
begin
  Sum := 0;
  i := 0;
  while Length > 1 do
  begin
    Sum := Sum + Word(Buffer[ i]);
    Inc(i, 2);
    Dec(Length, 2);
  end;

  if Length > 0 then
    Sum := Sum + Buffer[i];

  Sum := (Sum shr 16) + (Sum and $FFFF);
  Sum := Sum + (Sum shr 16);
  Result := not Word(Sum);
end;






procedure SendUDPPacket(srcIP, destIP: LongWord; srcPort, destPort: Word; data: array of Byte; size: Integer);
var
  udpHeader: TUDPHeader;
  ipHeader: TIPHeader;
  ethHeader: TEthernetHeader;
  packet: array[0..MaxPacketSize - 1] of Byte;
  dataSize, packetSize: Integer;
begin



  dataSize := Size;
  packetSize := ETH_HEADER_SIZE + IP_HEADER_SIZE + UDP_HEADER_SIZE + dataSize;

  // Ethernet header'ý doldur
  ethHeader.DstMAC[0] := $FF;
  ethHeader.DstMAC[1] := $FF;
  ethHeader.DstMAC[2] := $FF;
  ethHeader.DstMAC[3] := $FF;
  ethHeader.DstMAC[4] := $FF;
  ethHeader.DstMAC[5] := $FF;


  GetMacAddr(ethHeader.SrcMAC);

  ethHeader.EthType := htons($0800); // IPv4

  // IP header'ý doldur
  FillChar(ipHeader, IP_HEADER_SIZE, #0);
  ipHeader.VerIHL := $45;
  ipHeader.TTL := 64;
  ipHeader.Protocol := 17; // UDP
  ipHeader.SrcIP := htonl(srcIP);
  ipHeader.DestIP := htonl(destIP);
  ipHeader.TotalLength := htons(IP_HEADER_SIZE + UDP_HEADER_SIZE + dataSize);
  ipHeader.HeaderChecksum := CalcChecksum(@ipHeader, IP_HEADER_SIZE);

  // UDP header'ý doldur
  FillChar(udpHeader, UDP_HEADER_SIZE, #0);
  udpHeader.SrcPort := htons(srcPort);
  udpHeader.DestPort := htons(destPort);
  udpHeader.Length := htons(UDP_HEADER_SIZE + dataSize);
  udpHeader.Checksum := 0; // Checksum sonradan hesaplanacak
  UDPHeader.Checksum := UDPChecksum(IPHeader.SrcIP, IPHeader.DestIP, UDPHeader, @Data,size);


  // Paket oluþtur
  FillChar(packet, packetSize, #0);
  Move(ethHeader, packet[0], ETH_HEADER_SIZE);
  Move(ipHeader, packet[ETH_HEADER_SIZE], IP_HEADER_SIZE);
  Move(udpHeader, packet[ETH_HEADER_SIZE + IP_HEADER_SIZE], UDP_HEADER_SIZE);
  Move(data[0], packet[ETH_HEADER_SIZE + IP_HEADER_SIZE + UDP_HEADER_SIZE], dataSize);


   if RTL8139Dev.Active and Assigned(RTL8139Dev.SendPacket)  then
     RTL8139Dev.SendPacket(@Packet[0], packetSize);

 if NE2000Dev.Active and Assigned(NE2000Dev.SendPacket) then
    NE2000Dev.SendPacket(@Packet[0], packetSize);

end;



function TCPChecksum(SourceIP, DestIP: LongWord; TCPHeader: TTCPHeader; TCPData: PByte; DataLen: Integer): Word;
var
  PseudoHeader: array[0..11] of Byte;
  ChecksumBuffer: array[0..MaxPacketSize - 1] of Byte;
  Index, PseudoHeaderSize, TCPHeaderSize: Integer;
begin
  FillChar(PseudoHeader, SizeOf(PseudoHeader), #0);

  PLongWord(@PseudoHeader[0])^ := SourceIP;
  PLongWord(@PseudoHeader[4])^ := DestIP;
  PseudoHeader[8] := 0;
  PseudoHeader[9] := 6; // Protocol (6 for TCP)
  PWord(@PseudoHeader[10])^ := htons(TCP_HEADER_SIZE + DataLen);

  PseudoHeaderSize := SizeOf(PseudoHeader);
  TCPHeaderSize := TCP_HEADER_SIZE;

  Index := 0;
  Move(PseudoHeader, ChecksumBuffer[Index], PseudoHeaderSize);
  Inc(Index, PseudoHeaderSize);

  Move(TCPHeader, ChecksumBuffer[Index], TCPHeaderSize);
  Inc(Index, TCPHeaderSize);

  Move(TCPData^, ChecksumBuffer[Index], DataLen);
  Inc(Index, DataLen);

  Result := CalcChecksum(PWord(@ChecksumBuffer[0]), Index);
end;


procedure SendTCPPacket(srcIP, destIP: LongWord; srcPort, destPort: Word; seqNum, ackNum: LongWord; flags: Byte; data:PByteArray=nil;DataLen:Integer=0);Overload;
var
  ethHeader: TEthernetHeader;
  ipHeader: TIPHeader;
  tcpHeader: TTCPHeader;
  tcpPacket: array[0..MaxPacketSize - 1] of Byte;
  packetSize: Integer;
begin

  packetSize := ETH_HEADER_SIZE + IP_HEADER_SIZE + TCP_HEADER_SIZE + dataLen;



  // Ethernet baþlýðýný oluþtur
  FillChar(ethHeader, ETH_HEADER_SIZE, #0);
  ethHeader.DstMAC[0] := $FF; // Broadcast MAC adresi
  ethHeader.DstMAC[1] := $FF;
  ethHeader.DstMAC[2] := $FF;
  ethHeader.DstMAC[3] := $FF;
  ethHeader.DstMAC[4] := $FF;
  ethHeader.DstMAC[5] := $FF;
 // Move(NE2000Dev.Hardaddress, ethHeader.SrcMAC, SizeOf(ethHeader.SrcMAC));

  GetMacAddr(ethHeader.SrcMAC);
  ethHeader.EthType := htons($0800); // IPv4

  // IP baþlýðýný oluþtur
  FillChar(ipHeader, IP_HEADER_SIZE, #0);
  ipHeader.VerIHL := $45;
  ipHeader.TTL := 64;
  ipHeader.Protocol := 6; // TCP
  ipHeader.SrcIP :=  htonl(srcIP);
  ipHeader.DestIP :=  htonl(destIP);
  ipHeader.TotalLength := htons(IP_HEADER_SIZE + TCP_HEADER_SIZE + dataLen);
  ipHeader.HeaderChecksum := 0; // Checksum baþta sýfýrlanmalý
  ipHeader.HeaderChecksum := CalcChecksum(@ipHeader, IP_HEADER_SIZE);

  // TCP baþlýðýný oluþtur
  FillChar(tcpHeader, TCP_HEADER_SIZE, #0);
  tcpHeader.SrcPort := htons(srcPort);
  tcpHeader.DestPort := htons(destPort);
  tcpHeader.SeqNum := htonl(seqNum);
  tcpHeader.AckNum := htonl(ackNum);
  tcpHeader.DataOffset := (TCP_HEADER_SIZE div 4) shl 4;
  tcpHeader.Flags := flags;
  tcpHeader.Window := htons(8192);
  tcpHeader.Checksum := 0; // Checksum baþta sýfýrlanmalý

  // Checksum'u hesapla ve ata (TCP pseudo-header ve veri ile birlikte)
  tcpHeader.Checksum := TCPChecksum(ipHeader.SrcIP, ipHeader.DestIP, tcpHeader, @data[0], dataLen);

  // TCP veri paketini oluþtur
  FillChar(tcpPacket, packetSize, #0);
  Move(ethHeader, tcpPacket[0], ETH_HEADER_SIZE);
  Move(ipHeader, tcpPacket[ETH_HEADER_SIZE], IP_HEADER_SIZE);
  Move(tcpHeader, tcpPacket[ETH_HEADER_SIZE + IP_HEADER_SIZE], TCP_HEADER_SIZE);

  if dataLen > 0 then
    Move(data[0], tcpPacket[ETH_HEADER_SIZE + IP_HEADER_SIZE + TCP_HEADER_SIZE], dataLen);



  // Paket gönder

  if RTL8139Dev.Active and Assigned(RTL8139Dev.SendPacket)  then
     RTL8139Dev.SendPacket(@tcpPacket[0], packetSize);

 if NE2000Dev.Active and Assigned(NE2000Dev.SendPacket) then
    NE2000Dev.SendPacket(@tcpPacket[0], packetSize);
end;

{

procedure SendDHCPDiscover;
var
  DHCP: TDHCPPacket;
  Packet: array[0..547] of Byte absolute DHCP; // DHCP header + options
  i: Integer;
begin
  FillChar(DHCP, SizeOf(DHCP), #0);

  // DHCP temel alanlarý
  DHCP.Op := 1;           // BOOTREQUEST
  DHCP.HType := 1;        // Ethernet
  DHCP.HLen := 6;
  DHCP.XID := $12345678;  // Transaction ID
  DHCP.Flags := htons($8000);    // Broadcast flag
  Move(RTL8139Dev.mac_addr[0], DHCP.CHAddr[0], 6);
  DHCP.MagicCookie := $63825363;

  // Options baþlangýcý
  i := 0;

  // DHCP Message Type: DHCPDISCOVER
  DHCP.Options[i] := $35; inc(i); // Option 53
  DHCP.Options[i] := 1;   inc(i); // Length
  DHCP.Options[i] := 1;   inc(i); // DHCPDISCOVER

  // Client Identifier (Option 61)
  DHCP.Options[i] := $3D; inc(i); // Option 61
  DHCP.Options[i] := 7;   inc(i); // Length
  DHCP.Options[i] := 1;   inc(i); // Hardware type: Ethernet
  Move(RTL8139Dev.mac_addr[0], DHCP.Options[i], 6); inc(i, 6);

  // Parameter Request List (Option 55)
  DHCP.Options[i] := $37; inc(i); // Option 55
  DHCP.Options[i] := 3;   inc(i); // Length = 3
  DHCP.Options[i] := 1;           // Subnet Mask
  DHCP.Options[i + 1] := 3;       // Router
  DHCP.Options[i + 2] := 6;       // DNS
  inc(i, 3);

  // End Option
  DHCP.Options[i] := $FF;

  // UDP paket olarak gönder
  SendUDPPacket(
    0,                // srcIP = 0.0.0.0
    $FFFFFFFF,        // destIP = 255.255.255.255
    68,               // srcPort = 68 (DHCP client)
    67,               // destPort = 67 (DHCP server)
    Packet, SizeOf(DHCP)
  );
end;

 }




