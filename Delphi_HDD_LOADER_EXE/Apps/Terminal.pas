{ --------------------------------------------------------------------------------------------- ;
;               Delphi           ; Delphi v.7.0                                                  ;
; --------------------------------------------------------------------------------------------- ;
;               Compile with    ; DCC32 -Y -B SYSTEM.PAS                                        ;
;                               ; DCC32 -K0000 TEST.PAS                                       ;
; --------------------------------------------------------------------------------------------- }

Program Terminal;

{$IMAGEBASE $00010000}

 type
   TApplication=object
   Private
      Form1:PForm;
      Terminal1:PTerminal;

    public




      procedure Init();
   end;

var
   Application:TApplication;
   I:Integer=0;







procedure TApplication.Init();
begin
  Form1:= Systems.AddForm('Terminal',FORM_WIDTH,FORM_HEIGHT,clBtnFace,[fbClose, fbMinimize, fbMaximize]);


 // Form1^.OnMouseDown:=BtnMouseDown;


  Terminal1:= Systems.AddTerminal(Form1,'Terminal1',10,50,620,400,clBlack);


end;





Begin
   Application.Init();
End.