
const
  MsgDlgBtnCaptions: array[TMsgDlgBtn] of PChar = (
    'Yes', 'No', 'Cancel', 'OK'
  );

  
type
   TDesktopForm=Object
   private
       Form1:PForm;
       procedure Paint(Sender:PObject; X, Y: Integer);
   public
      procedure MsgDlgCallBack(Sender:PObject;Msg:PChar;Button: TMsgDlgBtn);
      Procedure Init();

   end;


type
  TTestForm = object
   Private
      Form1:PForm;
      MainMenu1:PMainMenu;
      PopupMenu1:PPopupMenu;

      Edit1:PEdit;
      ValEdit1:PValEdit;
      Memo1:PMemo;
      ListBox1:PListBox;
      Label1:PLabel;
     // Terminal1:PTerminal;
      ProgressBar1:PProgressBar;
      ProgressBar2:PProgressBar;
      ScrollBar1:PScrollBar;
      ScrollBar2:PScrollBar;

      procedure Paint(Sender:PObject; X, Y: Integer);
      procedure MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure MouseMove(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure MouseUp(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure ScrollBarScroll(Sender:PObject;var ScrollPos: Integer);
      Procedure MainMenuEnter(Sender: PObject; Item:PChar);
      Procedure ListBoxEnter(Sender: PObject; Item:PChar);
   public
      Procedure Init();
   end;

type
  TDirForm = object
   Private
      Form1:PForm;
      MainMenu1:PMainMenu;

      BtnNext:PButton;
      BtnPrevious:PButton;
      Files:PFile;

      PictureFile:PAnsiChar;
      Path: array[0..128] of Char;
      Procedure MainMenuEnter(Sender: PObject; Item:PChar);
      procedure BtnNextMouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure BtnPreviousMouseDown(Sender:PObject;X, Y: Integer; IsActive: Boolean);
      procedure Paint(Sender:PObject; X, Y: Integer);
      procedure MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure MouseMove(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure MouseUp(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure MsgDlgCallBack(Sender:PObject;Msg:PChar;Button: TMsgDlgBtn);
   public
      Procedure Init();
   end;

   type
  THomeForm = object
   Private
      Form1:PForm;

      BtnNext:PButton;
      BtnPrevious:PButton;
      Files:PFile;
      PictureFile:PAnsiChar;
      Path: array[0..128] of Char;

      procedure BtnNextMouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure BtnPreviousMouseDown(Sender:PObject;X, Y: Integer; IsActive: Boolean);
      procedure Paint(Sender:PObject; X, Y: Integer);
      procedure MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure MouseMove(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure MouseUp(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure SetPath(FileName:PChar);
   public
      Procedure Init();
   end;



  TSettings = object
   Private
      Form1:PForm;
      EdtUser:PEdit;
      EdtPassword:PEdit;
      CheckBox1:PCheckBox;
      CheckBox2:PCheckBox;
      ComboBox1:PComboBox;
      SentBtn:PButton;
      SentBtn1:PButton;
      procedure Paint(Sender:PObject; X, Y: Integer);
      procedure SentBtnMouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure SentBtn1MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure MouseMove(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure MouseUp(Sender:PObject; X, Y: Integer; IsActive: Boolean);
   public
      Procedure Init();
  end;


  type
  TTCPClinetForm = object
   Private
      Form1:PForm;

      EdtIp:PEdit;
      EdtPort:PValEdit;
      MessageText:PEdit;
      BtnConnect:PButton;
      BtnSent:PButton;
      BtnDisConnect:PButton;
      TCPClient1:TTCPClient;

      procedure Paint(Sender:PObject; X, Y: Integer);
      procedure BtnConnectMouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure BtnSentMouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure BtnDisConnectMouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure MouseMove(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure MouseUp(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure TCPClientExecute(Msg:PChar);
   public
      Procedure Init();
   end;


  type
  TTCPServerForm = object
   Private
      Form1:PForm;

      EdtIp:PEdit;
      EdtPort:PValEdit;
      MessageText:PEdit;
      BtnConnect:PButton;
      BtnSent:PButton;
      BtnDisConnect:PButton;
      TCPServer1:TTCPServer;

      procedure Paint(Sender:PObject; X, Y: Integer);
      procedure BtnConnectMouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure BtnSentMouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure BtnDisConnectMouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure MouseMove(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure MouseUp(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure TCPServerExecute(Msg:PChar);
   public
      Procedure Init();
   end;

   type
  TNetWorkForm = object
   Private
      Form1:PForm;

      ListBox1:PListBox;
      BtnConnect1:PButton;
      BtnDisConnect1:PButton;

      Label1:PLabel;
      Label2:PLabel;

      DeviceID:Integer;

      procedure Paint(Sender:PObject; X, Y: Integer);
      procedure BtnConnect1MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure ListBox1ListBoxEnter(Sender: PObject; Item:PChar);

      procedure BtnDisConnect1MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure MouseMove(Sender:PObject; X, Y: Integer; IsActive: Boolean);
      procedure MouseUp(Sender:PObject; X, Y: Integer; IsActive: Boolean);

   public
      Procedure Init();
   end;





   type
  TSavedState = record
    EAX, EBX, ECX, EDX, ESI, EDI, ESP, EBP, EIP: Integer;
    DS, ES, FS, GS, SS: Word;
  end;


  

var
   DirForm1:TDirForm;
   HomeForm1:THomeForm;
   AppForm1:THomeForm;
   PictureForm1:THomeForm;
   TestForm1:TTestForm;
   Settings1:TSettings;
   TCPClinetForm1:TTCPClinetForm;
   TCPServerForm1:TTCPServerForm;
   TNetWorkForm1:TNetWorkForm;


   DesktopForm:TDesktopForm;


  KernelState: TSavedState;





//TDesktopForm

procedure TDesktopForm.MsgDlgCallBack(Sender:PObject;Msg:PChar;Button: TMsgDlgBtn);
begin
  if Button= mbYes then WritePortW($604, $2000);  //  ESC QEMU CLOSE
end;

procedure TDesktopForm.Paint(Sender:PObject; X, Y: Integer);
begin

end;Procedure TDesktopForm.Init();
begin
  Form1:=nil;
  if Form1=nil then
  begin
    Form1:=AddForm('Http Server',400,300,clBtnFace,[fbClose]);     //

    Form1.OnPaint:=Paint;

  end;
end;




//SHOWMESSAGE

procedure TMessages.Paint(Sender:PObject; X, Y: Integer);
var
  MsgX, MsgY:Integer;
  MsgWidth: Integer;
begin
   MsgWidth := StrLen(Msg) * 8;
   MsgX := (Form1.Width - MsgWidth) div 2;
   MsgY := 60;
   WriteStr(X+MsgX, Y+MsgY, Msg, clBlack,1);
end;



procedure TMessages.BtnClick(Sender: PObject; X, Y: Integer; IsActive: Boolean);
begin
 if IsActive then
 begin
   if Assigned(CallBack) then CallBack(@Self,@Edit1.Text[1],TMsgDlgBtn(Sender^.Tag));
   Form1^.Close(Form1);
 end;
end;

procedure TMessages.ShowMessage(AMsg: PChar; DlgType: TMsgDlgType=mtInformation; Buttons: TMsgDlgBtns=[mbCancel]);
var
  BtnW, BtnH, BtnY, BtnStartX, i, Count, Spacing: Integer;
  TitleStr: PChar;
  TitleColor: LongWord;
  BtnKind :TMsgDlgBtn;
  Btn:PButton;
begin
  BtnW := 80;
  BtnH := 30;
  Form1:=nil;
  if Form1=nil then
  begin
    Form1:=AddForm('',400,200,clBtnFace,[fbClose],bsDialog);
    Form1^.Left :=(SCREEN_WIDTH div 2)- (Form1^.Width div 2);
    Form1^.Top := (SCREEN_HEIGHT div 2)- (Form1^.Height div 2);
    Form1^.OnPaint:=Paint;
    Form1^.Modal:=True;
    CallBack:=Nil;
    Msg:=AMsg;
    Count := 0;
    for i := 0 to 3 do
      if TMsgDlgBtn(i) in Buttons then Inc(Count);


    BtnY := Form1.Height - BtnH - 30;
    Spacing := 20;
    BtnStartX := (Form1.Width - (Count * BtnW + (Count - 1) * Spacing)) div 2;
    i := 0;

    for BtnKind := Low(TMsgDlgBtn) to High(TMsgDlgBtn) do
    begin
      if BtnKind in Buttons then
      begin
        Btn := AddButton(Form1, MsgDlgBtnCaptions[BtnKind], BtnStartX + i * (BtnW + Spacing), BtnY, BtnW, BtnH, clSilver);
        Btn^.tag:=i;
        Btn^.OnMouseDown :=BtnClick;
       Inc(i);
      end;
    end;

   case DlgType of
    mtInformation:
      begin
        Form1.Caption := 'Information';
        Form1.HeaderColor:= clBlue;
      end;
    mtConfirmation:
      begin
        Form1.Caption  := 'Confirmation';
        Form1.HeaderColor := clGreen;
      end;
    mtWarning:
      begin
        Form1.Caption  := 'Warning';
        Form1.HeaderColor := clYellow;
      end;
    mtError:
      begin
        Form1.Caption  := 'Error';
        Form1.HeaderColor := clRed;
      end;
  end;

  Form1.Visible:=True;
  ActiveForm:=Form1;
  end;
end;



procedure TMessages.InputBox(ACallBack:TMsgDlgCallBack;AMsg: PChar; DlgType: TMsgDlgType; Buttons: TMsgDlgBtns);
var
  BtnW, BtnH, BtnY, BtnStartX, i, Count, Spacing: Integer;
  TitleStr: PChar;
  TitleColor: LongWord;
  BtnKind :TMsgDlgBtn;
  Btn:PButton;
begin
  BtnW := 80;
  BtnH := 30;
  Form1:=nil;
  if Form1=nil then
  begin
    Form1:=AddForm('',300,200,clBtnFace,[fbClose],bsDialog);
    Form1^.Left :=(SCREEN_WIDTH div 2)- (Form1^.Width div 2);
    Form1^.Top := (SCREEN_HEIGHT div 2)- (Form1^.Height div 2);
    Form1^.OnPaint:=Paint;
    Form1^.Modal:=True;
    CallBack:=ACallBack;
    Msg:=AMsg;
    Count := 0;
    for i := 0 to 3 do
      if TMsgDlgBtn(i) in Buttons then Inc(Count);


    BtnY := Form1.Height - BtnH - 30;
    Spacing := 20;
    BtnStartX := (Form1.Width - (Count * BtnW + (Count - 1) * Spacing)) div 2;
    i := 0;

    Edit1:=AddEdit(Form1,'Edit1',(300-200)div 2,80, 200,30,clRed);

    for BtnKind := Low(TMsgDlgBtn) to High(TMsgDlgBtn) do
    begin
      if BtnKind in Buttons then
      begin
        Btn := AddButton(Form1, MsgDlgBtnCaptions[BtnKind], BtnStartX + i * (BtnW + Spacing), BtnY, BtnW, BtnH, clSilver);
        Btn^.tag:=i;
        Btn^.OnMouseDown :=BtnClick;
       Inc(i);
      end;
    end;

   case DlgType of
    mtInformation:
      begin
        Form1.Caption := 'Information';
        Form1.HeaderColor:= clBlue;
      end;
    mtConfirmation:
      begin
        Form1.Caption  := 'Confirmation';
        Form1.HeaderColor := clGreen;
      end;
    mtWarning:
      begin
        Form1.Caption  := 'Warning';
        Form1.HeaderColor := clYellow;
      end;
    mtError:
      begin
        Form1.Caption  := 'Error';
        Form1.HeaderColor := clRed;
      end;
  end;

  Form1.Visible:=True;
  ActiveForm:=Form1;
  end;
end;



procedure TMessages.ShowMessageDlg(ACallBack:TMsgDlgCallBack;AMsg: PChar; DlgType: TMsgDlgType; Buttons: TMsgDlgBtns);
var
  BtnW, BtnH, BtnY, BtnStartX, i, Count, Spacing: Integer;
  TitleStr: PChar;
  TitleColor: LongWord;
  BtnKind :TMsgDlgBtn;
  Btn:PButton;
begin
  BtnW := 80;
  BtnH := 30;
  Form1:=nil;
  if Form1=nil then
  begin
    Form1:=AddForm('',400,200,clBtnFace,[fbClose],bsDialog);
    Form1^.Left :=(SCREEN_WIDTH div 2)- (Form1^.Width div 2);
    Form1^.Top := (SCREEN_HEIGHT div 2)- (Form1^.Height div 2);
    Form1^.OnPaint:=Paint;
    Form1^.Modal:=True;
    CallBack:=ACallBack;
    Msg:=AMsg;
    Count := 0;
    for i := 0 to 3 do
      if TMsgDlgBtn(i) in Buttons then Inc(Count);


    BtnY := Form1.Height - BtnH - 30;
    Spacing := 20;
    BtnStartX := (Form1.Width - (Count * BtnW + (Count - 1) * Spacing)) div 2;
    i := 0;

    for BtnKind := Low(TMsgDlgBtn) to High(TMsgDlgBtn) do
    begin
      if BtnKind in Buttons then
      begin
        Btn := AddButton(Form1, MsgDlgBtnCaptions[BtnKind], BtnStartX + i * (BtnW + Spacing), BtnY, BtnW, BtnH, clSilver);
        Btn^.tag:=i;
        Btn^.OnMouseDown :=BtnClick;
       Inc(i);
      end;
    end;

   case DlgType of
    mtInformation:
      begin
        Form1.Caption := 'Information';
        Form1.HeaderColor:= clBlue;
      end;
    mtConfirmation:
      begin
        Form1.Caption  := 'Confirmation';
        Form1.HeaderColor := clGreen;
      end;
    mtWarning:
      begin
        Form1.Caption  := 'Warning';
        Form1.HeaderColor := clYellow;
      end;
    mtError:
      begin
        Form1.Caption  := 'Error';
        Form1.HeaderColor := clRed;
      end;
  end;

  Form1.Visible:=True;
  ActiveForm:=Form1;
  end;
end;


// DIRFORM-------------------------------------------------------------------------



procedure TDirForm.BtnNextMouseDown(Sender:PObject;X, Y: Integer; IsActive: Boolean);
begin
  if  Files^.Next<>nil then
  begin
    Files:= Files^.Next;
  end;
end;

procedure TDirForm.BtnPreviousMouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin
  if  Files^.Parent<>nil then
  begin
    RemoveLastFolder(Path);
    Files:= Files^.Parent;
  end
  else
  begin
    Files:= nil;
  end;
end;

procedure TDirForm.Paint(Sender:PObject; X, Y: Integer);
var
  Pos,BarWidth:LongWord;
begin
 inherited;


 if Files=nil then    //
 begin

  DrawRect(Sender^.Left+10-2,Sender^.Top+100-2,300+4,80+4,clDkGray);
  DrawTransparentRect(Sender^.Left+10,Sender^.Top+100,300,80,clBtnFace,255);

  DrawRect(Sender^.Left+75-1,Sender^.Top+120-1,230+2,30+2,clBlack);
  DrawRect(Sender^.Left+75,Sender^.Top+120,230,30,clBtnFace);

  Pos := ((UsedSize * 100) div TotalSize);
  BarWidth := (Pos * 230) div 100;
  DrawRect(Sender^.Left+75,Sender^.Top+120,BarWidth,30,clNavy);


  DrawIcon(Sender^.Left+15,Sender^.Top+110,PByteArray(FindFileAddr(RootFile,'Save.bmp')));

  WriteInt(Sender^.Left+15+60,Sender^.Top+160,FreeSize div 1024 div 1024,clBlack);
  WriteStr(Sender^.Left+15+80,Sender^.Top+160,'MB Bos',clBlack);

  WriteInt(Sender^.Left+15+160,Sender^.Top+160,TotalSize div 1024 div 1024,clBlack);
  WriteStr(Sender^.Left+15+180,Sender^.Top+160,'MB Toplam',clBlack);

  WriteStr(Sender^.Left+15+60,Sender^.Top+105,'C:\',clBlack);
 end
 else
 begin

    if Position(UpCase('.bmp'),UpCase(PChar(@Files^.Name)))<> 0 then
       DrawBitmap(Sender,X,Y,Files,PictureFile)
    else
     if (Position(UpCase('.txt'),UpCase(PChar(@Files^.Name)))<> 0) or (Position(UpCase('.ini'),UpCase(PChar(@Files^.Name)))<> 0) then
       DrawText(Sender,X+5,Y+60,Files,PictureFile)
    else
    if Position(UpCase('.htm'),UpCase(PChar(@Files^.Name)))<> 0 then
       DrawText(Sender,X+5,Y+60,Files,PictureFile)
    else
    if Position(UpCase('.asm'),UpCase(PChar(@Files^.Name)))<> 0 then
       DrawText(Sender,X+5,Y+60,Files,PictureFile)
     else
      DrawList(Sender^,Files);

   if Files^.IsDirectory and PathClick then
   begin
      UpdatePath(Path,PChar(@Files^.Name));
      PathClick:=False;
  end;

   DrawRect(Sender.Left + 90, Sender.Top + 5, Sender.Width - 220, 30, clWhite);
   WriteStr(Sender.Left + 100, Sender.Top + 20, Path, clBlack);

 end;
end;

procedure TDirForm.MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
var
 childFiles: PFile;
 Addr:TByteArray;
 ExeHeader:LongWord;

 EntryPoint:Cardinal;
 ImageBase:Cardinal;

 AppDir:array[0..39] of Char;

begin




 if (Files=nil)  then    //
 begin
    if PtInRect(Bounds(Sender^.Left+15,Sender^.Top+100,300,80), X, Y) then
    begin
      Files:= DrawList(Sender^,RootFile);
    end;
 end
 else
 begin
   childFiles := Files^.Child;
   while childFiles <> nil do
   begin
     if PtInRect(Bounds(childFiles^.X, childFiles^.Y,48,48), X, Y) then
     begin
      PathClick:=childFiles^.IsDirectory;
      if not childFiles^.IsDirectory then
      begin
        if PictureFile<>nil then
        begin
         // ShowMessage('PictureFile nil');
          FreeMem(PAnsiChar(PictureFile),SizeOf(PictureFile));
          PictureFile:=Nil;
        end;

        PictureFile:= PAnsiChar( MemAlloc(SizeOf(childFiles^.FileSize)));
        if PictureFile<> nil then
           ReadFileContent(childFiles^.Cluster,@PictureFile[0],childFiles^.FileSize);




        if Position(UpCase('.hex'),UpCase(PChar(@childFiles^.Name)))<> 0 then
         begin
            BaseAddr:=childFiles^.MemAddress;
            asm
               call  BaseAddr
            end;
            Exit;
         end;


        if Position(UpCase('.exe'),UpCase(PChar(@childFiles^.Name)))<> 0 then
        begin
            AppDir:='App/';
            StrCat(AppDir,childFiles^.Name);
            OpenExeFile(AppDir);

            Exit;
        end;



        
      end;

       Files:=childFiles;
       Exit;
     end;

   childFiles := childFiles^.Next;
 end;
 end;
end;


procedure TDirForm.MouseMove(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin
end;

procedure TDirForm.MouseUp(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin

end;

procedure TDirForm.MsgDlgCallBack(Sender:PObject;Msg:PChar;Button: TMsgDlgBtn);
begin
 if Button= mbYes then
  WriteLn(Msg)
   else

 if Button= mbNo then
    WriteLn('no')

   else
    WriteLn('cancel');
end;

Procedure TDirForm.MainMenuEnter(Sender: PObject;Item:PChar);
begin
  if StrComp(Item, 'Close') = 0 then Form1.Close(Form1);
   if StrComp(Item, 'New') = 0 then
   Messages.ShowMessageDlg(MsgDlgCallBack,'Dosya adi giriniz.', mtInformation, [mbYes, mbNo]);
   if StrComp(Item, 'Save') = 0 then
   Messages.InputBox(MsgDlgCallBack,'Dosya adi giriniz.', mtInformation, [mbYes, mbNo]);

   if StrComp(Item, 'Open') = 0 then
   Messages.ShowMessage('Dosya adi giriniz.', mtInformation);

end;


Procedure TDirForm.Init();
begin
  Form1:=nil;
  if Form1=nil then
  begin
    Form1:=AddForm('',FORM_WIDTH,FORM_HEIGHT,clWhite,[fbClose, fbMinimize, fbMaximize]);
    Form1.OnPaint:=Paint;
    Form1.OnMouseDown :=MouseDown;
    Form1.OnMouseMove:=MouseMove;
    Form1.OnMouseUp:=MouseUp;
    Form1^.IconFileName:='Save.bmp';

     MainMenu1:=AddMainMenu(Form1,'MainMenu',0,40, FORM_WIDTH,30,clRed);
    MainMenu1.AddMainMenu(['File','Edit','Help']);

    MainMenu1.AddSubMenu(0,['New','Open','Save','Close']);
    MainMenu1.AddSubMenu(1,['Cut','Copy','Paste','Delete']);
    MainMenu1.AddSubMenu(2,['Help','Tools','About']);

    MainMenu1.OnEnter:=MainMenuEnter;
    MainMenu1.PopupMenu.OnEnter:=MainMenuEnter;



    BtnPrevious:=  AddButton(Form1,'<', 5,5, 30,30, clMedGray);
    BtnPrevious.OnMouseDown :=BtnPreviousMouseDown;
    BtnNext:=  AddButton(Form1,'>', 45,5, 30,30, clMedGray);
    BtnNext.OnMouseDown :=BtnNextMouseDown;
    Path:= 'C:\';
    Files:=nil;
  end;
end;


// DIRFORM-------------------------------------------------------------------------



procedure THomeForm.BtnNextMouseDown(Sender:PObject;X, Y: Integer; IsActive: Boolean);
begin
  if  Files^.Next<>nil then
  begin
    Files:= Files^.Next;
  end;
end;

procedure THomeForm.BtnPreviousMouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin
  if  Files^.Parent<>nil then
  begin
    RemoveLastFolder(Path);
    Files:= Files^.Parent;
  end;
end;

procedure THomeForm.Paint(Sender:PObject; X, Y: Integer);
begin
 inherited;


   if Files=nil then Exit;

    if Position(UpCase('.bmp'),UpCase(PChar(@Files^.Name)))<> 0 then
       DrawBitmap(Sender,X,Y,Files,PictureFile)
    else
    if (Position(UpCase('.txt'),UpCase(PChar(@Files^.Name)))<> 0) or (Position(UpCase('.ini'),UpCase(PChar(@Files^.Name)))<> 0) then
       DrawText(Sender,X+5,Y+60,Files,PictureFile)
    else
    if Position(UpCase('.htm'),UpCase(PChar(@Files^.Name)))<> 0 then
       DrawText(Sender,X+5,Y+60,Files,PictureFile)
    else
    if Position(UpCase('.asm'),UpCase(PChar(@Files^.Name)))<> 0 then
       DrawText(Sender,X+5,Y+60,Files,PictureFile)
     else
      DrawList(Sender^,Files);

   if Files^.IsDirectory and PathClick then
   begin
      UpdatePath(Path,PChar(@Files^.Name));
      PathClick:=False;
  end;

   DrawRect(Sender.Left + 90, Sender.Top + 5, Sender.Width - 220, 30, clWhite);
   WriteStr(Sender.Left + 100, Sender.Top + 20, Path, clBlack);
end;




procedure THomeForm.MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
var
 childFiles: PFile;
 Addr:TByteArray;
begin
 childFiles := Files^.Child;
 while childFiles <> nil do
 begin
   if PtInRect(Bounds(childFiles^.X, childFiles^.Y,48,48), X, Y) then
   begin
      PathClick:=childFiles^.IsDirectory;
      if not childFiles^.IsDirectory then
      begin
        if PictureFile<>nil then
        begin
         // ShowMessage('PictureFile nil');
          FreeMem(PAnsiChar(PictureFile),SizeOf(PictureFile));
          PictureFile:=Nil;
        end;

        PictureFile:= PAnsiChar( MemAlloc(SizeOf(childFiles^.FileSize)));
        if PictureFile<> nil then
           ReadFileContent(childFiles^.Cluster,@PictureFile[0],childFiles^.FileSize);




        if Position(UpCase('.hex'),UpCase(PChar(@childFiles^.Name)))<> 0 then
         begin
            BaseAddr:=childFiles^.MemAddress;
            asm
               call  BaseAddr
            end;
            Exit;
         end;


        if Position(UpCase('.exe'),UpCase(PChar(@childFiles^.Name)))<> 0 then
        begin
           OpenExeFile(@childFiles^.Name);
           Exit;
        end;



        
      end;

       Files:=childFiles;
       Exit;
     end;

   childFiles := childFiles^.Next;
 end;
end;


procedure THomeForm.MouseMove(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin

end;

procedure THomeForm.MouseUp(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin

end;


procedure THomeForm.SetPath(FileName:PChar);
var
  DirectoryName: array[0..32] of Char;
  i, j: Integer;
  Drectory:PFile;
begin
  Drectory:=RootFile;
  i := 0;
  j := 0;
  DirectoryName := '';
  repeat
    case FileName[i] of
      '/','\':
        begin
          Drectory:=FindDrectory(RootFile,DirectoryName);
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



  UpdatePath(Path,FileName);
  Files:=FindDrectory(Drectory,DirectoryName);
  DrawList(Form1^,Files)
end;


Procedure THomeForm.Init();
begin
  Form1:=nil;
  if Form1=nil then
  begin
   Form1:=AddForm('',FORM_WIDTH,FORM_HEIGHT,clWhite,[fbClose, fbMinimize, fbMaximize]);
  Form1.OnPaint:=Paint;
  Form1.OnMouseDown :=MouseDown;
  Form1.OnMouseMove:=MouseMove;
  Form1.OnMouseUp:=MouseUp;
  Form1^.IconFileName:='Home.bmp';

  BtnPrevious:=  AddButton(Form1,'<', 5,5, 30,30, clMedGray);
  BtnPrevious.OnMouseDown :=BtnPreviousMouseDown;
  BtnNext:=  AddButton(Form1,'>', 45,5, 30,30, clMedGray);
  BtnNext.OnMouseDown :=BtnNextMouseDown;

  SetPath('Home');


  end;
end;


//TESTFORM---------------------------------------------------------------------

procedure TTestForm.Paint(Sender:PObject; X, Y: Integer);
begin
 inherited;

end;

procedure TTestForm.MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin
  
 
  // ShowMessage('ekrem');
// SendDHCPDiscover();
 // if  PopupMenu1.Visible=false then
  PopupMenu1.Show(X- Sender.Left, Y- Sender.Top);
end;


procedure TTestForm.MouseMove(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin
end;

procedure TTestForm.MouseUp(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin

end;


procedure TTestForm.ScrollBarScroll(Sender:PObject;var ScrollPos: Integer);
begin
  ProgressBar1^.Position:= ScrollPos;
  ProgressBar2^.Position:= ScrollPos;
end;


Procedure TTestForm.MainMenuEnter(Sender: PObject;Item:PChar);
begin
   Messages.Showmessage(Item);
end;

Procedure TTestForm.ListBoxEnter(Sender: PObject; Item:PChar);
begin
   Edit1.SetText(Item);
end;

Procedure TTestForm.Init();
begin
  Form1:=nil;
  if Form1=nil then
  begin
     Form1:=AddForm('Test Form',FORM_WIDTH,FORM_HEIGHT,clBtnFace,[fbClose, fbMinimize, fbMaximize]);
    Form1.OnPaint:=Paint;
    Form1.OnMouseDown :=MouseDown;
    Form1.OnMouseMove:=MouseMove;
    Form1.OnMouseUp:=MouseUp;


    Edit1:=AddEdit(Form1,'Edit1',10,100, 200,30,clRed);

    // Edit1.Initialize;
    
    Memo1:=AddMemo(Form1,'Memo1',10,150, 200,200,clRed);

    MainMenu1:=AddMainMenu(Form1,'MainMenu',0,40, FORM_WIDTH,30,clRed);
    MainMenu1.AddMainMenu(['File','Edit','Help']);

    MainMenu1.AddSubMenu(0,['New','Open','Save','Close']);
    MainMenu1.AddSubMenu(1,['Cut','Copy','Paste','Delete']);
    MainMenu1.AddSubMenu(2,['Help','Tools','About']);

    MainMenu1.OnEnter:=MainMenuEnter;
    MainMenu1.PopupMenu.OnEnter:=MainMenuEnter;


    ProgressBar1:=AddProgressBar(Form1,'ProgressBar1',10,360, 200,30,clRed);
    ScrollBar1 :=AddScrollBar(Form1,'ScrollBar1',10,400, 200,30,clRed);
    ScrollBar1^.OnScrollBarScroll:=ScrollBarScroll;

    ListBox1:=AddListBox(Form1,'ListBox1',300,150, 200,200,clRed);
    ListBox1^.AddString('EKREM KOCAK');
    ListBox1^.AddString('AYHAN KOCAK');
    ListBox1^.AddString('BERAT KOCAK');
    ListBox1^.AddString('HELLO...');
    ListBox1.OnEnter:=ListBoxEnter;


    ValEdit1:=AddValEdit(Form1,'ValEdit1',250,100, 200,30,clRed);

    ProgressBar2:=AddProgressBar(Form1,'ProgressBar2',260,150, 30,280,clRed);

    ScrollBar2 :=AddScrollBar(Form1,'ScrollBar2',220,150, 30,280,clRed,True);
    ScrollBar2^.OnScrollBarScroll:=ScrollBarScroll;   

    Label1:=AddLabel(Form1,'Label1',10,450, 200,30,clRed);
  end;
end;





//TSettings-----------------------------------------------------------------------------



procedure TSettings.Paint(Sender:PObject; X, Y: Integer);
begin
 inherited;

end;

procedure TSettings.MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin
  // ShowMessage('ekrem');
end;


procedure TSettings.MouseMove(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin
end;

procedure TSettings.MouseUp(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin

end;

procedure TSettings.SentBtnMouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin
 // WritePortW($604, $2000);  //  ESC QEMU CLOSE

  // WriteINIFile('Systems\Systems.ini','user','ecoder1');
 // WriteINIFile('Systems\Systems.ini','password','4321');
end;

procedure TSettings.SentBtn1MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin

    if CheckBox1^.Checked then
       WriteINIFile('Systems\Systems.ini','ShowWelcome','True')
    else
      WriteINIFile('Systems\Systems.ini','ShowWelcome','False');


     if CheckBox2^.Checked then
       WriteINIFile('Systems\Systems.ini','Rtl8139','True')
    else
      WriteINIFile('Systems\Systems.ini','Rtl8139','False');


     WriteINIFile('Systems\Systems.ini','user',@EdtUser^.Text[1]);
     WriteINIFile('Systems\Systems.ini','password',@EdtPassword^.Text[1]);
      
end;




Procedure TSettings.Init();
begin
  Form1:=nil;
  if Form1=nil then
  begin
    Form1:=AddForm('',300,400,clBtnFace,[fbClose]);
   // Form1^.Visible:=True;
   // Form1^.IsTaskBar:=True;
      Form1^.Color:=clBtnFace;
   
  {  Form1.OnPaint:=Paint;
    Form1.OnMouseDown :=MouseDown;

    Form1.OnMouseMove:=MouseMove;
    Form1.OnMouseUp:=MouseUp;}


     EdtUser:=AddEdit(Form1,'User',10,50, 200,30,clRed);

     ReadINIFile('Systems\Systems.ini','user',@EdtUser^.Text[1]);


     EdtPassword:=AddEdit(Form1,'Password',10,100, 200,30,clRed);

     ReadINIFile('Systems\Systems.ini','password',@EdtPassword^.Text[1]);

    CheckBox1:=AddCheckBox(Form1,'Welcome :',10,150, 200,20,clRed);
    CheckBox1^.Checked:= CompareINIValue('Systems\Systems.ini','showWelcome','True');
    CheckBox2:=AddCheckBox(Form1,'Rtl8139 Driver :',10,200, 200,20,clRed);
    CheckBox2^.Checked:= CompareINIValue('Systems\Systems.ini','Rtl8139','True');


    ComboBox1:=AddComboBox(Form1,'NetWork ',10,250, 200,20,clRed);
    ComboBox1.AddString('EKREM');
    ComboBox1.AddString('AYHAN');
    ComboBox1.AddString('BERAT');
    ComboBox1.AddString('OMER');
 


    SentBtn:= AddButton(Form1,'Kapat', 10,350, 100,30,clRed);
    SentBtn^.OnMouseDown:=SentBtnMouseDown;

    SentBtn1:= AddButton(Form1,'Save', 120,350, 100,30,clRed);
    SentBtn1^.OnMouseDown:=SentBtn1MouseDown;

  end;
end;

//TTCPClinetForm-----------------------------------------------------------------------------


procedure TTCPClinetForm.Paint(Sender:PObject; X, Y: Integer);
begin
 inherited;

end;

procedure TTCPClinetForm.MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin
  // ShowMessage('ekrem');
end;


procedure TTCPClinetForm.MouseMove(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin
end;

procedure TTCPClinetForm.MouseUp(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin

end;

procedure TTCPClinetForm.BtnConnectMouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
var
  ipAddr: LongWord;
  Port: Word;
begin

   ipAddr := IPPCharToLongWord(EdtIp^.Caption);
   Port:=EdtPort^.Value;
   TCPClient1.Connect($0A00020F,ipAddr,8080,Port);

   BtnSent^.Enabled:=True;
   BtnDisConnect^.Enabled:=True;
   BtnConnect^.Enabled:=False;
end;

procedure TTCPClinetForm.BtnSentMouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin
  TCPClient1.SendLn(MessageText.Caption);
end;

procedure TTCPClinetForm.BtnDisConnectMouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin

  TCPClient1.Disconnect();
  BtnSent^.Enabled:=False;
  BtnDisConnect^.Enabled:=False;
  BtnConnect^.Enabled:=True;
// HTTPServer1.Stop();

end;


procedure TTCPClinetForm.TCPClientExecute(Msg:PChar);
begin
 // MessageText.Caption:=Msg;
end;

Procedure TTCPClinetForm.Init();
begin
  Form1:=nil;
  if Form1=nil then
  begin
     Form1:=AddForm('TCP Client',FORM_WIDTH,FORM_HEIGHT,clBtnFace,[fbClose, fbMinimize, fbMaximize]);

    Form1.OnPaint:=Paint;
    Form1.OnMouseDown :=MouseDown;
    Form1.OnMouseMove:=MouseMove;
    Form1.OnMouseUp:=MouseUp;


   //  ActiveForm:=nil;

    MessageText:=AddEdit(Form1,'Memo1',10,150, 600,100,clRed);
    MessageText.Caption:='Hello World';
   // Form1.ActiveControl:=MessageText;


   EdtIp:=AddEdit(Form1,'127.0.0.1',10,50, 200,30,clRed);
   EdtIp.Text:=('127.0.0.1');

   EdtPort:=AddValEdit(Form1,'3389',300,50, 200,30,clRed);
   EdtPort.Value:=3390;

   TCPClient1.OnExecute:=TCPClientExecute;


    BtnConnect:= AddButton(Form1,'connect', 50,400, 150,50,clRed);
    BtnConnect^.OnMouseDown:=BtnConnectMouseDown;


    BtnSent:= AddButton(Form1,'Sent', 250,400, 150,50,clRed);
    BtnSent^.OnMouseDown:=BtnSentMouseDown;
    BtnSent^.Enabled:=False;

    BtnDisConnect:= AddButton(Form1,'Disconnect', 450,400, 150,50,clRed);
    BtnDisConnect^.OnMouseDown:=BtnDisConnectMouseDown;
    BtnDisConnect^.Enabled:=False;




  end;
end;


//TTCPServerForm-----------------------------------------------------------------------------


procedure TTCPServerForm.Paint(Sender:PObject; X, Y: Integer);
begin
 inherited;

end;

procedure TTCPServerForm.MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin
  // ShowMessage('ekrem');
end;


procedure TTCPServerForm.MouseMove(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin
end;

procedure TTCPServerForm.MouseUp(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin

end;

procedure TTCPServerForm.BtnConnectMouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
var
  ipAddr: LongWord;
  Port: Word;
begin

   ipAddr := IPPCharToLongWord(EdtIp^.Caption);
   Port:=EdtPort^.Value;
   TCPServer1.Start(Port);

   BtnSent^.Enabled:=True;
   BtnDisConnect^.Enabled:=True;
   BtnConnect^.Enabled:=False;
end;

procedure TTCPServerForm.BtnSentMouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin
 // TCPServer1.SendLn(MessageText.Text);
end;

procedure TTCPServerForm.BtnDisConnectMouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin

  TCPServer1.Stop;
  BtnSent^.Enabled:=False;
  BtnDisConnect^.Enabled:=False;
  BtnConnect^.Enabled:=True;
// HTTPServer1.Stop();

end;


procedure TTCPServerForm.TCPServerExecute(Msg:PChar);
begin
  MessageText.Text:=Msg;
end;

Procedure TTCPServerForm.Init();
begin
  Form1:=nil;
  if Form1=nil then
  begin
     Form1:=AddForm('TCP Server',FORM_WIDTH,FORM_HEIGHT,clBtnFace,[fbClose, fbMinimize, fbMaximize]);

    Form1.OnPaint:=Paint;
    Form1.OnMouseDown :=MouseDown;
    Form1.OnMouseMove:=MouseMove;
    Form1.OnMouseUp:=MouseUp;


   //  ActiveForm:=nil;

    MessageText:=AddEdit(Form1,'Memo1',10,150, 600,100,clRed);
    MessageText.Text:='Hello World';



   EdtIp:=AddEdit(Form1,'127.0.0.1',10,50, 200,30,clRed);
   EdtIp.Text:=('127.0.0.1');

   EdtPort:=AddValEdit(Form1,'3389',300,50, 200,30,clRed);
   EdtPort.Value:=3390;

   TCPServer1.OnExecute:=TCPServerExecute;


    BtnConnect:= AddButton(Form1,'Server Start', 50,400, 150,50,clRed);
    BtnConnect^.OnMouseDown:=BtnConnectMouseDown;


    BtnSent:= AddButton(Form1,'Sent', 250,400, 150,50,clRed);
    BtnSent^.OnMouseDown:=BtnSentMouseDown;
    BtnSent^.Enabled:=False;

    BtnDisConnect:= AddButton(Form1,'Server Stop', 450,400, 150,50,clRed);
    BtnDisConnect^.OnMouseDown:=BtnDisConnectMouseDown;
    BtnDisConnect^.Enabled:=False;




  end;
end;

//TNetWorkForm-----------------------------------------------------------------------------





procedure TNetWorkForm.Paint(Sender:PObject; X, Y: Integer);
begin
 inherited;

end;

procedure TNetWorkForm.MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin
  // ShowMessage('ekrem');
end;


procedure TNetWorkForm.MouseMove(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin
end;

procedure TNetWorkForm.MouseUp(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin

end;

procedure TNetWorkForm.BtnConnect1MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin
   HTTPServer1.Start(80);
   BtnDisConnect1^.Enabled:=True;
   BtnConnect1^.Enabled:=False;
end;



procedure TNetWorkForm.BtnDisConnect1MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin
  HTTPServer1.Stop();
  DeviceID:=0;
  BtnDisConnect1^.Enabled:=False;
  BtnConnect1^.Enabled:=True;
  

end;

procedure TNetWorkForm.ListBox1ListBoxEnter(Sender: PObject; Item:PChar);
begin


    if StrComp(Item, 'RTL8139') = 0    then
     begin
         DeviceID:=1;
         BtnConnect1^.Enabled:=True;
         Label1^.Caption:='RTL8139';
         RTL8139Dev.Active:=True;
         NE2000Dev.Active :=False;
         Label2^.Caption:='http://localhost:8080/';
     end
     else
     if StrComp(Item, 'NE2000') = 0    then
     begin
          DeviceID:=2;
          BtnConnect1^.Enabled:=True;
          Label1^.Caption:='NE2000';
          NE2000Dev.Active :=True;
          RTL8139Dev.Active:=False;
          Label2^.Caption:='http://localhost:8081/';
     end
     else
     begin
       DeviceID :=0;
       BtnConnect1^.Enabled:=False;
     end;




  // ShowMessage(ListBox1^.Lines[ListBox1^.SelectedIndex]);
end;






Procedure TNetWorkForm.Init();
begin
  Form1:=nil;
  if Form1=nil then
  begin
    Form1:=AddForm('Http Server',400,300,clBtnFace,[fbClose]);     //

    Form1.OnPaint:=Paint;
    Form1.OnMouseDown :=MouseDown;
    Form1.OnMouseMove:=MouseMove;
    Form1.OnMouseUp:=MouseUp;

    DeviceID:=0;
    Label1:=AddLabel(Form1,'NetWork Driver :',10,50, 200,30,clBlack);

    ListBox1:=AddListBox(Form1,'ListBox1',10,80, 380,100,clRed);


    ListBox1^.OnEnter:=ListBox1ListBoxEnter;

    if RTL8139Dev.Active then
    begin
      ListBox1^.AddString('RTL8139');

    end;

    if NE2000Dev.Active then
    begin
      ListBox1^.AddString('NE2000');
    end;

    Label2:=AddLabel(Form1,'http://localhost:8080/',10,190, 200,30,clBlack);

    BtnConnect1:= AddButton(Form1,'Http Server Start', 30,210, 150,50,clRed);
    BtnConnect1^.OnMouseDown:=BtnConnect1MouseDown;
    BtnConnect1^.Enabled:=False;



    BtnDisConnect1:= AddButton(Form1,'Http Server Stop', 200,210, 150,50,clRed);
    BtnDisConnect1^.OnMouseDown:=BtnDisConnect1MouseDown;
    BtnDisConnect1^.Enabled:=False;

  end;
end;






