// TPaintBox

VAR
  Colors:array[0..MAX_COLORBOX-1] of TColor=(clRed,clMaroon,clGreen,clNavy,clPurple,clTeal,clCream,clSilver,clRed,clLime,clYellow,clBlue,clFuchsia,clWhite);



procedure TPaintBox.MouseUp(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin
  IsMove:=False;
end;

procedure TPaintBox.MouseMove(Sender: PObject; X, Y: Integer; IsActive: Boolean);
begin
 if IsMove then
 begin
   SetPixel(X-Parent^.Left-5,Y-Parent^.Top-50,PaintColor);
 end;
end;

procedure TPaintBox.MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
var
  I,PosX: Integer;
begin
  IsMove:=True;

  PosX := Parent^.Left + 10;  // Baþlangýç X pozisyonu
  for i := 0 to MAX_COLORBOX-1 do
  begin

      if PtInRect(Bounds(PosX,Parent^.Top+60, 25, 25),X,Y) then
      begin
         PaintColor:=Colors[I];
         Colors[0]:=Colors[I];
         Break;
      end;

    PosX := PosX + 40;  // Her dikdörtgen arasýnda 5 piksel boþluk olacak þekilde artýr
  end;
end;

procedure TPaintBox.Paint(Sender:PObject;X, Y: Integer);
var
  framebuffer: PByteArray;
  Backbuffer: PByteArray;
  PixelIndex, PosX,I: Integer;
begin
  for Y := 0 to Parent^.HEIGHT - 100 do
  begin
    // **LongWord Adresini PByteArray olarak dönüþtür** Form^.Framebuffer
    framebuffer := PByteArray(Ptr(Parent^.Framebuffer+ ((Parent^.Top+Y + 55) * SCREEN_WIDTH +Parent^.Left+ 5) * SCREEN_DEPTH));

    // Boyama alaný buffer'ý
    Backbuffer := @Pixels[(Y * PIXEL_WIDTH) * PIXEL_DEPTH];

    for X := 5 to Parent^.WIDTH - 10 do
    begin
      PixelIndex := X * SCREEN_DEPTH; // Piksel konumu

      // **24-bit renk kopyalama (RGB888)**
      framebuffer[PixelIndex + 2]     := Backbuffer[PixelIndex];     // R
      framebuffer[PixelIndex + 1] := Backbuffer[PixelIndex + 1]; // G
      framebuffer[PixelIndex    ] := Backbuffer[PixelIndex + 2]; // B
    end;
  end;

  PosX := 10;
  for i := 0 to MAX_COLORBOX-1 do
  begin
    FillRect(PosX,10, 25, 25, Colors[I]);
    PosX := PosX + 40;  // Her dikdörtgen arasýnda 5 piksel boþluk olacak þekilde artýr
  end; 
end;

procedure TPaintBox.FillRect(X,Y,W,H:Integer; C:TColor);
var
 I,J,addr:Integer;
begin
  if (x >= 0) and (x < PIXEL_WIDTH) and (y >= 0) and (y < PIXEL_HEIGHT) then
  begin
    I := y ;
    while I < (y + h) do
    begin
      J:= x;
      while J < (x + w) do
      begin
           addr:=((I*PIXEL_WIDTH)+J)*PIXEL_DEPTH ;

           Pixels[addr]:= C and $FF;
           Pixels[addr+1]:=(C shr 8) and $FF;
           Pixels[addr+2]:=(C shr 16) and $FF;
       inc(J);
      end;
    inc(I);
   end;
  end;
end;


procedure TPaintBox.SetPixel(x, y: Integer; C: TColor = clWhite);
var
  addr: integer;
  R, G, B: Byte;
begin
  if (X >= 0) and (X < PIXEL_WIDTH) and (Y >= 0) and (Y < PIXEL_HEIGHT) then
  begin
    addr := ((Y * PIXEL_WIDTH) + X) * PIXEL_DEPTH;
    ColorToRGB(C, R, G, B);
    Pixels[addr] := R;
    Pixels[addr + 1] := G;
    Pixels[addr + 2] := B;
  end;
end;

function AddPaintBox(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PPaintBox;
var
  Current: PComponent;
begin
  Result:=nil;
  // Bellek tahsis et
  Result := PPaintBox(MemAlloc(SizeOf(TPaintBox)));
  if Result = nil then Exit;

  // Pencere özelliklerini ata
  Result^.Left := X;
  Result^.Top := Y;
  Result^.Width := W;
  Result^.Height := H;
  Result^.Color := Color;
 // FillChar(Result^.Caption,SizeOf(Result^.Caption),#0);
  Move(Caption[0],Result^.Caption[0],StrLen(Caption));
  Result^.Visible:=True;
  Result^.OnPaint:=Result.Paint;
  Result^.OnMouseDown:=Result^.MouseDown;
  Result^.OnMouseMove:=Result^.MouseMove;
  Result^.OnMouseUp:=Result^.MouseUp;
  Result^.Parent:=Parent;
  Result^.ObjectSize:=SizeOf(TPaintBox);
  Result^.Handle:=DWORD(@Result);
  Result^.Enabled:=True;
  Result^.BorderColor:=clDkGray;
  Result^.IsMove:=False;
  Result^.PaintColor:=clRed;
  

  if parent^.Child = nil then
  begin
    parent^.Child := Result;
  end
  else
  begin
    Current := parent^.Child;
    while Current^.next <> nil do
      Current := Current^.next;
    Current^.next := Result;
    Result^.Previous := Current;
  end;

  // Parent ile oranlarýný hesapla
  Result^.LeftRatio := Result^.Left / Parent^.Width;
  Result^.TopRatio := Result^.Top / Parent^.Height;
  Result^.WidthRatio := Result^.Width / Parent^.Width;
  Result^.HeightRatio := Result^.Height / Parent^.Height;
end;








// TBUTTON-------------------------------------------------------------
procedure TButton.Paint(Sender:PObject;X, Y: Integer);
begin
    DrawRect(X-2, Y-2, Sender^.Width+4, Sender^.Height+4, BorderColor);

   if (ActiveForm^.ActiveControl=@Self) and Enabled  then
   begin
      DrawGradient(X, Y, Sender^.Width, Sender^.Height,clMedGray,clBtnFace,  100);
   end
   else
   if (ActiveForm^.ActiveControl<>@Self) and Enabled  then
   begin
     DrawRect(X-1, Y-1, Sender^.Width+2, Sender^.Height+2, clGray);
     DrawGradient(X, Y, Sender^.Width, Sender^.Height,clBtnFace, clMedGray, 128);
   end
   else
   if (Enabled=False)  then
   begin
       DrawRect(X-1, Y-1, Sender^.Width+2, Sender^.Height+2, clGray);
       DrawGradient(X, Y, Sender^.Width, Sender^.Height, clBtnFace,  clGray, 128);
   end;



   DrawCenterText(X, Y, Sender^.Width, Sender^.Height,@Sender^.Caption[0],clBlack);
end;

function AddButton(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PButton; 
var
  Current: PComponent;
begin
  Result:=nil;
  // Bellek tahsis et
  Result := PButton(MemAlloc(SizeOf(TButton)));
  if Result = nil then Exit;

  // Pencere özelliklerini ata
  Result^.Left := X;
  Result^.Top := Y;
  Result^.Width := W;
  Result^.Height := H;
  Result^.Color := Color;
 // FillChar(Result^.Caption,SizeOf(Result^.Caption),#0);
  Move(Caption[0],Result^.Caption[0],StrLen(Caption));
  Result^.Visible:=True;
  Result^.OnPaint:=Result.Paint;
  Result^.ObjectSize:=SizeOf(TButton);
  Result^.Handle:=DWORD(@Result);
  Result^.Enabled:=True;
  Result^.BorderColor:=clDkGray;
  

  if parent^.Child = nil then
  begin
    parent^.Child := Result;
  end
  else
  begin
    Current := parent^.Child;
    while Current^.next <> nil do
      Current := Current^.next;
    Current^.next := Result;
    Result^.Previous := Current;
  end;

  // Parent ile oranlarýný hesapla
  Result^.LeftRatio := Result^.Left / Parent^.Width;
  Result^.TopRatio := Result^.Top / Parent^.Height;
  Result^.WidthRatio := Result^.Width / Parent^.Width;
  Result^.HeightRatio := Result^.Height / Parent^.Height;
end;

// TEDIT-------------------------------------------------------------

 

procedure TEdit.KeyDown(Sender:PObject;Key:Char);
var
  Len:Integer;
begin

 
  Len:=StrLen(@Text);

  if (Key = #8) and (Len>=1) then  // Backspace (Silme iþlemi)
  begin
    Text[Len-1] := #0;  // Son karakteri sil
  end
  else if Key = #13 then  // Enter (Yeni Satýr)
  begin
    StrCat(@Text, #13#10);  // Yeni satýr ekle
  end
  else
  begin
    // Yeni karakter ekleme
    if  (Len < 11) then
       Text[Len]:=Key;
   end;
 
end;

procedure TEdit.MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin

end;

procedure TEdit.Paint(Sender:PObject;X, Y: Integer);
begin
    if ActiveForm^.ActiveControl=@Self then
       DrawRect(X-1, Y-1, Sender^.Width+3, Sender^.Height+3, clGray)
   else
       DrawRect(X-1, Y-1, Sender^.Width+2, Sender^.Height+2, clGray);

   DrawRect(X, Y, Sender^.Width, Sender^.Height, clWhite);
   DrawCenterText(X,Y, Sender^.Width, Sender^.Height,@Text[1],clBlack)
end;



procedure TEdit.SetText(Value:Pchar);
begin
  StrCopy(@Text[1],Value);
end;

function AddEdit(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PEdit;
var
  Current: PComponent;
  Edit:TEdit;
begin
  Result:=nil;
  Result := PEdit(MemAlloc(SizeOf(TEdit)));
  if Result = nil then Exit;

  // Pencere özelliklerini ata
  Result^.Left := X;
  Result^.Top := Y;
  Result^.Width := W;
  Result^.Height := H;
  Result^.Color := Color;
  Result^.Visible:=True;
  Move(Caption[0],Result^.Caption[0],StrLen(Caption));
  Result^.OnPaint:=Result^.Paint;
  Result^.OnKeyDown:=Result^.KeyDown;
  Result^.Text:='Edit1';
  Result^.Enabled:=True;
  Result^.ObjectSize:=SizeOf(TEdit);



 if parent^.Child = nil then
  begin
    parent^.Child := Result;
  end
  else
  begin
    Current := parent^.Child;
    while Current^.next <> nil do
      Current := Current^.next;
    Current^.next := Result;
    Result^.Previous := Current;
  end;

  // Parent ile oranlarýný hesapla
  Result^.LeftRatio := Result^.Left / Parent^.Width;
  Result^.TopRatio := Result^.Top / Parent^.Height;
  Result^.WidthRatio := Result^.Width / Parent^.Width;
  Result^.HeightRatio := Result^.Height / Parent^.Height;


end;


// TVALEDIT-------------------------------------------------------------

procedure TValEdit.KeyDown(Sender: PObject; Key: Char);
var
  Len, I, TempValue: Integer;
begin
  // Sadece rakamlara (0-9) ve backspace'e izin ver
  if Key in ['0'..'9', #8] then
  begin
    Len := StrLen(@Text);

    // Backspace tuþuna basýldýysa son karakteri sil
    if Key = #8 then
    begin
      if Len > 0 then
        Text[Len - 1] := #0;
    end
    else if Len < 11 then // Maksimum uzunluk kontrolü
    begin
      Text[Len] := Key;
      Text[Len + 1] := #0;  // String'in sonuna null karakter ekle
    end;

    // Elle sayý dönüþümü
    TempValue := 0;
    for I := 0 to StrLen(@Text) - 1 do
    begin
      TempValue := (TempValue * 10) + (Byte(Text[I]) - Byte('0'));
    end;

    Value := TempValue; // Güncellenen deðeri kaydet
  end;
end;

procedure TValEdit.MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin
 // Value:=1234;
end;

procedure TValEdit.Paint(Sender:PObject;X, Y: Integer);
begin
    if ActiveForm^.ActiveControl=@Self then
       DrawRect(X-1, Y-1, Sender^.Width+3, Sender^.Height+3, clGray)
   else
       DrawRect(X-1, Y-1, Sender^.Width+2, Sender^.Height+2, clGray);

   DrawRect(X, Y, Sender^.Width, Sender^.Height, clWhite);
   DrawCenterText(X,Y, Sender^.Width, Sender^.Height,PChar(IntToStr(Value)),clBlack);
end;

function AddValEdit(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PValEdit;
var
  Current: PComponent;
begin
  // Bellek tahsis et
  Result := PValEdit(MemAlloc(SizeOf(TValEdit)));
  if Result = nil then Exit;

  // Pencere özelliklerini ata
  Result^.Left := X;
  Result^.Top := Y;
  Result^.Width := W;
  Result^.Height := H;
  Result^.Color := Color;
  Result^.Visible:=True;
  Move(Caption[0],Result^.Caption[0],StrLen(Caption));
  Result^.OnPaint:=Result^.Paint;
  Result^.OnKeyDown:=Result^.KeyDown;
  Result^.OnMouseDown:=Result^.MouseDown;
  Result^.Value:=0;
  Result^.ObjectSize:=SizeOf(TValEdit);
  Result^.Enabled:=True;
 if parent^.Child = nil then
  begin
    parent^.Child := Result;
  end
  else
  begin
    Current := parent^.Child;
    while Current^.next <> nil do
      Current := Current^.next;
    Current^.next := Result;
    Result^.Previous := Current;
  end;

  // Parent ile oranlarýný hesapla
  Result^.LeftRatio := Result^.Left / Parent^.Width;
  Result^.TopRatio := Result^.Top / Parent^.Height;
  Result^.WidthRatio := Result^.Width / Parent^.Width;
  Result^.HeightRatio := Result^.Height / Parent^.Height;
end;



// TMEMO

function AddMemo(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PMemo;
var
  Current: PComponent;
begin
  // Bellek tahsis et
  Result := PMemo(MemAlloc(SizeOf(TMemo)));
  if Result = nil then Exit;

  // Pencere özelliklerini ata
  Result^.Left := X;
  Result^.Top := Y;
  Result^.Width := W;
  Result^.Height := H;
  Result^.Color := Color;
  Result^.Visible:=True;
  Move(Caption[0],Result^.Caption[0],StrLen(Caption));

  Result^.OnPaint:=Result.Paint;
  Result^.OnKeyDown:=Result.KeyDown;
  Result^.Resize(H);

  FillChar(Result^.Text,SizeOf(Result^.Text),#0);
  Move('Memo1',Result^.Text[0],5);
  Result^.CursorX:=0;
  Result^.CursorY:=1;
  Result^.ObjectSize:=SizeOf(TMemo);
  Result^.Enabled:=True;
  if parent^.Child = nil then
  begin
    parent^.Child := Result;
  end
  else
  begin
    Current := parent^.Child;
    while Current^.next <> nil do
      Current := Current^.next;
    Current^.next := Result;
    Result^.Previous := Current;
  end;

  // Parent ile oranlarýný hesapla
  Result^.LeftRatio := Result^.Left / Parent^.Width;
  Result^.TopRatio := Result^.Top / Parent^.Height;
  Result^.WidthRatio := Result^.Width / Parent^.Width;
  Result^.HeightRatio := Result^.Height / Parent^.Height;
end;



procedure TMemo.Paint(Sender:PObject; X, Y: Integer);
var
  I, J: Integer;
begin
  inherited;
    if ActiveForm^.ActiveControl=@Self then
       DrawRect(X-1, Y-1, Sender^.Width+3, Sender^.Height+3, clGray)
   else
       DrawRect(X-1, Y-1, Sender^.Width+2, Sender^.Height+2, clGray);
       
   DrawRect(X, Y, Sender^.Width, Sender^.Height, clWhite);
  J := 0;
  for I := 0 to TEXT_HEIGHT - 1 do
  begin
    if Text[I][0] <> #0 then
    begin
      WriteStr(X, Y + J, PChar(@Text[I][0]), clBlack);
      Inc(J, 9);
    end;
  end;
end;


procedure TMemo.ScrollUp;
var
  I: Integer;
begin
  for I := 0 to TextHeight - 2 do
    Move(Text[I + 1, 0], Text[I, 0], TEXT_WIDTH);

  FillChar(Text[TextHeight - 1, 0], TEXT_WIDTH, #0);
end;

procedure TMemo.Resize(NewHeight: Integer);
begin
  TextHeight := NewHeight div 8;  // 8 piksel karakter yüksekliði varsayýlýyor

  if TextHeight > TEXT_HEIGHT then
    TextHeight := TEXT_HEIGHT  // Maksimum sýnýr
  else if TextHeight < 1 then
    TextHeight := 1;  // Minimum sýnýr
end;

procedure TMemo.KeyDown(Sender:PObject; Key: Char);
begin
  if Key = #0 then Exit;

  case Key of
    #13: // ENTER
    begin

        Inc(CursorY);
        CursorX := 0;



      if CursorY >= TextHeight-1 then
      begin
        ScrollUp;
        CursorY := TextHeight - 1;
      end;

    end;

    #8: // BACKSPACE
    begin
      if CursorX > 0 then
      begin
        Dec(CursorX);
        Text[CursorY, CursorX] := #0;
      end;

       if (CursorX = 0) and  (CursorY > -1) then
      begin
        Dec(CursorY);
        CursorX:=StrLen(PChar(@Text[CursorY, 0]));
        Text[CursorY, CursorX] := #0;
      end;

    end

    else // Normal karakter giriþi
    begin
      if CursorX < TEXT_WIDTH - 1 then
      begin
        Text[CursorY, CursorX] := Key;
        Inc(CursorX);
      end;
    end;
  end;
end;



procedure TMemo.MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin
  // inherited ;

end;


// TLISTBOX

function AddListBox(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PListBox;
var
  Current: PComponent;
begin
  // Bellek tahsis et
  Result := PListBox(MemAlloc(SizeOf(TListBox)));
  if Result = nil then Exit;
   Result^.Parent:=Parent;
  // Pencere özelliklerini ata
  Result^.Left := X;
  Result^.Top := Y;
  Result^.Width := W;
  Result^.Height := H;
  Result^.Color := Color;
  Result^.Visible:=True;
  Move(Caption[0],Result^.Caption[0],StrLen(Caption));

  Result^.OnPaint:=Result.Paint;
  Result^.OnMouseDown :=Result^.MouseDown;
  Result^.OnKeyDown:=Result^.KeyDown;
  FillChar(Result^.Lines,SizeOf(Result^.Lines),#0);
//  Result^.Lines:='ListBox';//#13;
  Result^.ObjectSize:=SizeOf(TListBox);
  Result^.Enabled:=True;
  Result^.SelectedIndex:=-1;
  Result^.LineCount:=0;
  Result^.ScrollOffset:=0;
 if parent^.Child = nil then
  begin
    parent^.Child := Result;
  end
  else
  begin
    Current := parent^.Child;
    while Current^.next <> nil do
      Current := Current^.next;
    Current^.next := Result;
    Result^.Previous := Current;
  end;

  // Parent ile oranlarýný hesapla
  Result^.LeftRatio := Result^.Left / Parent^.Width;
  Result^.TopRatio := Result^.Top / Parent^.Height;
  Result^.WidthRatio := Result^.Width / Parent^.Width;
  Result^.HeightRatio := Result^.Height / Parent^.Height;
end;



procedure TListBox.KeyDown(Sender:PObject;Key:Char);
begin
  if key='A' then ScrollUp;
  if key='B' then ScrollDown(Height div 20);
end;

procedure TListBox.ScrollUp;
begin
  if ScrollOffset > 0 then
    Dec(ScrollOffset);
end;

procedure TListBox.ScrollDown(VisibleLines: Integer);
begin
  if ScrollOffset < LineCount - VisibleLines then
    Inc(ScrollOffset);
end;


procedure TListBox.Paint(Sender: PObject; X, Y: Integer);
var
  I, PosY, Index: Integer;
begin
   if ActiveForm^.ActiveControl=@Self then
       DrawRect(X-1, Y-1, Sender^.Width+3, Sender^.Height+3, clGray)
   else
       DrawRect(X-1, Y-1, Sender^.Width+2, Sender^.Height+2, clGray);

       
  DrawRect(X, Y, Sender^.Width, Sender^.Height, clWhite);
  PosY := 0;

  for I := 0 to (Sender^.Height div 20) - 1 do
  begin
    Index := I + ScrollOffset;
    if Index >= LineCount then Break;

   if I = SelectedIndex then
    begin
       DrawRect(X, Y + PosY, Sender^.Width, 20,clNavy); // vurgulu arka plan
       WriteStr(X + 2, Y + PosY+8, @Lines[I],clWhite);
      end
      else
       WriteStr(X + 2, Y + PosY+8, @Lines[I], clBlack);  // her satýrý çiz
       
    Inc(PosY, 20);
  end;
end;



procedure TListBox.AddString(Str: PChar);
begin
  //StrCat(Lines,Str);
  //StrCat(Lines,#13);
   if LineCount < LINE_COUNT then
  begin
    StrLCopy(@Lines[LineCount], Str, LINE_TEXT_COUNT);  // En fazla 63 karakter kopyala
    Lines[LineCount][LINE_TEXT_COUNT] := #0;            // Güvenli sonlandýrma
    Inc(LineCount);
  end;
end;

procedure TListBox.MouseDown(Sender: PObject; X, Y: Integer; IsActive: Boolean);
var
  ClickedLine: Integer;
 // Text:ShortString;
begin
  ClickedLine := (Y - (Top + Parent^.Top)) div 20 + ScrollOffset;

  if (ClickedLine >= 0) and (ClickedLine < LineCount) then
    SelectedIndex := ClickedLine
  else
    SelectedIndex := -1;

 if Assigned(Sender^.OnEnter) and (SelectedIndex<>-1) then
 begin
   // StrCopy(@Text,Lines[SelectedIndex]);
    Sender^.OnEnter(Sender,@Lines[SelectedIndex]);
 end;
end;




// Terminal

function AddTerminal(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PTerminal;
var
  Current: PComponent;
begin
  // Bellek tahsis et
  Result := PTerminal(MemAlloc(SizeOf(TTerminal)));
  if Result = nil then Exit;

  // Pencere özelliklerini ata
  Result^.Left := X;
  Result^.Top := Y;
  Result^.Width := W;
  Result^.Height := H;
  Result^.Color := Color;
  Result^.Visible:=True;
  Move(Caption[0],Result^.Caption[0],StrLen(Caption));

  Result^.OnPaint:=Result.Paint;
  Result^.OnKeyDown:=Result.KeyDown;
  Result^.Resize(H-8);

  Move(Caption,Result^.Text,StrLen(Caption));
  FillChar(Result^.Text,SizeOf(Result^.Text),#0);

  move('Terminal V0.1',Result^.Text[0,0],13);
  Result^.CursorX:=0;
  Result^.CursorY:=1;
  Result^.ObjectSize:=SizeOf(TTerminal);
  Result^.Enabled:=True;
  if parent^.Child = nil then
  begin
    parent^.Child := Result;
  end
  else
  begin
    Current := parent^.Child;
    while Current^.next <> nil do
      Current := Current^.next;
    Current^.next := Result;
    Result^.Previous := Current;
  end;

  // Parent ile oranlarýný hesapla
  Result^.LeftRatio := Result^.Left / Parent^.Width;
  Result^.TopRatio := Result^.Top / Parent^.Height;
  Result^.WidthRatio := Result^.Width / Parent^.Width;
  Result^.HeightRatio := Result^.Height / Parent^.Height;
end;



procedure TTerminal.Paint(Sender:PObject; X, Y: Integer);
var
  I, J: Integer;
begin
  inherited;
  DrawRect(X-1, Y-1, Sender^.Width+2, Sender^.Height+2, clGray);
  DrawRect(X, Y, Sender^.Width, Sender^.Height, clBlack);
  J := 0;
  for I := 0 to TEXT_HEIGHT - 1 do
  begin
    if Text[I][0] <> #0 then
    begin
      WriteStr(X, Y + J, 'Root@>', clLime); // Her satýrýn baþýna "Root@>" ekleniyor
      WriteStr(X + 50, Y + J, PChar(@Text[I][0]), clWhite);
      Inc(J, 9);
    end;
  end;
end;

procedure TTerminal.ClearScreen;
begin
  FillChar(Text, SizeOf(Text), #0);
  CursorX := 0;
  CursorY := 0;
end;


procedure TTerminal.ScrollUp;
var
  I: Integer;
begin
  for I := 0 to TextHeight - 2 do  // Son satýrý korumak için "-2" yaptýk
    Move(Text[I + 1, 0], Text[I, 0], TEXT_WIDTH);

  // Son satýrý temizle
  FillChar(Text[TextHeight - 1, 0], TEXT_WIDTH, #0);
end;



procedure TTerminal.PrintChar(X, Y: Integer; C: Char);
begin
  if (X >= 0) and (X < TEXT_WIDTH) and (Y >= 0) and (Y < TEXT_HEIGHT) then
    Text[Y, X] := C;
end;


procedure TTerminal.PrintStr(X, Y: Integer; Str: PChar);
var
  I: Integer;
begin

  I := 0;
  while (Str[I] <> #0) and (X + I < TEXT_WIDTH) do
  begin
    PrintChar(X + I, Y, Str[I]);  // Her karakteri sýrayla ekle
    Inc(I);
  end;


end;



procedure TTerminal.Resize(NewHeight: Integer);
begin
  TextHeight := NewHeight div 8;  // 8 piksel karakter yüksekliði varsayýlýyor

  if TextHeight > TEXT_HEIGHT then
    TextHeight := TEXT_HEIGHT  // Maksimum sýnýr
  else if TextHeight < 1 then
    TextHeight := 1;  // Minimum sýnýr
end;




procedure TTerminal.KeyDown(Sender:PObject; Key: Char);
begin
  if Key = #0 then Exit;

  case Key of
    #13: // ENTER
    begin
      if StrComp(UpCase(PChar(@Text[CursorY, 0])), 'EXIT') = 0 then
      begin
        ClearScreen;
        CursorY := 0;
        CursorX := 0;
      end
      else
      if StrComp(UpCase(PChar(@Text[CursorY, 0])), 'CLS') = 0 then
      begin
        ClearScreen;
        CursorY := 0;
        CursorX := 0;
      end
      else if StrComp(UpCase(PChar(@Text[CursorY, 0])), 'HELP') = 0 then
      begin
        Inc(CursorY);
        CursorX := 0;
        PrintStr(0,CursorY,'Available Commands: CLS, HELP, DIR, LS');
        Inc(CursorY);
      end
      else
      begin
        // Önce Unknown Command yazýyoruz
        Inc(CursorY);
        PrintStr(0,CursorY,'Unknown Command!'#0);
        
        Inc(CursorY);  // Yeni satýra geç
        
        // Eðer taþma olursa kaydýrma yap ve en alt satýra geç
        if CursorY >= TextHeight then
        begin
           ClearScreen;
        CursorY := 0;
        CursorX := 0;
         // ScrollUp;
         // CursorY := TextHeight - 1;  // Ýmleci en alta koy
        end;
      end;
      
      CursorX := 0;  // Satýr baþýna dön
    end;

    #8: // BACKSPACE
    begin
      if CursorX > 0 then
      begin
        Dec(CursorX);
        PrintChar(CursorX, CursorY,#0);
      end;
    end

    else // Normal karakter giriþi
    begin
      if CursorX < TEXT_WIDTH - 1 then
      begin
        PrintChar(CursorX, CursorY,Key);
        Inc(CursorX);
      end;
    end;
  end;
end;


procedure TTerminal.MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin
  // inherited ;

end;


//TStatusBar

function AddStatusBar(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PStatusBar;
var
  Current: PComponent;
begin
  // Bellek tahsis et
  Result := PStatusBar(MemAlloc(SizeOf(TStatusBar)));
  if Result = nil then Exit;

  // Pencere özelliklerini ata
  Result^.Left :=5;
  Result^.Top := Parent^.Height-30;
  Result^.Width := Parent^.Width-10;
  Result^.Height := 30;
  Result^.Color := Color;
  Result^.Visible:=True;
   Move(Caption[0],Result^.Caption[0],StrLen(Caption));
  Result^.ObjectSize:=SizeOf(TStatusBar);
  Result^.Enabled:=True;
  Result^.OnPaint:=Result.Paint;

 if parent^.Child = nil then
  begin
    parent^.Child := Result;
  end
  else
  begin
    Current := parent^.Child;
    while Current^.next <> nil do
      Current := Current^.next;
    Current^.next := Result;
    Result^.Previous := Current;
  end;

  // Parent ile oranlarýný hesapla
  Result^.LeftRatio := Result^.Left / Parent^.Width;
  Result^.TopRatio := Result^.Top / Parent^.Height;
  Result^.WidthRatio := Result^.Width / Parent^.Width;
  Result^.HeightRatio := Result^.Height / Parent^.Height;
end;





procedure TStatusBar.Paint(Sender:PObject;X, Y: Integer);
begin
   inherited;
    DrawRect(X-1, Y-1, Sender^.Width+2, Sender^.Height+2, clGray);
    DrawGradient(X, Y, Sender^.Width, Sender^.Height, clGray, clSilver, 128);
    DrawCenterText(X, Y, Sender^.Width, Sender^.Height,Caption,clBlack);
end;


procedure TStatusBar.MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
begin
 //  inherited ;

end;



//Header-----------------------------------------------------------------------

function AddHeader(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PHeader;
var
  Current: PComponent;
begin
  // Bellek tahsis et
  Result := PHeader(MemAlloc(SizeOf(THeader)));
  if Result = nil then Exit;

  // Pencere özelliklerini ata
  Result^.Left := 5;
  Result^.Top := 5;
  Result^.Width := Parent^.Width-10;
  Result^.Height := 40;
  Result^.Color := Color;
  Result^.Visible:=True;
   Move(Caption[0],Result^.Caption[0],StrLen(Caption));
  Result^.ObjectSize:=SizeOf(THeader);
  Result^.OnPaint:=Result.Paint;
  Result^.Enabled:=True;
  Result^.IsFloating:=False;

  if parent^.Child = nil then
  begin
    parent^.Child := Result;
  end
  else
  begin
    Current := parent^.Child;
    while Current^.next <> nil do
      Current := Current^.next;
    Current^.next := Result;
    Result^.Previous := Current;
  end;

  // Parent ile oranlarýný hesapla
  Result^.LeftRatio := Result^.Left / Parent^.Width;
  Result^.TopRatio := Result^.Top / Parent^.Height;
  Result^.WidthRatio := Result^.Width / Parent^.Width;
  Result^.HeightRatio := Result^.Height / Parent^.Height;
end;




procedure THeader.Paint(Sender:PObject; X, Y: Integer);
begin
   inherited;
    //DrawRect(X-1, Y-1, Sender^.Width+2, Sender^.Height+2, clGray);
    DrawGradient(X-5, Y-5, Sender^.Width+10, Sender^.Height, clBtnFace, clSilver, 225);
   // DrawCenterText(X, Y, Sender^.Width, Sender^.Height,Caption,clBlack);
    WriteStr(X+5, Y+15, Caption,clBlack);
end;

procedure THeader.MouseDown(Sender:PObject;X, Y: Integer; IsActive: Boolean);
begin
 //  inherited ;

end;



//ProgressBar

function AddProgressBar(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PProgressBar;
var
  Current: PComponent;
begin
  // Bellek tahsis et
  Result := PProgressBar(MemAlloc(SizeOf(TProgressBar)));
  if Result = nil then Exit;

  // Pencere özelliklerini ata
  Result^.Left := X;
  Result^.Top := Y;
  Result^.Width := W;
  Result^.Height := H;
  Result^.Color := Color;
  Result^.Visible:=True;
   Move(Caption[0],Result^.Caption[0],StrLen(Caption));
  Result^.ObjectSize:=SizeOf(TProgressBar);
  Result^.OnPaint:=Result.Paint;
  Result^.Position:=50;
  Result^.StartColor:=clRed;
  Result^.EndColor:=clGreen;
  Result^.Alpha:=128;
  Result^.Enabled:=True;
    if W >= H then
  begin
    // Yatay ScrollBar
    Result^.IsVertical := False;

  end
  else
  begin
    // Dikey ScrollBar
    Result^.IsVertical := True;
   
  end;


  if parent^.Child = nil then
  begin
    parent^.Child := Result;
  end
  else
  begin
    Current := parent^.Child;
    while Current^.next <> nil do
      Current := Current^.next;
    Current^.next := Result;
    Result^.Previous := Current;
  end;

  // Parent ile oranlarýný hesapla
  Result^.LeftRatio := Result^.Left / Parent^.Width;
  Result^.TopRatio := Result^.Top / Parent^.Height;
  Result^.WidthRatio := Result^.Width / Parent^.Width;
  Result^.HeightRatio := Result^.Height / Parent^.Height;
end;





procedure TProgressBar.Paint(Sender:PObject;X, Y: Integer);
var
   BarWidth: Integer;
   Str:array[0..11] of Char;
begin
   inherited;

   if not IsVertical then
    begin
     BarWidth := (Position * Sender^.Width) div 100;
     if BarWidth > Sender^.Width then BarWidth := Sender^.Width; // Max sýnýrý
     if BarWidth < 0 then BarWidth := 0; // Min sýnýrý
    end
    else
    begin

      BarWidth := (Position * Sender^.Height) div 100;
     if BarWidth > Sender^.Height then BarWidth := Sender^.Height; // Max sýnýrý
     if BarWidth < 0 then BarWidth := 0; // Min sýnýrý

    end;

    DrawRect(X-1,Y-1, Sender^.Width+2, Sender^.Height+2, clBlack);
    DrawRect(X,Y, Sender^.Width, Sender^.Height, clWhite);
    FillChar(Str, SizeOf(Str), #0);
    StrCat(Str,PChar(IntToStr(Position)));
    StrCat(Str,'/100');
    if not IsVertical then
    begin
      DrawGradient(X, Y,BarWidth, Sender^.Height,StartColor,EndColor, 128,True);
      DrawCenterText(X, Y, Sender^.Width, Sender^.Height,@str,clBlack);
    end
    else
    begin
       DrawGradient(X, Y + Sender^.Height - BarWidth, Sender^.Width, BarWidth, StartColor, EndColor, 128, False);
      //DrawCenterText(X, Y, Sender^.Width, Sender^.Height,@STR,clBlack);
    end;
end;


//ScrollBar


function AddScrollBar(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor;AVertical:Boolean=False): PScrollBar;
var
  Current: PComponent;
begin
  // Bellek tahsis et
  Result := PScrollBar(MemAlloc(SizeOf(TScrollBar)));
  if Result = nil then Exit;
  Result^.Parent:=Parent;
  // Pencere özelliklerini ata
  Result^.Left := X;
  Result^.Top := Y;
  Result^.Width := W;
  Result^.Height := H;
  Result^.Color := Color;
  Result^.Visible:=True;
  Move(Caption[0],Result^.Caption[0],StrLen(Caption));
  Result^.ObjectSize:=SizeOf(TScrollBar);
  Result^.OnPaint:=Result.Paint;
  Result^.Position:=50;
  Result^.OnPaint :=Result^.Paint;
  Result^.IsMove:=False;
  Result^.Enabled:=True;
 // Result^.IsVertical:=AVertical;

   if W >= H then
  begin
    // Yatay ScrollBar
    Result^.IsVertical := False;
    Result^.Rect1.Left := Result^.Position;
    Result^.Rect1.Top := 0;
    Result^.Rect1.Width := 30;
    Result^.Rect1.Height := H;
  end
  else
  begin
    // Dikey ScrollBar
    Result^.IsVertical := True;
    Result^.Rect1.Left := 0;
    Result^.Rect1.Top := Result^.Position;
    Result^.Rect1.Width := W;
    Result^.Rect1.Height := 30;
  end;


 { if Result^.IsVertical then
  begin
     Result^.Rect1.Left:=0;
     Result^.Rect1.Top:=Result^.Position;
     Result^.Rect1.Width:=30;
     Result^.Rect1.Height:=30;
  end
  else
  begin
     Result^.Rect1.Left:=Result^.Position;
     Result^.Rect1.Top:=0;
     Result^.Rect1.Width:=30;
     Result^.Rect1.Height:=30;
  end; }
  Result^.OnMouseDown :=Result^.MouseDown;
  Result^.OnMouseMove:=Result^.MouseMove;
  Result^.OnMouseUp:=Result^.MouseUp;


  if parent^.Child = nil then
  begin
    parent^.Child := Result;
  end
  else
  begin
    Current := parent^.Child;
    while Current^.next <> nil do
      Current := Current^.next;
    Current^.next := Result;
    Result^.Previous := Current;
  end;

  // Parent ile oranlarýný hesapla
  Result^.LeftRatio := Result^.Left / Parent^.Width;
  Result^.TopRatio := Result^.Top / Parent^.Height;
  Result^.WidthRatio := Result^.Width / Parent^.Width;
  Result^.HeightRatio := Result^.Height / Parent^.Height;
end;





procedure TScrollBar.MouseDown(Sender:PObject;X, Y: Integer; IsActive: Boolean);
begin
  if PtInRect(Bounds(Parent^.Left+Left+Rect1.Left,Parent^.Top+Top+Rect1.Top ,Rect1.Width,Rect1.Height), X, Y) then
  begin
    IsMove:=True;
    MouseOffsetX := X - ( Rect1.Left);   //
    MouseOffsetY := Y - (Rect1.Top); //
  end;
end;

procedure TScrollBar.MouseMove(Sender:PObject; X, Y: Integer; IsActive: Boolean);
var
  BarWidth, MaxMove: Integer;
begin
  if IsMove then
  begin
    if not IsVertical then
    begin
        // Hareket edebileceði maksimum alaný hesapla
      MaxMove := Width - Rect1.Width;

      // Button1 sol konumunu güncelle
      Rect1.Left := X - MouseOffsetX;

      // Sýnýrlarý kontrol et (min 0, max MaxMove)
      if Rect1.Left < 0 then
         Rect1.Left := 0;
      if Rect1.Left+Rect1.Width > Width then
         Rect1.Left := Width-Rect1.Width;

        // Position'u %0 - %100 arasýnda hesapla
      Position := ((Rect1.Left ) * 100) div MaxMove;
   end
   else
   begin
        // Dikey hareket için benzer hesaplama
         // Hareket edebileceði maksimum alaný hesapla
        MaxMove := Height - Rect1.Height;

        // Button1 sol konumunu güncelle
        Rect1.Top := Y - MouseOffsetY;

        // Sýnýrlarý kontrol et (min 0, max MaxMove)
        if Rect1.Top < 0 then
          Rect1.Top := 0;
        if Rect1.Top+Rect1.Height > Height then
          Rect1.Top := Height-Rect1.Height;

        // Position'u %0 - %100 arasýnda hesapla
        Position := ((Rect1.Top ) * 100) div MaxMove;
        Position := 100-Position;
      end;

      // Kullanýcý olayýný çaðýr (isteðe baðlý)
      if Assigned(OnScrollBarScroll) then
        OnScrollBarScroll(Sender, Position);

  end;
end;


procedure TScrollBar.MouseUp(Sender:PObject;X, Y: Integer; IsActive: Boolean);
begin
   IsMove:=False;
end;


procedure TScrollBar.Paint(Sender:PObject;X, Y: Integer);
begin
   inherited;
   DrawRect(X-1,Y-1, Sender^.Width+2, Sender^.Height+2, clGray);
   DrawGradient(X,Y,  Sender^.Width, Sender^.Height, clGray, clSilver, 128,True);
   DrawRect(X+Rect1.Left,Y+Rect1.Top, Rect1.Width, Rect1.Height,clGray);
  //DrawCenterText(X, Y, Form^.Width, Form^.Height,Caption,clBlack);
end;


//LABEL

function AddLabel(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PLabel;
var
  Current: PComponent;
begin
  // Bellek tahsis et
  Result := PLabel(MemAlloc(SizeOf(TLabel)));
  if Result = nil then Exit;

  // Pencere özelliklerini ata
  Result^.Left := X;
  Result^.Top := Y;
  Result^.Width := W;
  Result^.Height := H;
  Result^.Color := Color;
  Result^.Visible:=True;
  Move(Caption[0],Result^.Caption[0],StrLen(Caption));
  Result^.ObjectSize:=SizeOf(TLabel);
  Result^.OnPaint:=Result.Paint;
  Result^.Enabled:=True;
  if parent^.Child = nil then
  begin
    parent^.Child := Result;
  end
  else
  begin
    Current := parent^.Child;
    while Current^.next <> nil do
      Current := Current^.next;
    Current^.next := Result;
    Result^.Previous := Current;
  end;

  // Parent ile oranlarýný hesapla
  Result^.LeftRatio := Result^.Left / Parent^.Width;
  Result^.TopRatio := Result^.Top / Parent^.Height;
  Result^.WidthRatio := Result^.Width / Parent^.Width;
  Result^.HeightRatio := Result^.Height / Parent^.Height;
end;


procedure TLabel.Paint(Sender:PObject;X, Y: Integer);
begin
  WriteStr(X, Y,Caption,Color);
end;

//CheckBox


procedure TCheckBox.MouseDown(Sender:PObject;X, Y: Integer; IsActive: Boolean);
begin
 Checked:= not Checked;
end;

function AddCheckBox(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PCheckBox;
var
  Current: PComponent;
begin
  // Bellek tahsis et
  Result := PCheckBox(MemAlloc(SizeOf(TCheckBox)));
  if Result = nil then Exit;

  // Pencere  zelliklerini ata
  Result^.Left := X;
  Result^.Top := Y;
  Result^.Width := W;
  Result^.Height := H;
  Result^.Color := Color;
  Result^.Visible:=True;
  Move(Caption[0],Result^.Caption[0],StrLen(Caption));
  Result^.ObjectSize:=SizeOf(TCheckBox);
  Result^.OnPaint:=Result.Paint;
  Result^.Enabled:=True;
  Result^.OnMouseDown :=Result^.MouseDown;
  Result^.Checked:=False;
  if parent^.Child = nil then
  begin
    parent^.Child := Result;
  end
  else
  begin
    Current := parent^.Child;
    while Current^.next <> nil do
      Current := Current^.next;
    Current^.next := Result;
    Result^.Previous := Current;
  end;

  // Parent ile oranlar n  hesapla
  Result^.LeftRatio := Result^.Left / Parent^.Width;
  Result^.TopRatio := Result^.Top / Parent^.Height;
  Result^.WidthRatio := Result^.Width / Parent^.Width;
  Result^.HeightRatio := Result^.Height / Parent^.Height;
end;


procedure TCheckBox.Paint(Sender:PObject;X, Y: Integer);
begin
  DrawRect(X-1, Y-1 , Width+2, Height+2, clGray);
  DrawRect(X, Y , Width, Height,clSilver );
  DrawRect(X+2, Y+2 , 15, 15, clWhite);
  DrawCenterText(X, Y, Width, Height,Caption,clBlack);
  if Checked then
     WriteChar(X+5, Y+5,'X',clBlack);
end;



//ComboBox



procedure TComboBox.AddString(Str: PChar);
begin
  if LineCount < LINE_COUNT then
  begin
    StrLCopy(@Lines[LineCount], Str, LINE_TEXT_COUNT);  // En fazla 63 karakter kopyala
    Lines[LineCount][LINE_TEXT_COUNT] := #0;            // G venli sonland rma
    Inc(LineCount);
  end;
end;

procedure TComboBox.MouseDown(Sender: PObject; X, Y: Integer; IsActive: Boolean);
var
  ClickedLine: Integer;
begin
  if PtInRect(Bounds(Parent^.Left + Left + Width - 30, Parent^.Top + Top, 28, 26), X, Y) then
  begin
    Checked := not Checked;
    
  end
  else
  begin
    ClickedLine := (Y - (40 + Top + Parent^.Top)) div 20;

    if (ClickedLine >= 0) and (ClickedLine < LineCount) then
    begin
      SelectedIndex := ClickedLine;

      // Bu sat rla caption'  g ncelle:
      StrCopy(Caption, Lines[SelectedIndex]);

      Checked := False;

      if Assigned(OnEnter) then
        OnEnter(Sender, Lines[SelectedIndex]);
    end
    else
    begin
      SelectedIndex := -1;
    end;
  end;
end;


procedure TComboBox.MouseMove(Sender: PObject; X, Y: Integer; IsActive: Boolean);
var
  ClickedLine: Integer;
begin

    ClickedLine := (Y - (40 + Top + Parent^.Top)) div 20;

    if (ClickedLine >= 0) and (ClickedLine < LineCount) then
    begin
      SelectedIndex := ClickedLine;
    end
    else
    begin
      SelectedIndex := -1;
    end;

end;


procedure TComboBox.Paint(Sender: PObject; X, Y: Integer);
var
  I, PosY, Index: Integer;
begin

  if Checked then
  begin
     Height:=LineCount*10+80;

     DrawRect(X-1, Y-1, Sender^.Width+2, Sender^.Height+2, clGray);


     DrawRect(X, Y, Sender^.Width, Height+20, clWhite);
    // DrawRect(X, Y, Sender^.Width, 30, clCream);


     DrawRect(X+Width-30, Y+2 , 28, 26, clGray);

      WriteLine(x,Y+30,X+Width,Y+30,clBlack);

     DrawCenterText(X+Width-30,Y+2,28,26 , 'X',clBlack);
     DrawCenterText(X,Y,Width,30,Caption,clBlack);

     



     PosY := 40;

     for I := 0 to (Height div 20) - 1 do
     begin
        Index := I + ScrollOffset;
        if Index >= LineCount then Break;


      if I = SelectedIndex then
      begin
       DrawRect(X, Y + PosY, Sender^.Width, 20, clNavy); // vurgulu arka plan
       WriteStr(X + 2, Y + PosY+8, @Lines[I],clWhite);
      end
      else
        WriteStr(X + 2, Y + PosY+8, @Lines[I], clBlack);  // her sat r   iz

        Inc(PosY, 20);
     end;

  end
  else 
  begin
     Height:=30;
     DrawRect(X-1, Y-1, Sender^.Width+2, Sender^.Height+2, clGray);
     DrawRect(X, Y, Sender^.Width, Sender^.Height, clWhite);
     DrawRect(X+Width-30, Y+2 , 28, 26, clGray);
     DrawCenterText(X+Width-30,Y+2,28,26 , 'V',clBlack);
    // WriteChar(X+Width-30,Y+2,'V',clBlack);
     DrawCenterText(X,Y,Width,30,Caption,clBlack);


  end;



end;

function AddComboBox(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PComboBox;
var
  Current: PComponent;
begin
  // Bellek tahsis et
 
  Result := PComboBox(MemAlloc(SizeOf(TComboBox)));
  if Result = nil then Exit;

  // Pencere  zelliklerini ata
  Result^.Left := X;
  Result^.Top := Y;
  Result^.Width := W;
  Result^.Height := H;
  Result^.Color := Color;
  Result^.Visible:=True;
  Result^.Parent:=Parent;
  Move(Caption[0],Result^.Caption[0],StrLen(Caption));
  Result^.ObjectSize:=SizeOf(TComboBox);
  Result^.OnPaint:=Result.Paint;
  Result^.Enabled:=True;
  Result^.OnMouseDown :=Result.MouseDown;
  Result^.OnMouseMove :=Result.MouseMove;
  Result^.Checked:=False;
  Result^.SelectedIndex:=-1;
  Result^.LineCount:=0;
  Result^.ScrollOffset:=0;
  Result^.IsFloating:= True;
  //Result^.Text:='ComboBox';
 // FillChar(Result^.Lines,SizeOf(Result^.Lines),#0);
  if parent^.Child = nil then
  begin
    parent^.Child := Result;
  end
  else
  begin
    Current := parent^.Child;
    while Current^.next <> nil do
      Current := Current^.next;
    Current^.next := Result;
    Result^.Previous := Current;
  end;

  // Parent ile oranlar n  hesapla
  Result^.LeftRatio := Result^.Left / Parent^.Width;
  Result^.TopRatio := Result^.Top / Parent^.Height;
  Result^.WidthRatio := Result^.Width / Parent^.Width;
  Result^.HeightRatio := Result^.Height / Parent^.Height;
end;




//TPopupMenu



function AddPopupMenu(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PPopupMenu;
var
  Current: PComponent;
begin
  Result:= PPopupMenu( MemAlloc(SizeOf(TPopupMenu)));
  if Result = nil then Exit;

  // Pencere özelliklerini ata
  Result^.Left := X;
  Result^.Top := Y;
  Result^.Width := W;
  Result^.Height :=H;// H;
  Result^.Color := Color;
  Result^.Parent:=Parent;
  Result^.Visible:=True;
  Result^.FVisible:=False;
  Result^.SelectedIndex:=-1;
  Result^.ItemCount:=0;
  Result^.IsFloating:= True;
  Move(Caption[0],Result^.Caption[0],StrLen(Caption));
  Result^.ObjectSize:=SizeOf(TPopupMenu);
  Result^.OnPaint:=Result^.Paint;
  Result^.Enabled:=True;
  Result^.OnMouseDown :=Result^.MouseDown;
  Result^.OnMouseMove :=Result^.MouseMove;
  Result^.OnMouseLeave:=Result^.MouseLeave;
  if parent^.Child = nil then
  begin
    parent^.Child := Result;
  end
  else
  begin
    Current := parent^.Child;
    while Current^.next <> nil do
      Current := Current^.next;
    Current^.next := Result;
    Result^.Previous := Current;
  end;

  // Parent ile oranlarýný hesapla
  Result^.LeftRatio := Result^.Left / Parent^.Width;
  Result^.TopRatio := Result^.Top / Parent^.Height;
  Result^.WidthRatio := Result^.Width / Parent^.Width;
  Result^.HeightRatio := Result^.Height / Parent^.Height;
end;


procedure TPopupMenu.AddItem(const AText: PChar);
begin
  if ItemCount < Length(Items) then
  begin
    StrLCopy(Items[ItemCount], AText, 63);
    Inc(ItemCount);
  end;
end;

procedure TPopupMenu.Clear;
begin
  ItemCount := 0;
  SelectedIndex := -1;
end;


procedure TPopupMenu.Show(X, Y: Integer);
begin
  Left := X;
  Top := Y;
  Height:=ItemCount*20;
  FVisible := True;
end;

procedure TPopupMenu.Hide;
begin
  Width:=100;
  Height:=0;
  FVisible := False;
end;


procedure TPopupMenu.Paint(Sender: PObject; X, Y: Integer);
var
  i: Integer;
begin
  if not FVisible then Exit;

  for i := 0 to ItemCount - 1 do
  begin
    if i = SelectedIndex then
    begin
      DrawRect(X, Y + i * 20, Width, 20, clNavy);
      WriteStr(X + 4, Y + i * 20 + 4, Items[i], clWhite,1);
    end
    else
    begin
     // DrawRect(X, Y + i * 20, Width, 20, clDkGray);

       DrawGradient(X, Y + i * 20, Width, 20, clGray, clSilver, 128, True);

    WriteStr(X + 4, Y + i * 20 + 4, Items[i], clBlack,1);
    end;
  end;
end;


procedure TPopupMenu.MouseMove(Sender: PObject; X, Y: Integer; IsActive: Boolean);
var
  LocalX, LocalY, Index: Integer;
begin
  if not FVisible then Exit;

  LocalX := X - (Left + Parent^.Left);
  LocalY := Y - (Top + Parent^.Top);

  Index := LocalY div 20;
  if (Index >= 0) and (Index < ItemCount) then
    SelectedIndex := Index
  else
    SelectedIndex := -1;
end;


procedure TPopupMenu.MouseDown(Sender: PObject; X, Y: Integer; IsActive: Boolean);
begin
  if SelectedIndex >= 0 then
  begin
     if Assigned(OnEnter) then
       OnEnter(@Self,Items[SelectedIndex]);
    Hide;
  end;
end;

procedure TPopupMenu.MouseLeave(Sender:PObject; X, Y: Integer);
begin
 // Hide;
end;




procedure TMainMenu.AddMainMenu(const Args: array of PChar);
var
 I:Integer;
begin
  For I:=0 to High(Args) do
  begin
    if ItemCount < Length(Items) then
    begin
      StrLCopy(Items[ItemCount].Caption, Args[I], 63);
      Items[ItemCount].SubItemCount := 0;
      Inc(ItemCount);
    end;
  end;
end;


procedure TMainMenu.AddSubMenu(MainIndex: Integer; const Args: array of PChar);
var
  SubCount: Integer;
  I:Integer;
begin
  For I:=0 to High(Args) do
  begin
   if (MainIndex >= 0) and (MainIndex < ItemCount) then
   begin
    SubCount := Items[MainIndex].SubItemCount;
    if SubCount < Length(Items[MainIndex].SubItems) then
    begin
      StrLCopy(Items[MainIndex].SubItems[SubCount], Args[I], 63);
      Inc(Items[MainIndex].SubItemCount);
    end;
   end;
  end;
end;


procedure TMainMenu.Paint(Sender: PObject; X, Y: Integer);
var
  I, PosX, W: Integer;
begin

  DrawRect(X-1, Y-1, Sender^.Width+2, Sender^.Height+2, clGray);
  DrawGradient(X, Y, Sender^.Width, Sender^.Height, clGray, clSilver, 64, True);

  PosX := X + 10;
  for I := 0 to ItemCount - 1 do
  begin
    W := StrLen(Items[I].Caption) * 8 + 10;
    if I = SelectedIndex then
    begin
      DrawRect(PosX - 4, Y + 5, W + 5, 20, clNavy);
      WriteStr(PosX, Y + 8, Items[I].Caption, clWhite,1);
    end
    else
      WriteStr(PosX, Y + 8, Items[I].Caption, clBlack,1);


    Inc(PosX, W + 10);
  end;
end;

procedure TMainMenu.MouseLeave(Sender:PObject; X, Y: Integer);
begin
 PopupMenu.Hide;
end;


procedure TMainMenu.MouseMove(Sender: PObject; X, Y: Integer; IsActive: Boolean);
var
  I,J ,PosX, W, LocalX, LocalY: Integer;
begin
  LocalX := X - (Left + Parent^.Left);
  LocalY := Y - (Top + Parent^.Top);
  PosX := 10;
  SelectedIndex := -1;

  for I := 0 to ItemCount - 1 do
  begin
    W := StrLen(Items[I].Caption) * 8 + 10;
    if (LocalX >= PosX) and (LocalX <= PosX + W) and (LocalY >= 8) and (LocalY <= 24) then
    begin
      SelectedIndex := I;
      if Assigned(PopupMenu) then
      begin
        PopupMenu^.Hide;
        PopupMenu^.Clear;

        for j := 0 to Items[I].SubItemCount - 1 do
          PopupMenu^.AddItem(Items[I].SubItems[j]);

        PopupMenu^.Show(PosX - 5, Top + Height);
        ActiveForm^.ActiveControl := PopupMenu;
      end;
      Break;
    end;
    Inc(PosX, W + 10);
  end;
end;





procedure TMainMenu.MouseDown(Sender: PObject; X, Y: Integer; IsActive: Boolean);
begin
  if SelectedIndex >= 0 then
  begin
    if Assigned(OnEnter) then
       OnEnter(@Self,Items[SelectedIndex].Caption);
  end;
end;




function AddMainMenu(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PMainMenu;
var
  Current: PComponent;
begin
  Result:= PMainMenu( MemAlloc(SizeOf(TMainMenu)));
  if Result = nil then Exit;

  // Pencere özelliklerini ata
  Result^.Left := 0;
  Result^.Top := Y;
  Result^.Width := W;
  Result^.Height := H;
  Result^.Color := clDkGray;//Color;
  Result^.Visible:=True;
  Result^.Parent:=Parent;
  Move(Caption[0],Result^.Caption[0],StrLen(Caption));
  Result^.ObjectSize:=SizeOf(TMainMenu);
  Result^.Enabled:=True;

  Result^.OnPaint:=Result^.Paint;
  Result^.OnMouseDown :=Result^.MouseDown;
  Result^.OnMouseMove:=Result^.MouseMove;
  Result^.OnMouseLeave:=Result^.MouseLeave;
 // Result^.OnMouseUp:=Result^.MouseUp;
  Result^.SelectedIndex:=-1;
  Result^.ItemCount:=0;


  

  if parent^.Child = nil then
  begin
    parent^.Child := Result;
  end
  else
  begin
    Current := parent^.Child;
    while Current^.next <> nil do
      Current := Current^.next;
    Current^.next := Result;
    Result^.Previous := Current;
  end;

  // Parent ile oranlarýný hesapla
  Result^.LeftRatio := Result^.Left / Parent^.Width;
  Result^.TopRatio := Result^.Top / Parent^.Height;
  Result^.WidthRatio := Result^.Width / Parent^.Width;
  Result^.HeightRatio := Result^.Height / Parent^.Height;

  Result^.PopupMenu:=AddPopupMenu(Parent,'PopupMenu',0,0,0,0,clRed);

end;








