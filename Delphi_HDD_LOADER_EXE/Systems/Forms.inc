
 const
  FORM_WIDTH = 640;
  FORM_HEIGHT = 480;


var
    Head: PForm=nil;       // Listenin baþý
    ActiveForm: PForm=nil;   // Seçilen rect
    IsResizing: Boolean;
    IsDragging: Boolean;
    ResizeOffsetX, ResizeOffsetY: Integer;
    MouseOffsetX, MouseOffsetY: Integer;


procedure DrawBitmap(Form :PObject;X,Y:Integer;Files: PFile;Buffer:PAnsiChar);
var
  bmpRec: PBMPHeader;

  Len: Integer;
  Bits: Integer;
  NewX, NewY: Integer;
  NewWidth, NewHeight: Integer;
  ScaleX, ScaleY: Single;
  I, J: Word;
  framebuffer: PByteArray;
  Backbuffer: PByteArray;
begin

  bmpRec:= PBMPHeader(Buffer);
  Bits := bmpRec^.Bits div 8;

    // E er resim formdan b y kse, boyutlar  ve oranlar  hesapla
    if (bmpRec^.Width > Form^.Width - 10) or (bmpRec^.Height > Form^.Height - 60) then
    begin
      NewWidth := Form^.Width-10 ;
      NewHeight := Form^.Height-60;
      ScaleX := NewWidth / bmpRec^.Width;
      ScaleY := NewHeight / bmpRec^.Height;

      // Yeni konumu hesapla
      NewX := X+5;
      NewY := Y+45;
    end
    else // E er resim formdan k   kse, sadece ortala
    begin
      NewWidth := bmpRec^.Width;
      NewHeight := bmpRec^.Height;
      ScaleX := 1.0;
      ScaleY := 1.0;

      // Ortalamak i in yeni konumu hesapla
      NewX := (X)+((Form^.Width - NewWidth) div 2);
      NewY := (Y)+((Form^.Height - NewHeight) div 2);
    end;

    for J := bmpRec^.Height - 1 downto 0 do
    begin
      framebuffer := @Buffer[SizeOf(TBMPHeader) + ((0 + J) * bmpRec^.Width + 0) *
        Bits];
        Backbuffer := @Screen_Buffer[((NewY + Round((bmpRec^.Height - 1 - J) *
        ScaleY)) * SCREEN_WIDTH + NewX) * 3];

      for I := 0 to bmpRec^.Width - 1 do
      begin
        if ((framebuffer[I * Bits] <> $FF) and (framebuffer[(I * Bits) + 1] <>
          $00) and (framebuffer[(I * Bits) + 2] <> $FF)) then
        begin
          // Yeni konumu ve boyutlar  kullanarak resmi formun belirtilen yerine  l eklendirilmi  olarak yerle tir
          Backbuffer[Round(I * ScaleX) * 3] := framebuffer[I * Bits];
          Backbuffer[Round(I * ScaleX) * 3 + 1] := framebuffer[(I * Bits) + 1];
          Backbuffer[Round(I * ScaleX) * 3 + 2] := framebuffer[(I * Bits) + 2];
        end;
      end;
    end;

end;

procedure DrawText(Form: PObject; X, Y: Integer; Files: PFile;Buffer:PAnsiChar;ScrollPos:Integer=0);
var

  Len: Integer;
  I: Integer;
  X1, Y1: Integer;
  FormHeight, MaxWidth: Integer;
  MaxLines:Integer;
