const
  TSAD_array: array[0..3] of Byte = ($20, $24, $28, $2C);
  TSD_array: array[0..3] of Byte = ($10, $14, $18, $1C);

 type
  TRTL8139Receive=Procedure();
  TRTL8139Dev = record
    Active: Boolean;
    bar_type: Byte;
    io_base: Word;
    mem_base: LongWord;
    eeprom_exist: Integer;
    mac_addr: TMacAddress;
    rx_buffer: array[0..8192 + 16 + 1500 - 1] of Byte;
    tx_cur: Integer;
    irq_num: Byte;
    SendPacket :procedure (data:PByteArray; len:Integer);
  end;
  PRTL8139Dev = ^TRTL8139Dev;

  
var
  RTL8139Dev:TRTL8139Dev;
  current_packet_ptr: Integer = 0;


procedure ReadMacAddr;
var
  mac_part1: DWord;
  mac_part2: Word;
begin
  mac_part1 :=ReadPortD(RTL8139Dev.io_base + $00);
  mac_part2 := ReadPortW(RTL8139Dev.io_base + $04);
  RTL8139Dev.mac_addr[0] := mac_part1 and $FF;
  RTL8139Dev.mac_addr[1] := (mac_part1 shr 8) and $FF;
  RTL8139Dev.mac_addr[2] := (mac_part1 shr 16) and $FF;
  RTL8139Dev.mac_addr[3] := (mac_part1 shr 24) and $FF;
  RTL8139Dev.mac_addr[4] := mac_part2 and $FF;
  RTL8139Dev.mac_addr[5] := (mac_part2 shr 8) and $FF;
end;



procedure RTL8139ReceivePacket();
var
  RX_Buffer: PByte;
  packetstatus: Word;
  packetlength: Word;
  packet: array[0..MaxPacketSize-1] of Byte;
begin

  while((ReadPortB(RTL8139Dev.io_base + $37) and (1 shl 0)) = 0) do
  begin

  // RX buffer'daki mevcut konumu gösteren pointer'ý ayarla
   RX_Buffer :=@RTL8139Dev.rx_buffer[current_packet_ptr];

  // Paket durumu ve uzunluðunu oku
  packetStatus := PWord(RX_Buffer)^; // Ýlk 2 byte paket durumu
  Inc(RX_Buffer, 2);
  packetLength := PWord(RX_Buffer)^; // Sonraki 2 byte paket uzunluðu
  Inc(RX_Buffer, 2);


   // Paket boyutunu sýnýrlandýr
  if packetlength > MaxPacketSize then
    packetlength := MaxPacketSize;


  FillChar(packet,SizeOf(Packet),#0);
  // Paket verilerini `packet` dizisine kopyala
  Move(RX_Buffer^, packet[0], packetlength);

  ParsePacket(packet,packetlength-4);
 
 

// current_packet_ptr'ý güncelle
  current_packet_ptr := (current_packet_ptr + packetlength + 4 + 3) and (not 3); // $FFFF;
  if current_packet_ptr > 8192 then
    current_packet_ptr := current_packet_ptr - 8192;

  // RTL8139'un CAPR (Current Address of Packet Read) register'ýný güncelle
  WritePortW(RTL8139Dev.io_base + $38, current_packet_ptr - 16);

  WritePortW(RTL8139Dev.io_base + $3E, 1);
  ReadPortW(RTL8139Dev.io_base + $3E);

  end;
end;


procedure RTL8139SendPacket(data:PByteArray; len:Integer);
var
   transfer_data:array[0..MaxPacketSize-1] of byte;
   transfer_address: Dword;
begin
  if len< MaxPacketSize then
  begin
    FillChar(transfer_data,SizeOf(transfer_data),#0);
    Move(data[0], transfer_data[0], len);
    transfer_address := Dword(@transfer_data);

    WritePortD(RTL8139Dev.io_base + TSAD_array[RTL8139Dev.tx_cur], transfer_address);
    WritePortD(RTL8139Dev.io_base + TSD_array[RTL8139Dev.tx_cur],len);


    Inc(RTL8139Dev.tx_cur);
    if RTL8139Dev.tx_cur > 3 then
       RTL8139Dev.tx_cur := 0;
  end;
end;





procedure RTL8139Handler;
var
  Status: Word;
begin
  Status := ReadPortW(RTL8139Dev.io_base + $3E);
  WritePortW(RTL8139Dev.io_base + $3E, $05);
  // Paket gönderim durumunu kontrol et
  if (status and $04) <> 0 then
  begin
    //Paketmsg := 'Paket gönderildi';
  end;

  // Paket alým durumunu kontrol et
  if (status and $01) <> 0 then
  begin
   // Paketmsg := 'Paket alindi';
    if RTL8139Dev.Active then
       RTL8139ReceivePacket();
  end;
end;




function Rtl8139_Init():Boolean;
var
  Bus, Device, Func: Byte;
  VendorID, DeviceID: Word;
  ConfigData: DWord;
begin
  Result:=False;
  FillChar(RTL8139Dev, SizeOf(TRTL8139Dev), #0);
  for Bus := 0 to 255 do
  begin
    for Device := 0 to 31 do
    begin
      for Func := 0 to 7 do
      begin
        VendorID := GetPCIDeviceVendorID(Bus, Device, Func);

        if VendorID <> $FFFF then
        begin
          DeviceID := GetPCIDeviceID(Bus, Device, Func);

          if (VendorID = $10EC) and (DeviceID = $8139) then
          begin


            ConfigData := ReadPCIConfigDword(Bus, Device, Func, $10);
            RTL8139Dev.bar_type := ConfigData and $1;
            RTL8139Dev.io_base := Word(ConfigData and (not $01));

            ConfigData := ReadPCIConfigDword(Bus, Device, Func, $00);
            RTL8139Dev.mem_base := Integer(ConfigData and (not $03));

            RTL8139Dev.irq_num := ReadPCIConfigDword(Bus, Device, Func, $3C);
            RTL8139Dev.tx_cur := 0;


            ConfigData := ReadPCIConfigDword(Bus, Device, Func, $04);
            if (ConfigData and (1 shl 2)) = 0 then
            begin
              ConfigData := ConfigData or (1 shl 2);
              WritePCIConfigDword(Bus, Device, Func, $04, ConfigData);
            end;

            WritePortB(RTL8139Dev.io_base + $52, $0);
            WritePortB(RTL8139Dev.io_base + $37, $10);

            while (ReadPortB(RTL8139Dev.io_base + $37) and $10) <> 0 do
              ; // Do nothing here...



           

            FillChar(RTL8139Dev.rx_buffer, SizeOf(RTL8139Dev.rx_buffer), #0);
            WritePortD(RTL8139Dev.io_base + $30, DWord(@RTL8139Dev.rx_buffer));

            WritePortD(RTL8139Dev.io_base + $38, 0);
            WritePortD(RTL8139Dev.io_base + $3A, 0);

            WritePortW(RTL8139Dev.io_base + $3C, $0005); // TOK ve ROK bitlerini ayarla
            WritePortD(RTL8139Dev.io_base + $44, $F or (1 shl 7)); // WRAP bit
            WritePortB(RTL8139Dev.io_base + $37, $0C); // RE ve TE bitlerini ayarla

             RTL8139Dev.SendPacket:=@RTL8139SendPacket;

            RegisterISR(32 + RTL8139Dev.irq_num, @RTL8139Handler);
            ReadMacAddr;
            RTL8139Dev.Active:=True;
            Result:=True;
            Exit;
          end;
        end;
      end;
    end;
  end;
end;






