library kernel;

{$IMAGEBASE $00010000}

Const
  Message : String[22] = 'Welcome to Delphi 7.0'+#0;
  Message1 : String[22] = 'Welcome to Delphi 8.0'+#0;


procedure Main();
begin
   asm
    LEA  ESI,Message
    MOV EAX, 106
    INT $80
  end;
end;



procedure Main1();
begin
   asm
    LEA  ESI,Message1
    MOV EAX, 106
    INT $80
  end;
end;



function Add(a, b: Integer): Integer; stdcall;
begin
  Result := a + b;
end;




exports
  Main,
  Main1,
  Add;



begin
end.