begin

  X1 := 0;
  Y1 := 0;

  // Pencere yüksekliðini hesaplayýn ve kaç satýr gösterebileceðinizi belirleyin
  FormHeight := Form^.Height-60;

  MaxWidth:= (Form^.Width) div 9;
  MaxLines :=( FormHeight div 9);  // 9 pixel satýr yüksekliði kabul edildi
  MaxSize:= Files^.FileSize;
  I:=ScrollPos;

 { I := Form^.ScrollBar.ScrollPos*9;  // Pos deðiþkeninden baþlayarak okumaya baþla
  if MaxSize>MaxLines then
     Form^.IsScrollBar:=True
  else
     Form^.IsScrollBar:=False;  }

  while (I < Files^.FileSize) and (Y1 < MaxLines * 9) do
  begin
    case Buffer[I] of
      #13: // Enter
        begin
          X1 := 0;
          Inc(Y1, 9);
        end;

      #10: // Line feed
        begin
          X1 := 0;
          Inc(Y1, 9);
        end;

      #32: // Space
        begin
          Inc(X1, 9);
        end;

    else
      begin
        WriteChar(X + X1, Y + Y1, Char(Buffer[I]), clBlack);
        Inc(X1, 8);

        // Ekran geniþliðini aþarsa yeni satýra geç
        if X1 >= Form^.Width-60 then
        begin
          X1 := 0;
          Inc(Y1, 9);
        end;


      end;
    end;

    Inc(I);  // Bir sonraki karaktere geç
  end;
end;

function DrawList(Form: TObject;Root: PFile):PFile;
var
  Current: PFile;
  X, Y, ColumnWidth, RowHeight, MaxColumns, FileCount, Spacing: Integer;
  TextWidth: Integer;
begin
  FileCount := CountFiles(Root);
  if FileCount = 0 then Exit;

  ColumnWidth := 48;
  RowHeight := 48;
  Spacing := 48;

  MaxColumns := Form.Width div ColumnWidth;
  if MaxColumns = 0 then Exit;

  MaxColumns := Form.Width div (ColumnWidth + Spacing);
  if MaxColumns = 0 then Exit;


  X := Form.Left + Spacing;
  Y := Form.Top + Spacing + 40;

  Current := Root^.Child;
  while Current <> nil do
  begin
    if Current^.IsDirectory then
     begin
       DrawIcon(X,Y,PByteArray(FindFileAddr(RootFile,'Folder.bmp')));
        //   DrawIcon(X,Y,PByteArray(Initrd_Addr('Initrd/Folder.bmp')));

      end
      else
      begin
          if Position(UpCase('.bmp'),UpCase(PChar(@Current^.Name)))<> 0 then
            DrawIcon(X,Y,PByteArray(FindFileAddr(RootFile,'Image.bmp')))
          else
          if Position(UpCase('.exe'),UpCase(PChar(@Current^.Name)))<> 0 then
            DrawIcon(X,Y,PByteArray(FindFileAddr(RootFile,'Terminal.bmp')))
          else
             DrawIcon(X,Y,PByteArray(FindFileAddr(RootFile,'File.bmp')));
           // DrawIcon(X,Y,PByteArray(Initrd_Addr('Initrd/File.bmp')));
      end;


   // DrawIcon(X,Y,IconBuffer);
    Current^.X:=X;
    Current^.Y:=Y;
    TextWidth := StrLen(Current^.Name) * 8;
    WriteStr(X + (ColumnWidth div 2) - (TextWidth div 2), Y + ColumnWidth + 5, Current^.Name, clBlack);
    Inc(X, ColumnWidth + Spacing);

    if (X + ColumnWidth > Form.Left + Form.Width) then
    begin
      X := Form.Left + Spacing;
      Inc(Y, RowHeight + Spacing);
    end;

    if (Y + RowHeight > Form.Top + Form.Height) then
      Break;

   Current := Current^.Next;
  end;

  Result:=Root;
end;



procedure DeleteChild(Parent: PForm; ChildToDelete: PComponent);
var
 Size:LongWord;
begin
  if (Parent = nil) or (ChildToDelete = nil) then Exit;

  Size:=ChildToDelete^.ObjectSize;

  // Baðlantýlarý güncelle
  if ChildToDelete^.Previous <> nil then
    ChildToDelete^.Previous^.next := ChildToDelete^.next
  else
    Parent^.Child := ChildToDelete^.next; // Ýlk çocuk siliniyorsa

  if ChildToDelete^.next <> nil then
    ChildToDelete^.next^.Previous := ChildToDelete^.Previous;

  // Çocuðu sil
 FreeMem(ChildToDelete,Size);
