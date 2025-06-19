
const
 VK_ESC = 1;      { these are just some constants... }
      VK_Down   = 80;     { the most important keys in games }
      VK_Up     = 72;     { are the arrow keys, and the }
      VK_Left   = 75;     { control+alt keys... }
      VK_Right  = 77;
      VK_CTRL   = 29;
      VK_ALT    = 56;
      VK_RETURN = 28;
      VK_SPACE  = 57;
      VK_SHIFT  = 42;

  keyboard_map1:array[1..57] of Char = (
  #27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '=', '*', #08,
  #0, 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', #13, '0',
  'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\', ',', '0', '0',
  'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', ' ', #32, #10, ' ', ' ');

 keyboard_map: array[1..57] of Char = (
  #27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '=', '*', #08,
  #0, 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '[', ']', #13, '0',
  'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ';', '\', ',', '0', '0',
  'Z', 'X', 'C', 'V', 'B', 'N', 'M', ',', '.', ' ', #32, #10, ' ', ' ');

  KeyShift : array[1..55] of CHAR = (

          { 1    2    3    4    5    6    7    8    9   10}
          '~', '!', '@', '#', '$', '%', '^', '&', '*', '(',
          ')', '_', '+', ' ', ' ', 'Q', 'W', 'E', 'R', 'T',
          'Y', 'U', 'I', 'O', 'P', '{', '}', ' ', ' ', 'A',
          'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"',
          '`', ' ', ' ', 'Z', 'X', 'C', 'V', 'B', 'N', 'M',
          '<', '>', '?', ' ', '*');

const
  SCAN_CODE_CAPSLOCK = $3A;
  SCAN_CODE_LEFTSHIFT = $2A;
  SCAN_CODE_RIGHTSHIFT = $36;
  SCAN_CODE_RELEASED = $80;

var
  CapsLock: Boolean = False;
  ShiftPressed: Boolean = False;



procedure SetKeyDown(Key:Char);
begin
   if ActiveForm<> nil then
   begin

        if Assigned(ActiveForm^.ActiveControl^.OnKeyDown) then
           ActiveForm^.ActiveControl^.OnKeyDown(ActiveForm^.ActiveControl,Key);




    if Assigned(ActiveForm^.OnKeyDown) then
       ActiveForm^.OnKeyDown(ActiveForm,Key);
  end;
end;




function IsCapsLockOn: Boolean;
var
  Regs: TReg16;
begin
  Regs.ax := $0200; // INT 16h, AH=02h (klavye durum bayraðýný oku)
  Intr16(Regs, $16); // BIOS INT 16h çaðrýsý

  Result := (Regs.ax and $40) <> 0; // AX'in alt 8 biti (AL) & 0x40 (Caps Lock)
end;

procedure HandleKeyboardScancode(Scancode: Byte);
begin
  if Scancode = SCAN_CODE_CAPSLOCK then
    CapsLock := not CapsLock
  else if (Scancode = SCAN_CODE_LEFTSHIFT) or (Scancode = SCAN_CODE_RIGHTSHIFT) then
    ShiftPressed := True
  else if (Scancode = SCAN_CODE_LEFTSHIFT + SCAN_CODE_RELEASED) or (Scancode = SCAN_CODE_RIGHTSHIFT + SCAN_CODE_RELEASED) then
    ShiftPressed := False;
end;




procedure keyboard_callback();
var
  Key: Byte;
  CharPressed: Char;
begin
  if (ReadPortB($64) and $1) <> 0 then
  begin
    Key := ReadPortB($60);

    

  case Key of
    1: WritePortW($604, $2000);  //  ESC QEMU CLOSE
    75: // Sol ok (‹)
      if SelectedCity > 0 then Dec(SelectedCity);
    77: // Sað ok (›)
      if SelectedCity < High(Cities) then Inc(SelectedCity);
  end;

      HandleKeyboardScancode(Key);
      if Key in [0..57] then
      begin
       if ShiftPressed then
       begin
           SetKeyDown(KeyShift[Key])
       end
       else
       begin
         if CapsLock then
            SetKeyDown(keyboard_map1[Key])
         else
            SetKeyDown(keyboard_map[Key]);

       end;




     end;
  end;
end;




function GetKey():Byte;
begin
  if ((ReadPortB($64) AND 1) = 0) then
  begin
    Result:= 0;
    Exit;
  end;
  Result := ReadPortB($60);
end;



procedure Keyboard_Init();
begin
  ReadPortB($60);
  RegisterISR(33, @keyboard_callback);
  ReadPortB($60);
  WritePortB($21, (ReadPortB($21) and $FD));
  ReadPortB($60);

  CapsLock:=IsCapsLockOn;
end;
