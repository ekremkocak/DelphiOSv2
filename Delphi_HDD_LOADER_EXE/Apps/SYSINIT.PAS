Unit SysInit;

Interface

Var
  TlsIndex: Integer;
  TlsLast : Byte;
  PtrToNil: Pointer = Nil;
  Systems:TSystems;

{ ---------------------------------------------------------------------------- }
{ _InitExe                                                                     }
{ ---------------------------------------------------------------------------- }
 
procedure _InitExe();
function Function_Call():TSystems;


Implementation


function Function_Call():TSystems;
begin
    asm
    mov EAX, 1400
    mov EDX, offset Systems
    int $80
  end;
  Result:= Systems ;
end;

procedure _InitExe();
begin
   Systems:=Function_Call();
end;

End.