end;







procedure CloseForm(Form: PForm);
var
  Current: PComponent;
begin
  if Form = nil then Exit;

  Current:=Form^.Child;

  while Current <> nil do
  begin
    // FreeMem(Current,SizeOf(TComponent));
     FreeMem(Current,Current^.ObjectSize);
     Current := Current^.Next;
  end;

  Form^.Visible:=False;

  if Form^.Previous <> nil then
    Form^.Previous^.next := Form^.next
  else
    head := Form^.next;

  if Form^.next <> nil then
    Form^.next^.Previous := Form^.Previous;

  Form^.Left:=0;
  Form^.Top:=0;
  Form^.Width:=0;
  Form^.Height:=0;
  Form^.ActiveControl:=nil;
 // if Form^.Previous<> nil then
    // ActiveForm:=Form^.Previous;

 // Formu bellekten temizle
  FreeMem(Form,SizeOf(TForm));

  //Showmessage(IntToStr( Form^.Left));

   Form:=Nil;

end;




function CountForms: Integer;
var
  Current: PForm;
  Count: Integer;
begin
  Count := 0;
  Current := Head;

  while Current <> nil do
  begin
    Inc(Count);
    Current := Current^.Next;
  end;

  Result := Count;
end;

function FindForm(Caption: PChar): PForm;
var
  Current: PForm;
begin
  Current := Head;

  while Current <> nil do
  begin
    if StrComp(Current^.Caption, Caption) = 0 then
    begin
      Result := Current;
      Exit;
    end;
    Current := Current^.Next;
  end;

  Result := nil; // Eðer form bulunamazsa nil döndür
end;



function FindComponent(Form:PForm;Caption:PChar): PComponent;
var
  Current: PComponent;
begin
  Current := Form^.Child;

  while Current <> nil do
  begin
    if StrComp(Current^.Caption, Caption) = 0 then
    begin
      Result := Current;
      Exit;
    end;
    Current := Current^.Next;
  end;

  Result := nil; // Eðer form bulunamazsa nil döndür
end;



Procedure ResizeChild(Form:PComponent;Width,Height:Integer);
var
  Temp: PComponent;
begin
  Temp := Form;
  while Temp <> nil do
  begin
       Temp^.Left := Round(Width * Temp^.LeftRatio);
       Temp^.Top := Round(Height * Temp^.TopRatio);
       Temp^.Width := Round(Width * Temp^.WidthRatio);
       Temp^.Height := Round(Height * Temp^.HeightRatio);
     Temp := Temp^.Next;
  end;
end;


procedure TForm.Show(Form:PForm);
begin
  Form^.Visible:=True;
end;

procedure TForm.Close(Form:PForm);
var
 ImageNode:PImageNode;
begin
  Dec(TaskBarIcon);
  Modal:=False;

  if Form^.IsExe then
  begin
    ImageNode:= FindImage(Form^.Caption);
    if ImageNode<> nil then
       UnloadImage(ImageNode^.Base);
 end;

  CloseForm(Form);


 

  Form:=Nil;
end;

procedure TForm.Minimized(Form:PForm);
begin
  Form^.IsTaskBar:=True;
  Form^.Visible:=False;
end;

procedure TForm.Maximized(Form:PForm);
begin
   IsMaximized:= not IsMaximized;
  if IsMaximized then
  begin
    Left := (SCREEN_WIDTH div 2)- (800 div 2);
    Top := (SCREEN_HEIGHT div 2)- (600 div 2);
    Width := 800;
    Height := 600;
  end
  else
  begin
     Left := (SCREEN_WIDTH div 2)- (640 div 2);
     Top := (SCREEN_HEIGHT div 2)- (480 div 2);
     Width := 640;
     Height := 480;
  end;

  if Form^.Child<>nil then
       ResizeChild(Form^.Child,Form^.Width,Form^.Height);
end;

procedure TForm.MouseDown(Form:PForm;X, Y: Integer; IsActive: Boolean);
var
  Current: PComponent;
  Find:Boolean;
