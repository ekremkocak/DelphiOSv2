{ --------------------------------------------------------------------------------------------- ;
;               Delphi           ; Delphi v.7.0                                                  ;
; --------------------------------------------------------------------------------------------- ;
;               Compile with    ; DCC32 -Y -B SYSTEM.PAS                                        ;
;                               ; DCC32 -K0000 TEST.PAS                                       ;
; --------------------------------------------------------------------------------------------- }

Program Test;

{$IMAGEBASE $00010000}

 type
   TApplication=object
   Private
      Form1:PForm;
      MainMenu1:PMainMenu;
      Button1:PButton;
      Button2:PButton;
      Edit1:PEdit;
    public
      procedure FormMouseDown(Form:PObject;X, Y: Integer; IsActive: Boolean);
      procedure FormMouseMove(Form:PObject;X, Y: Integer; IsActive: Boolean);
      procedure FormMouseUp(Form:PObject;X, Y: Integer; IsActive: Boolean);
      procedure FormPaint(Sender:PObject;X, Y: Integer);
      procedure MouseDown(Form:PObject;X, Y: Integer; IsActive: Boolean);
      procedure BtnMouseDown(Form:PObject;X, Y: Integer; IsActive: Boolean);

      procedure Init();
   end;

var
   Application:TApplication;
   I:Integer=0;




procedure TApplication.FormMouseDown(Form:PObject;X, Y: Integer; IsActive: Boolean);
begin

end;


procedure TApplication.FormMouseMove(Form:PObject;X, Y: Integer; IsActive: Boolean);
begin

end;

procedure TApplication.FormMouseUp(Form:PObject;X, Y: Integer; IsActive: Boolean);
begin
  
end;

procedure TApplication.FormPaint(Sender:PObject;X, Y: Integer);
begin

end;



procedure TApplication.Init();
var
 P:Pointer;
begin
  Form1:= Systems.AddForm('Test',FORM_WIDTH,FORM_HEIGHT,clBtnFace,[fbClose, fbMinimize, fbMaximize]);
  Form1^.OnMouseDown:=BtnMouseDown;

   MainMenu1:=Systems.AddMainMenu(Form1,'MainMenu',0,40, FORM_WIDTH,30,clRed);
    MainMenu1.AddMainMenu(['File','Edit','Help']);

    MainMenu1.AddSubMenu(0,['New','Open','Save','Close']);
    MainMenu1.AddSubMenu(1,['Cut','Copy','Paste','Delete']);
    MainMenu1.AddSubMenu(2,['Help','Tools','About']);

  Button1:= Systems.AddButton(Form1,'Button1',100,200,100,30,clBlack);
  Button1^.OnMouseDown:=MouseDown;



  Button2:=Systems.AddButton(Form1,'Button2',250,200,100,30,clBlack);
  Button2^.OnMouseDown:=MouseDown;

  Edit1:= Systems.AddEdit(Form1,'Edit1',200,250,100,30,clWhite);

 
end;



procedure TApplication.MouseDown(Form:PObject;X, Y: Integer; IsActive: Boolean);
begin

  // form1^.color:=$FF00FF;

  Edit1^.SetText('ecoder');
end;




procedure TApplication.BtnMouseDown(Form:PObject;X, Y: Integer; IsActive: Boolean);
var
 i:integer;
begin
  // ShowMessage('Caption');
  form1^.color:=$FF0000;
  i:=Systems.StrLen('EKREM KOCAK');

  Systems.ShowMessage(Systems.IntToStr(I));

end;



Begin
   Application.Init();
End.
