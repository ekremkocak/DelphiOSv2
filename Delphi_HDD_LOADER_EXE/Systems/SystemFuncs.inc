const
  MAX_KERNEL_FUNCS = 128;

type
  PSystems=^TSystems;
  TSystems = record
    IntToStr : function(Value: Integer): PChar;
    StrToInt : function(str: PChar): Integer;
    ShowMessage: procedure(Msg: PChar);
    FillChar  :procedure(var Dest; count: Integer; Value: Char);
    Move : procedure(const Source; var Dest; count: Integer);
    CompareMem : function(P1, P2: Pointer; Length: Integer): Boolean;
    StrComp : function(const Str1, Str2: PChar): Integer;
    StrLen : function(Str: PChar): cardinal;
    StrCpy : procedure(Dest, Src: PChar);
    StrCopy : function(Dest: PChar; const Source: PChar): PChar;
    StrLCopy : function(Dest: PChar; const Source: PChar; MaxLen: Cardinal): PChar; 
    StrCat : function(Dest: PChar; const Source: PChar): PChar;
    GetTickCount: function: LongWord; 
    Rand :function (MaxRand: Integer): Integer;
    RandRange : function(MinRand, MaxRand: Integer): Integer;

    AddForm : function(Caption:PChar;Width:Integer=FORM_WIDTH;Height :Integer= FORM_HEIGHT;Color:TColor =clBtnFace ;Buttons: TFormButtons = [fbClose];BorderStyle:TBorderStyle=bsWindow): PForm;
    AddButton :function(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PButton;
    AddPaintBox : function(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PPaintBox;
    AddEdit : function(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PEdit;
    AddValEdit : function(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PValEdit;
    AddMemo : function(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PMemo;
    AddListBox : function(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PListBox;
    AddTerminal : function(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PTerminal;
    AddStatusBar : function(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PStatusBar;
    AddHeader : function(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PHeader;
    AddProgressBar : function(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PProgressBar;
    AddScrollBar : function(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor;AVertical:Boolean=False): PScrollBar;
    AddLabel : function(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PLabel;
    AddCheckBox : function(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PCheckBox;
    AddComboBox : function(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PComboBox;
    AddPopupMenu : function(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PPopupMenu;
    AddMainMenu : function(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PMainMenu;
  end;


type
  TKernelFunc = function(Regs: TRegisters): Integer; stdcall;
  TFuncEntry = record
    ID: Integer;
    Proc: TKernelFunc;
  end;

var
  FuncTable: array[0..MAX_KERNEL_FUNCS - 1] of TFuncEntry;
  FuncCount: Integer = 0;


procedure RegisterKernelFunc(ID: Integer; Func: TKernelFunc);
begin
  if FuncCount < MAX_KERNEL_FUNCS then
  begin
    FuncTable[FuncCount].ID := ID;
    FuncTable[FuncCount].Proc := Func;
    Inc(FuncCount);
  end;
end;


function CallKernelFunc(ID: Integer; Regs: TRegisters): Integer;
var
  i: Integer;
begin
  for i := 0 to FuncCount - 1 do
    if FuncTable[i].ID = ID then
    begin
      Result := FuncTable[i].Proc(Regs);
      Exit;
    end;
  Result := -1; // Hata: Fonksiyon bulunamadý
end;


procedure SyscallHandler80(var Regs: TRegisters);
begin
  case Regs.EAX of
    1000..1999: // 1000 aralýðý fonksiyon çaðrýlarý için
     CallKernelFunc(Regs.EAX,Regs);
  end;
end;





procedure ShowMessage(Msg: PChar);
begin
  Messages.ShowMessage(Msg);
end;




function Sys_FunctionCall(Regs: TRegisters): Integer; stdcall;
var
  Systems: PSystems;
begin
    Systems := PSystems(Regs.EDX);
    Systems.IntToStr := @IntToStr;
    Systems.StrToInt:=@StrToInt;
    Systems.ShowMessage := @ShowMessage;
    Systems.FillChar := @FillChar;
    Systems.Move := @Move;
    Systems.CompareMem := @CompareMem;
    Systems.StrComp := @StrComp;
    Systems.StrLen := @StrLen;
    Systems.StrCpy := @StrCpy;
    Systems.StrCopy := @StrCopy;
    Systems.StrLCopy:=@StrLCopy;
    Systems.StrCat := @StrCat;
    Systems.GetTickCount:= @GetTickCount;
    Systems.Rand:=@Rand;
    Systems.RandRange:=@RandRange;

    Systems.AddForm:=@AddForm;
    Systems.AddButton:=@AddButton;
    Systems.AddPaintBox:=@AddPaintBox ;
    Systems.AddEdit:=@AddEdit ;
    Systems.AddValEdit:=@AddValEdit ;
    Systems.AddMemo:=@AddMemo ;
    Systems.AddListBox:=@AddListBox ;
    Systems.AddTerminal:=@AddTerminal ;
    Systems.AddStatusBar:=@AddStatusBar ;
    Systems.AddHeader:=@AddHeader ;
    Systems.AddProgressBar:=@AddProgressBar ;
    Systems.AddScrollBar:=@AddScrollBar ;
    Systems.AddLabel:=@AddLabel ;
    Systems.AddCheckBox:=@AddCheckBox ;
    Systems.AddComboBox:=@AddComboBox ;
    Systems.AddPopupMenu:=@AddPopupMenu ;
    Systems.AddMainMenu:=@AddMainMenu ;
end;

procedure InitKernelFunctions;
begin
 // RegisterKernelFunc(1100, @Sys_AddForm);
 // RegisterKernelFunc(1300, @Sys_AddComponent);
 // RegisterKernelFunc(1003, @Sys_ShowMessage);
  RegisterKernelFunc(1400, @Sys_FunctionCall);
end;