begin
  Find:=True;
  Current :=Form^.Child;
  if Current = nil then Exit;
  
  while (Current <> nil) and Current^.Visible do
  begin
    if PtInRect(Bounds(Form^.Left+Current^.Left,Form^.Top+Current^.Top ,Current^.Width,Current^.Height), X, Y) then
    begin
        Form^.ActiveControl:=Current;

       if Assigned(Form^.ActiveControl^.OnMouseDown) and Form^.ActiveControl^.Enabled then
       begin
         Form^.ActiveControl^.OnMouseDown(Form^.ActiveControl,X,Y,IsActive);
         
         Exit;
        end;
     Find:=False;
    end;
    Current := Current^.Next;
    
  end;

  if Assigned(ActiveForm^.OnMouseDown) and Find then
        ActiveForm^.OnMouseDown(ActiveForm,X,Y,IsActive);
end;


procedure TForm.MouseMove(Form: PForm; X, Y: Integer; IsActive: Boolean);
var
  Current: PComponent;
begin
  // 1. Önce açýlýr veya yüzen (floating) bileþenleri tara
  Current := Child;
  while (Current <> nil) do
  begin
    if Current^.Visible and Current^.IsFloating then
    begin
      if PtInRect(Bounds(Left + Current^.Left, Top + Current^.Top,
                         Current^.Width, Current^.Height), X, Y) then
      begin
        if Assigned(Current^.OnMouseMove) then
          Current^.OnMouseMove(Current, X, Y, IsActive);
        Exit; // Öncelikli bileþende iþlem yapýldýysa çýk
      end
      else
      begin
           if Assigned(Current^.OnMouseLeave) then
          Current^.OnMouseLeave(Current, X, Y);
      end;
      

    end;
    Current := Current^.Next;
  end;

  // 2. Sonra normal bileþenleri tara
  Current :=Child;
  while (Current <> nil) do
  begin
    if Current^.Visible and not Current^.IsFloating then
    begin
      if PtInRect(Bounds(Left + Current^.Left,Top + Current^.Top,
                         Current^.Width, Current^.Height), X, Y) then
      begin
         Form^.ActiveControl:=Current;
        if Assigned(Current^.OnMouseMove) then
          Current^.OnMouseMove(Current, X, Y, IsActive);
          Exit;
      end
       else
      begin
           if Assigned(Current^.OnMouseLeave) then
          Current^.OnMouseLeave(Current, X, Y);
      end;

      
    end;
    Current := Current^.Next;
  end;

   if Assigned(ActiveForm^.OnMouseMove) then
       ActiveForm^.OnMouseMove(ActiveForm,X,Y,IsActive);
end;



procedure TForm.MouseUp(Form:PForm;X, Y: Integer; IsActive: Boolean);
var
  Current: PComponent;
begin
  Current :=Form^.Child;
  if Current = nil then Exit;

   while (Current <> nil) and Current^.Visible do
  begin
    if PtInRect(Bounds(Form^.Left+Current^.Left,Form^.Top+Current^.Top ,Current^.Width,Current^.Height), X, Y) then
    begin
       if Assigned(Current^.OnMouseUp) then
       Current^.OnMouseUp(Current,X,Y,IsActive);
       Exit;
    end;
    Current := Current^.Next;
  end;

   if Assigned(ActiveForm^.OnMouseUp) then
        ActiveForm^.OnMouseUp(ActiveForm,X,Y,IsActive);
end;

procedure TForm.CloseFormHandler(Sender:PObject;X, Y: Integer; IsActive: Boolean);
begin
  Close(@Self);
end;

procedure TForm.MaximizeFormHandler(Sender:PObject;X, Y: Integer; IsActive: Boolean);
begin
  Maximized(@Self);
end;


procedure TForm.MinimizeFormHandler(Sender:PObject;X, Y: Integer; IsActive: Boolean);
begin
   Minimized(@Self);
end;





function FindActiveForm(Form:PForm;MouseX, MouseY: Integer): PForm;
var
  Current, Last: PForm;
