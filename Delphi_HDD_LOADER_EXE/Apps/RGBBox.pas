{ --------------------------------------------------------------------------------------------- ;
;               Delphi           ; Delphi v.7.0                                                  ;
; --------------------------------------------------------------------------------------------- ;
;               Compile with    ; DCC32 -Y -B SYSTEM.PAS                                        ;
;                               ; DCC32 -K0000 TEST.PAS                                       ;
; --------------------------------------------------------------------------------------------- }

Program PaintBox;

{$IMAGEBASE $00010000}

 type
   TApplication=object
   Private
      Form1:PForm;
      procedure Paint(Sender:PObject;X, Y: Integer);
      procedure FormMouseDown(Form:PObject;X, Y: Integer; IsActive: Boolean);
     // procedure RgbPaint();

    public




      procedure Init();
   end;

var
   Application:TApplication;
   I:Integer=0;


procedure TApplication.Paint(Sender:PObject;X, Y: Integer);
var
  frame: PByteArray;
  Backbuffer: PByteArray;
  PixelIndex, PosX,I,J: Integer;
  C:Integer;
begin

  
  for J := 50 to Form1.HEIGHT-20  do
  begin
    // **LongWord Adresini PByteArray olarak dönüþtür** Form^.Framebuffer    Form1.Framebuffer
    frame := PByteArray(Ptr(Form1^.FrameBuffer+ ((J + Y) * SCREEN_WIDTH +X) * SCREEN_DEPTH));

    for I := 10 to Form1.WIDTH - 10 do
    begin

      C:=Systems.RandRange(clBlack,clWhite);


      PixelIndex := I * SCREEN_DEPTH; // Piksel konumu

      // **24-bit renk kopyalama (RGB888)**
      frame[PixelIndex ]    := C and $FF;  // R
      frame[PixelIndex + 1] :=(C shr 8) and $FF;// G
      frame[PixelIndex + 2] := (C shr 16) and $FF;; // B
    end;
  end;


 //  WriteStr(X+10,Y+60,'EKREM KOCAK');

 


end;

procedure TApplication.FormMouseDown(Form:PObject;X, Y: Integer; IsActive: Boolean);
begin
 // t:=not t;
end;





procedure TApplication.Init();
begin
  Form1:=Systems.AddForm('RgbBox',FORM_WIDTH,FORM_HEIGHT,clBtnFace,[fbClose, fbMinimize, fbMaximize]);
  
  Form1^.OnPaint:=Paint;
 // Form1^.OnMouseDown:=BtnMouseDown;



end;





Begin
   Application.Init();
End.
