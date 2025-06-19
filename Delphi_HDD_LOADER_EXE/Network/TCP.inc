type
  TTCPExecute=Procedure(Msg:PChar)  of Object;

type
  PTCPClient=^TTCPClient;
  TTCPClient = Object
   public
    Socket:PSocket;
    SrcIP, DestIP: LongWord;
    SrcPort, DestPort: Word;
    SeqNum, AckNum: LongWord;
    Connected: Boolean;
    OnExecute:TTCPExecute;
    procedure Connect(ASrcIP, ADestIP: LongWord; ASrcPort, ADestPort: Word);
    procedure HandleTCPPacket(Const TCPHeader: TTCPHeader;Packet:array of Byte ;PacketLen:Integer);
    procedure SendLn(Data: PChar);
    procedure Disconnect();
    
  end;


  type
  PTCPServer=^TTCPServer;
  TTCPServer = object
    Socket:PSocket;
    Active: Boolean;
    ClientIP: LongWord;
    ClientPort: Word;
    ServerIP: LongWord;
    ServerPort: Word;
    OnExecute:TTCPExecute;
    procedure Connect(IPHeader:TIPHeader;TCPHeader: TTCPHeader);
    procedure HandleTCPPacket(Const TCPHeader: TTCPHeader;Packet:array of Byte ;PacketLen:Integer);
    procedure SendLn(Data:PByteArray;DataLen:Integer);
    procedure Disconnect(TCPHeader: TTCPHeader);
    procedure Start(Port:Word);
    procedure Stop();
  end;

  type
  PHTTPServer=^THTTPServer;
  THTTPServer = object
    Active: Boolean;
    ClientIP: LongWord;
    ClientPort: Word;
    ServerIP: LongWord;
    ServerPort: Word;
    SeqNum, AckNum: LongWord;
    Socket:PSocket;
    procedure Connect(IPHeader:TIPHeader;TCPHeader: TTCPHeader);
    procedure HandleTCPPacket(Const TCPHeader: TTCPHeader;Packet:array of Byte ;PacketLen:Integer);
    procedure Disconnect(TCPHeader: TTCPHeader);
    procedure SendLn(Data:PByteArray;DataLen:Integer);
    Procedure SendHTMLFile(FileName:PChar; const Args: array of PChar);
    Procedure SendFile(FileName:PChar);
    procedure Start(Port:Word);
    procedure Stop();
  end;

var
  // TCPClient1:TTCPClient;

   HTTPServer1: THTTPServer;
   HTTPServer2: THTTPServer;

procedure THTTPServer.Start(Port:Word);
begin
   Socket:=CreateSocket(0,Port,Connect,HandleTCPPacket,Disconnect);
   AddSocket(Socket);
   Active:=True;
end;

procedure THTTPServer.Stop();
begin
   DeleteSocket(Socket);
   Active:= False;
end;

procedure THTTPServer.Connect(IPHeader:TIPHeader;TCPHeader: TTCPHeader);
begin
  if Active then
   begin
    ClientIP := htonl(IPHeader.SrcIP);
    ClientPort := ntohs(TCPHeader.SrcPort);
    ServerIP := htonl(IPHeader.DestIP);
    ServerPort := ntohs(TCPHeader.DestPort);
    // SYN-ACK cevabý gönder

   SendTCPPacket(ServerIP, ClientIP, ServerPort, ClientPort,ntohl(TCPHeader.SeqNum) ,ntohl(TCPHeader.SeqNum) + 1, $12); // $12 = SYN + ACK
  end;
end;

procedure THTTPServer.SendLn(Data:PByteArray;DataLen:Integer);
begin
  if Active then
   SendTCPPacket(ServerIP, ClientIP, ServerPort, ClientPort,0,DataLen , $18, @Data[0],DataLen);  // $18 = PSH + ACK
end;


Procedure THTTPServer.SendHTMLFile(FileName:PChar; const Args: array of PChar);
var
  Response: array[0..1518] of Char;
  TotalLen:Integer;
  TotalSent, ChunkSize: Integer;
  Str:array[0..255] of AnsiChar;
  Files:TFile;
  WebBuffer:Array[0..1518] of byte;
  HTML:PChar;
  Len:Integer;