begin

  
  // Önce listenin son elemanýný bul
  Last := Head;
  while Last <> nil do
  begin
    if Last^.Next = nil then Break; // Son elemana ulaþtýk
    Last := Last^.Next;
  end;

  // Sondan baþa tarama için Current’ý son elemana ayarla
  Current := Last;
  Result := Form; // Varsayýlan olarak hiçbir þey seçilmedi

 if (Result<>nil) and (Result^.Modal) then exit;

  // Eðer mouse zaten seçili rect’in içindeyse, deðiþiklik yapma
  if (ActiveForm <> nil)  and
     (MouseX >= ActiveForm^.Left) and (MouseX <= ActiveForm^.Left + ActiveForm^.Width) and
     (MouseY >= ActiveForm^.Top) and (MouseY <= ActiveForm^.Top + ActiveForm^.Height) then
  begin
    Result := ActiveForm; // Seçili olaný koru
    Exit; // Fonksiyondan çýk
  end;

  // Sondan baþa doðru tarama
  while Current <> nil do
  begin


    if (MouseX >= Current^.Left) and (MouseX <= Current^.Left + Current^.Width) and
       (MouseY >= Current^.Top) and (MouseY <= Current^.Top + Current^.Height) then
    begin
      Result := Current; // Yeni bir rect seçildi
      Exit; // Bulunca çýk
    end;
    Current := Current^.Previous; // Geri yönde ilerle
  end;
end;



procedure PaintChildren(Child: PComponent; X, Y: Integer);
var
  Current, Special: PComponent;
begin
  // 1. Normal bileþenleri çiz
  Current := Child;
  while Current <> nil do
  begin
    if Current^.Visible and not Current^.IsFloating then
    begin
      if Assigned(Current^.OnPaint) then
        Current^.OnPaint(Current, Current^.Left + X, Current^.Top + Y);
    end;
    Current := Current^.Next;
  end;

  // 2. "Yüzen" bileþenleri (açýlýr kutular vs.) en sona býrak
  Special := Child;
  while Special <> nil do
  begin
    if Special^.Visible and Special^.IsFloating then
    begin
      if Assigned(Special^.OnPaint) then
        Special^.OnPaint(Special, Special^.Left + X, Special^.Top + Y);
    end;
    Special := Special^.Next;
  end;
end;



procedure PaintForms();
var
  Current: PForm;
begin
  Current := Head;


  while Current <> nil do
  begin
    if (Current <> ActiveForm) and Current^.Visible then
    begin
      DrawRect(Current^.Left-4, Current^.Top-4, Current^.Width+8, Current^.Height+8,Current^.BgColor );
      DrawRect(Current^.Left, Current^.Top, Current^.Width, Current^.Height, Current^.Color);
     // DrawGradient(Current^.Left, Current^.Top, Current^.Width, 40, clGray, clSilver, 128,True);
      DrawGradient(Current^.Left, Current^.Top+Current^.Height-20, Current^.Width, 20,  clGray, clSilver,128);
      
      WriteStr(Current^.Left+5, Current^.Top+15,Current^.Caption,1);
      if Assigned(Current^.OnPaint) then
       Current^.OnPaint(Current,Current^.Left,Current^.Top);
      PaintChildren(Current^.Child, Current^.Left, Current^.Top);
    end;
    Current := Current^.Next;
  end;


  if (ActiveForm <> nil) and ActiveForm^.Visible then
  begin
    DrawRect(ActiveForm^.Left-3, ActiveForm^.Top-3, ActiveForm^.Width+6, ActiveForm^.Height+6, ActiveForm^.BgColor);
    DrawRect(ActiveForm^.Left, ActiveForm^.Top, ActiveForm^.Width, ActiveForm^.Height, ActiveForm^.Color);
  //  DrawGradient(ActiveForm^.Left,ActiveForm^.Top, ActiveForm^.Width, 40,ActiveForm^.HeaderColor, clGray,128);
    DrawGradient(ActiveForm^.Left, ActiveForm^.Top+ActiveForm^.Height-20, ActiveForm^.Width, 20,  clGray, clSilver,128);

    if (ActiveForm^.BorderStyle=bsWindow) then
        DrawRect(ActiveForm^.Left + ActiveForm^.Width-6,ActiveForm^.Top+ ActiveForm^.Height - 6,12,12, clYellow);
   
    WriteStr(ActiveForm^.Left+5, ActiveForm^.Top+15,ActiveForm^.Caption,clBlack,1);
    if Assigned(ActiveForm^.OnPaint) then
       ActiveForm^.OnPaint(ActiveForm,ActiveForm^.Left,ActiveForm^.Top);
     PaintChildren(ActiveForm^.Child, ActiveForm^.Left, ActiveForm^.Top);
  end;