begin
     FillChar(Str, SizeOf(Str), #0);
     StrCat(Str,'Web/');
     StrCat(Str,FileName);
     HTML:='';

     OpenFile(Files,Str);
     Len:=Files.FileSize  ;//ReadFileBuffer(Str,WebBuffer);
     ReadFile(Files,@WebBuffer[0],SizeOf(WebBuffer));

     if Len<>0 then
     begin
       HTML := SimpleFormat(@WebBuffer, Args);

       FillChar(Response, SizeOf(Response), #0); // sýfýrla
       StrCat(Response, 'HTTP/1.1 200 OK'#13#10);
       StrCat(Response, 'Content-Type: ');
       StrCat(Response, GetContentTypeFromExtension(FileName));
       StrCat(Response, #13#10);
       StrCat(Response, 'Content-Length: ');
       StrCat(Response, (IntToStr(StrLen(HTML)))); // özel fonk. aþaðýda
       StrCat(Response, #13#10'Connection: close'#13#10#13#10);
       StrCat(Response,HTML);
       SendTCPPacket(ServerIP, ClientIP, ServerPort, ClientPort,SeqNum, AckNum,$18, @Response[0], StrLen(Response));
     end;

end;






Procedure THTTPServer.SendFile(FileName:PChar);
const
  MAX_CHUNK_SIZE = 1400; // MSS - TCP segment boyutu
var
  Response: array[0..1518] of Char;
  TotalLen:Integer;
  TotalSent, ChunkSize: Integer;
  Str:array[0..255] of AnsiChar;
  Files:TFile;
  WebBuffer:PByteArray;
  Len:Integer;
begin
     FillChar(Str, SizeOf(Str), #0);
     StrCat(Str,'Web/');
     StrCat(Str,FileName);
    if OpenFile(Files,Str)  then
    begin
     WebBuffer:=PByteArray(MemAlloc(Files.FileSize));
     Len:=ReadFile(Files,WebBuffer,Files.FileSize);

     
     FillChar(Response, SizeOf(Response), #0); // sýfýrla
     StrCat(Response, 'HTTP/1.1 200 OK'#13#10);
     StrCat(Response, 'Content-Type: ');
     StrCat(Response, GetContentTypeFromExtension(FileName));
     StrCat(Response, #13#10);
     StrCat(Response, 'Content-Length: ');
     StrCat(Response, (IntToStr(Files.FileSize))); // özel fonk. aþaðýda
     StrCat(Response, #13#10'Connection: close'#13#10#13#10);

     SendTCPPacket(ServerIP, ClientIP, ServerPort, ClientPort,SeqNum, AckNum,$18, @Response[0], StrLen(Response));
     Inc(SeqNum, StrLen(Response)); // seqNum artýr (header boyutu kadar)

     TotalSent := 0;
     while TotalSent < Files.FileSize do
     begin
         if (Files.FileSize - TotalSent) > MAX_CHUNK_SIZE then
             ChunkSize := MAX_CHUNK_SIZE
         else
             ChunkSize := Files.FileSize - TotalSent;

               SendTCPPacket(ServerIP, ClientIP, ServerPort, ClientPort,
                             SeqNum, AckNum,
                             $18, @WebBuffer[TotalSent], ChunkSize);

                Inc(SeqNum, ChunkSize);
                Inc(TotalSent, ChunkSize);
         end;

     FreeMem(WebBuffer,Files.FileSize);

     end
     else
     begin
           FillChar(Response, SizeOf(Response), #0);
           StrCat(Response, 'HTTP/1.1 404 Not Found'#13#10);
           StrCat(Response, 'Content-Type: text/plain'#13#10);
           StrCat(Response, 'Content-Length: ');
           StrCat(Response, '13'); // özel fonk. aþaðýda
           StrCat(Response, #13#10'Connection: close'#13#10#13#10);
           StrCat(Response, '404 Not Found');
           SendTCPPacket(ServerIP, ClientIP, ServerPort, ClientPort,SeqNum, AckNum,$18, @Response[0], StrLen(Response));

     end;
end;



procedure THTTPServer.HandleTCPPacket(Const TCPHeader: TTCPHeader;Packet:array of byte ;PacketLen:Integer);
var

  FileName:array[0..255] of AnsiChar;

  Str:array[0..255] of AnsiChar;

  Files:TFile;
  WebBuffer:PAnsiChar;

  Username, Password,Color: array[0..63] of AnsiChar;
  BodyData: array[0..255] of AnsiChar;
  str1:ShortString;
  str2:ShortString;
  p:pchar;

   User:array[0..11] of char;
   Userpassword:array[0..11] of char;



begin

  // PSH + ACK alýnýrsa veri var demektir
  if Active and (TCPHeader.Flags = $18) then
  begin
     SeqNum := ntohl(TCPHeader.AckNum);
     AckNum := ntohl(TCPHeader.SeqNum) + PacketLen;

     if (Packet[0]=Byte('G')) and (Packet[1]=byte('E')) and  (Packet[2]=byte('T')) then
     begin
         ParseHTTPRequest(Packet, FileName);
         login:=False;
         if (FileName[0] = #0) or (StrComp(FileName, 'logout') = 0) then
             SendHTMLFile('Login.htm',['DelphiOS'])
         else
         begin
           FillChar(Str, SizeOf(Str), #0);
           StrCat(Str,'Web/');
           StrCat(Str,FileName);
           SendFile(Str);
         end;

     end
     else
     if (Packet[0] = Byte('P')) and (Packet[1] = Byte('O')) and (Packet[2] = Byte('S')) and (Packet[3] = Byte('T')) then
     begin
        ParseHTTPPostRequest(Packet, FileName, BodyData);
        FindURLEncodedData(BodyData, 'username',UserName);
        FindURLEncodedData(BodyData, 'password',Password);

        FillChar(user, SizeOf(user), #0);
        FillChar(UserPassword, SizeOf(UserPassword), #0);

      //  ReadINIFile('Systems\Systems.ini','user',user);
      //  ReadINIFile('Systems\Systems.ini','password',UserPassword);
        
        if ((StrComp(UserName, 'ecoder') = 0) and (StrComp(Password,'1234') = 0)) or login then
        begin
            str1:= IntToString(GetTotalMemory);
            str2:= IntToString(TotalSize div 1024 div 1024);   //  
            IntToHex(10,4,p);
            SendHTMLFile('Index.htm',['Delphi OS','Ecoder','V0.3',@STR1,@STR2,p]);      //    
            login:=True;
        end
        else
        begin
           SendHTMLFile('Login.htm',['Invalid username or password']);
           login:=False;
        end;
     end;

   end;
end;


procedure THTTPServer.Disconnect(TCPHeader: TTCPHeader);
begin
 if Active then
    SendTCPPacket(ServerIP, ClientIP, ServerPort, ClientPort,ntohl(TCPHeader.AckNum), ntohl(TCPHeader.SeqNum)+1, $11); // $11 = FIN + ACK
 //
end;



procedure TTCPServer.Start(Port:Word);
begin
   Socket:=CreateSocket(0,Port,Connect,HandleTCPPacket,Disconnect);
   AddSocket(Socket);
   Active:=True;
end;

procedure TTCPServer.Stop();
begin
   DeleteSocket(Socket);
   Active:= False;
end;

procedure TTCPServer.Connect(IPHeader:TIPHeader;TCPHeader: TTCPHeader);
begin
   if Active then
   begin
    ClientIP := htonl(IPHeader.SrcIP);
    ClientPort := ntohs(TCPHeader.SrcPort);
    ServerIP := htonl(IPHeader.DestIP);
    ServerPort := ntohs(TCPHeader.DestPort);
    SendTCPPacket(ServerIP, ClientIP, ServerPort, ClientPort,ntohl(TCPHeader.SeqNum) ,ntohl(TCPHeader.SeqNum) + 1, $12); // $12 = SYN + ACK
   end;
end;

procedure TTCPServer.HandleTCPPacket(Const TCPHeader: TTCPHeader;Packet:array of Byte ;PacketLen:Integer);
begin
  if Active then
  begin
  // PSH + ACK alýnýrsa veri var demektir
  if (TCPHeader.Flags = $18) then
  begin
    if (PacketLen >= 2) and (Packet[PacketLen-2] = 13) and (Packet[PacketLen-1] = 10) then
      PacketLen := PacketLen - 4;
      Packet[PacketLen] := 0; // Null-terminator
      if Assigned(OnExecute) then
         OnExecute(PAnsiChar(@Packet));
  end;
 end;
 
end;

procedure TTCPServer.SendLn(Data:PByteArray;DataLen:Integer);
begin
  if Active then
   SendTCPPacket(ServerIP, ClientIP, ServerPort, ClientPort,0,DataLen , $18, @Data[0],DataLen);  // $18 = PSH + ACK
end;



procedure TTCPServer.Disconnect(TCPHeader: TTCPHeader);
begin
 if Active then
  SendTCPPacket(ServerIP, ClientIP, ServerPort, ClientPort,ntohl(TCPHeader.AckNum), ntohl(TCPHeader.SeqNum)+1, $11); // $11 = FIN + ACK
end;


procedure TTCPClient.Connect(ASrcIP, ADestIP: LongWord; ASrcPort, ADestPort: Word);
begin
 // if Connected then  Connected:=False;



  SrcIP :=ASrcIP;
  DestIP := ADestIP;
  SrcPort := ASrcPort;
  DestPort := ADestPort;
  SeqNum := 0; // rastgele bir baþlangýç
  AckNum := 0;
  Connected := False;

  Socket:=CreateSocket(ADestIP,ADestPort,nil,HandleTCPPacket,nil,True);
  AddSocket(Socket);

 SendTCPPacket(SrcIP, DestIP,SrcPort, DestPort, SeqNum,AckNum, $02); // $02 = SYN

 

end;


procedure TTCPClient.HandleTCPPacket(Const TCPHeader: TTCPHeader;Packet:array of Byte ;PacketLen:Integer);
begin

  if (TCPHeader.Flags = $10) then // ACK
  begin
     SeqNum := ntohl(TCPHeader.ackNum);
     ackNum := ntohl(TCPHeader.SeqNum);
  end
  else
  if (TCPHeader.Flags = $11) then // FIN + ACK
  begin
       SeqNum := ntohl(TCPHeader.ackNum);
       ackNum := ntohl(TCPHeader.SeqNum)+1;
       SendTCPPacket(SrcIP, DestIP,SrcPort, DestPort, SeqNum, ackNum, $10);
       Connected := False;
       DeleteSocket(Socket);
  end
  else
  if (TCPHeader.Flags = $12){ and (not Connected)} then // SYN + ACK
  begin
    ackNum := ntohl(TCPHeader.SeqNum)+1;
    Inc(SeqNum);
    Connected := True;
    SendTCPPacket(SrcIP, DestIP,SrcPort, DestPort, SeqNum, ackNum, $10); // $10 = ACK
    WriteLn('Connected');
    // ACK gönder
  end
  else
  if (TCPHeader.Flags = $18) {and Connected} then // PSH + ACK
  begin
     if (PacketLen >= 2) and (Packet[PacketLen-2] = 13) and (Packet[PacketLen-1] = 10) then
         PacketLen := PacketLen - 2;
         Packet[PacketLen] := 0; // Null-terminator
         if Assigned(OnExecute) then
            OnExecute(PAnsiChar(@Packet));
   end;
end;


procedure TTCPClient.SendLn(Data: PChar);
var
 Buffer:array[0..511] of AnsiChar;
begin
  if Connected then
  begin
    FillChar(Buffer,SizeOf(Buffer),#0);
    StrCat(Buffer,Data);
    StrCat(Buffer,#13#10);
    SendTCPPacket(SrcIP, DestIP,SrcPort, DestPort, SeqNum, ackNum, $18, @Buffer[0],13); // $18 = PSH + ACK
    Inc(SeqNum,13);
   end;
end;

procedure TTCPClient.Disconnect;
begin
  if Connected then
  begin
    SendTCPPacket(SrcIP, DestIP,SrcPort, DestPort, SeqNum, AckNum, $11); // FIN+ACK
  end;
end;