end;

procedure AddFormButton(Form: PForm; Caption: PChar; Left, Top: Integer; OnClick: TMouseDown);
var
  Btn: PButton;
begin
  Btn :=  AddButton(Form,Caption, Left,Top, 30,30,clRed);
  Btn^.OnMouseDown:=OnClick;
  Btn^.IsFloating:=True;

end;

function AddForm(Caption:PChar;Width:Integer=FORM_WIDTH;Height :Integer= FORM_HEIGHT;Color:TColor =clBtnFace ;Buttons: TFormButtons = [fbClose];BorderStyle:TBorderStyle=bsWindow): PForm;
var
   Current: PForm;
   BtnLeft: Integer;
begin
  // Yeni pencere için bellek ayýr
  Result:=nil;
  Result := PForm(MemAlloc(SizeOf(TForm)));
  if Result = nil then
  begin
    Result := nil;
    Exit;
  end;
  Result^.IsExe:=False;
  Result^.Next := nil;
  Result^.Previous := nil;
  Result^.Child := nil;
  Move(Caption[0],Result^.Caption[0],StrLen(Caption));
  Result^.BgColor:=clDkGray ;//clNavy;//RandRange(clBlack,clWhite);
  Result^.Color:= Color ;//clBtnFace;//clWhite;
  Result^.HeaderColor:=clBtnFace;
  Result^.Left :=(TaskBarIcon*30)+ (SCREEN_WIDTH div 2)- (Width div 2);
  Result^.Top :=(TaskBarIcon*30)+ (SCREEN_HEIGHT div 2)- (Height div 2);
  Result^.Width := Width;
  Result^.Height :=Height;
  Result^.Visible:=True;
  Result^.Modal:=False;
  Result^.Handle:=DWORD(@Result);//FormHandle;
  Result^.BorderStyle:=BorderStyle;
  Result^.ObjectSize:=SizeOf(TForm);
  Result^.TaskBarX:=0;
  Result^.TaskBarY:=0;
  Result^.IsTaskBar:=False;
  Result^.IconFileName:='Folder.bmp';
  Result^.framebuffer:=LongWord(@Screen_Buffer);
  Inc(TaskBarIcon);
  ActiveForm:=Result;

  BtnLeft := Result^.Width - 40;

   AddHeader(Result,Caption,0,0,Width,30,clBtnFace);

  if (fbClose in Buttons) and ((BorderStyle=bsWindow) or (BorderStyle=bsDialog) )then
  begin
    AddFormButton(Result, 'X', BtnLeft, 5, Result^.CloseFormHandler);

    Dec(BtnLeft, 40);
  end;
  if (fbMaximize in Buttons) and (BorderStyle=bsWindow) then
  begin
    AddFormButton(Result, '[]', BtnLeft, 5, Result^.MaximizeFormHandler);
    Dec(BtnLeft, 40);
  end;
  if (fbMinimize in Buttons) and (BorderStyle=bsWindow) then
  begin
    AddFormButton(Result, '_', BtnLeft, 5, Result^.MinimizeFormHandler);
    Dec(BtnLeft, 40);
  end;

  if Head = nil then
  begin
    Head := Result;
  end
  else
  begin
    // Son düðüme git
    Current := Head;
    while Current^.next <> nil do
      Current := Current^.next;

    // Yeni düðümü sona ekle
    Current^.next := Result;
    Result^.Previous := Current;
  end;


end;









