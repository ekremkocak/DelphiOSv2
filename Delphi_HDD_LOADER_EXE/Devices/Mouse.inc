 {$H+}
 
type

  CursorType = array[1..32] of Word;


const
  Cursor0 = (
    #1#0#0#0#0#0#0#0#0#0#0#0 +
    #1#1#0#0#0#0#0#0#0#0#0#0 +
    #1#2#1#0#0#0#0#0#0#0#0#0 +
    #1#2#2#1#0#0#0#0#0#0#0#0 +
    #1#2#2#2#1#0#0#0#0#0#0#0 +
    #1#2#2#2#2#1#0#0#0#0#0#0 +
    #1#2#2#2#2#2#1#0#0#0#0#0 +
    #1#2#2#2#2#2#2#1#0#0#0#0 +
    #1#2#2#2#2#2#2#2#1#0#0#0 +
    #1#2#2#2#2#2#2#2#2#1#0#0 +
    #1#2#2#2#2#2#2#2#2#2#1#0 +
    #1#2#2#2#2#2#2#1#1#1#1#1 +
    #1#2#2#2#1#2#2#1#0#0#0#0 +
    #1#2#2#1#1#2#2#1#0#0#0#0 +
    #1#2#1#0#0#1#2#2#1#0#0#0 +
    #1#1#0#0#0#1#2#2#1#0#0#0 +
    #1#0#0#0#0#0#1#2#2#1#0#0 +
    #0#0#0#0#0#0#1#2#2#1#0#0 +
    #0#0#0#0#0#0#0#1#2#2#1#0 +
    #0#0#0#0#0#0#0#1#2#2#1#0 +
    #0#0#0#0#0#0#0#0#1#1#0#0);

  Cursor1 = (
    #1#1#1#0#1#1#1 +
    #0#0#0#1#0#0#0 +
    #0#0#0#1#0#0#0 +
    #0#0#0#1#0#0#0 +
    #0#0#0#1#0#0#0 +
    #0#0#0#1#0#0#0 +
    #0#0#0#1#0#0#0 +
    #0#0#0#1#0#0#0 +
    #0#0#0#1#0#0#0 +
    #0#0#0#1#0#0#0 +
    #0#0#0#1#0#0#0 +
    #0#0#0#1#0#0#0 +
    #0#0#0#1#0#0#0 +
    #0#0#0#1#0#0#0 +
    #0#0#0#1#0#0#0 +
    #1#1#1#0#1#1#1);

  Cursor2 = (
    #0#0#0#0#0#1#1#0#0#0#0#0#0#0#0#0#0 +
    #0#0#0#0#1#2#2#1#0#0#0#0#0#0#0#0#0 +
    #0#0#0#0#1#2#2#1#0#0#0#0#0#0#0#0#0 +
    #0#0#0#0#1#2#2#1#0#0#0#0#0#0#0#0#0 +
    #0#0#0#0#1#2#2#1#0#0#0#0#0#0#0#0#0 +
    #0#0#0#0#1#2#2#1#1#1#0#0#0#0#0#0#0 +
    #0#0#0#0#1#2#2#1#2#2#1#1#1#0#0#0#0 +
    #0#0#0#0#1#2#2#1#2#2#1#2#2#1#1#0#0 +
    #0#0#0#0#1#2#2#1#2#2#1#2#2#1#2#1#0 +
    #1#1#1#0#1#2#2#1#2#2#1#2#2#1#2#2#1 +
    #1#2#2#1#1#2#2#2#2#2#2#2#2#1#2#2#1 +
    #1#2#2#2#1#2#2#2#2#2#2#2#2#2#2#2#1 +
    #0#1#2#2#1#2#2#2#2#2#2#2#2#2#2#2#1 +
    #0#0#1#2#1#2#2#2#2#2#2#2#2#2#2#2#1 +
    #0#0#1#2#2#2#2#2#2#2#2#2#2#2#2#2#1 +
    #0#0#0#1#2#2#2#2#2#2#2#2#2#2#2#2#1 +
    #0#0#0#1#2#2#2#2#2#2#2#2#2#2#2#1#0 +
    #0#0#0#0#1#2#2#2#2#2#2#2#2#2#2#1#0 +
    #0#0#0#0#1#2#2#2#2#2#2#2#2#2#2#1#0 +
    #0#0#0#0#0#1#2#2#2#2#2#2#2#2#1#0#0 +
    #0#0#0#0#0#1#2#2#2#2#2#2#2#2#1#0#0 +
    #0#0#0#0#0#1#1#1#1#1#1#1#1#1#1#0#0);

  Cursor3 = (
    #0#0#0#0#0#0#0#0#0#0#1#0#0#0#0#0#0#0#0#0#0 +
    #0#0#0#0#0#0#0#0#0#1#2#1#0#0#0#0#0#0#0#0#0 +
    #0#0#0#0#0#0#0#0#1#2#2#2#1#0#0#0#0#0#0#0#0 +
    #0#0#0#0#0#0#0#1#2#2#2#2#2#1#0#0#0#0#0#0#0 +
    #0#0#0#0#0#0#1#2#2#2#2#2#2#2#1#0#0#0#0#0#0 +
    #0#0#0#0#0#0#1#1#1#1#2#1#1#1#1#0#0#0#0#0#0 +
    #0#0#0#0#1#1#0#0#0#1#2#1#0#0#0#1#1#0#0#0#0 +
    #0#0#0#1#2#1#0#0#0#1#2#1#0#0#0#1#2#1#0#0#0 +
    #0#0#1#2#2#1#0#0#0#1#2#1#0#0#0#1#2#2#1#0#0 +
    #0#1#2#2#2#1#1#1#1#1#2#1#1#1#1#1#2#2#2#1#0 +
    #1#2#2#2#2#2#2#2#2#2#2#2#2#2#2#2#2#2#2#2#1 +
    #0#1#2#2#2#1#1#1#1#1#2#1#1#1#1#1#2#2#2#1#0 +
    #0#0#1#2#2#1#0#0#0#1#2#1#0#0#0#1#2#2#1#0#0 +
    #0#0#0#1#2#1#0#0#0#1#2#1#0#0#0#1#2#1#0#0#0 +
    #0#0#0#0#1#1#0#0#0#1#2#1#0#0#0#1#1#0#0#0#0 +
    #0#0#0#0#0#0#1#1#1#1#2#1#1#1#1#0#0#0#0#0#0 +
    #0#0#0#0#0#0#1#2#2#2#2#2#2#2#1#0#0#0#0#0#0 +
    #0#0#0#0#0#0#0#1#2#2#2#2#2#1#0#0#0#0#0#0#0 +
    #0#0#0#0#0#0#0#0#1#2#2#2#1#0#0#0#0#0#0#0#0 +
    #0#0#0#0#0#0#0#0#0#1#2#1#0#0#0#0#0#0#0#0#0 +
    #0#0#0#0#0#0#0#0#0#0#1#0#0#0#0#0#0#0#0#0#0);

  Cursor4 = (
    #1#1#1#1#1#1#1#1#0#0#0#0#0#0#0 +
    #1#2#2#2#2#2#1#0#0#0#0#0#0#0#0 +
    #1#2#2#2#2#1#0#0#0#0#0#0#0#0#0 +
    #1#2#2#2#1#0#0#0#0#0#0#0#0#0#0 +
    #1#2#2#1#2#1#0#0#0#0#0#0#0#0#0 +
    #1#2#1#0#1#2#1#0#0#0#0#0#0#0#0 +
    #1#1#0#0#0#1#2#1#0#0#0#0#0#0#0 +
    #1#0#0#0#0#0#1#2#1#0#0#0#0#0#1 +
    #0#0#0#0#0#0#0#1#2#1#0#0#0#1#1 +
    #0#0#0#0#0#0#0#0#1#2#1#0#1#2#1 +
    #0#0#0#0#0#0#0#0#0#1#2#1#2#2#1 +
    #0#0#0#0#0#0#0#0#0#0#1#2#2#2#1 +
    #0#0#0#0#0#0#0#0#0#1#2#2#2#2#1 +
    #0#0#0#0#0#0#0#0#1#2#2#2#2#2#1 +
    #0#0#0#0#0#0#0#1#1#1#1#1#1#1#1);

  Cursor5 = (
    #0#0#0#0#1#0#0#0#0 +
    #0#0#0#1#2#1#0#0#0 +
    #0#0#1#2#2#2#1#0#0 +
    #0#1#2#2#2#2#2#1#0 +
    #1#2#2#2#2#2#2#2#1 +
    #1#1#1#1#2#1#1#1#1 +
    #0#0#0#1#2#1#0#0#0 +
    #0#0#0#1#2#1#0#0#0 +
    #0#0#0#1#2#1#0#0#0 +
    #0#0#0#1#2#1#0#0#0 +
    #0#0#0#1#2#1#0#0#0 +
    #0#0#0#1#2#1#0#0#0 +
    #0#0#0#1#2#1#0#0#0 +
    #0#0#0#1#2#1#0#0#0 +
    #0#0#0#1#2#1#0#0#0 +
    #1#1#1#1#2#1#1#1#1 +
    #1#2#2#2#2#2#2#2#1 +
    #0#1#2#2#2#2#2#1#0 +
    #0#0#1#2#2#2#1#0#0 +
    #0#0#0#1#2#1#0#0#0 +
    #0#0#0#0#1#0#0#0#0);

  Cursor6 = (
    #0#0#0#0#1#1#0#0#0#0#0#0#0#0#0#1#1#0#0#0#0 +
    #0#0#0#1#2#1#0#0#0#0#0#0#0#0#0#1#2#1#0#0#0 +
    #0#0#1#2#2#1#0#0#0#0#0#0#0#0#0#1#2#2#1#0#0 +
    #0#1#2#2#2#1#1#1#1#1#1#1#1#1#1#1#2#2#2#1#0 +
    #1#2#2#2#2#2#2#2#2#2#2#2#2#2#2#2#2#2#2#2#1 +
    #0#1#2#2#2#1#1#1#1#1#1#1#1#1#1#1#2#2#2#1#0 +
    #0#0#1#2#2#1#0#0#0#0#0#0#0#0#0#1#2#2#1#0#0 +
    #0#0#0#1#2#1#0#0#0#0#0#0#0#0#0#1#2#1#0#0#0 +
    #0#0#0#0#1#1#0#0#0#0#0#0#0#0#0#1#1#0#0#0#0);

  Cursor7 = (
    #0#0#0#0#0#0#0#0#1#1#1#1#1#1#1 +
    #0#0#0#0#0#0#0#0#1#2#2#2#2#2#1 +
    #0#0#0#0#0#0#0#0#0#1#2#2#2#2#1 +
    #0#0#0#0#0#0#0#0#0#0#1#2#2#2#1 +
    #0#0#0#0#0#0#0#0#0#1#2#1#2#2#1 +
    #0#0#0#0#0#0#0#0#1#2#1#0#1#2#1 +
    #0#0#0#0#0#0#0#1#2#1#0#0#0#1#1 +
    #0#0#0#0#0#0#1#2#1#0#0#0#0#0#0 +
    #1#1#0#0#0#1#2#1#0#0#0#0#0#0#0 +
    #1#2#1#0#1#2#1#0#0#0#0#0#0#0#0 +
    #1#2#2#1#2#1#0#0#0#0#0#0#0#0#0 +
    #1#2#2#2#1#0#0#0#0#0#0#0#0#0#0 +
    #1#2#2#2#2#1#0#0#0#0#0#0#0#0#0 +
    #1#2#2#2#2#2#1#0#0#0#0#0#0#0#0 +
    #1#1#1#1#1#1#1#0#0#0#0#0#0#0#0);

  Cursor8 = (
    #0#0#0#0#0#0#0#0#0#0#0#0#0#0#0#0#0#0#1#1#1#1#0#0 +
    #0#0#0#0#0#0#0#0#0#0#0#0#0#0#0#0#0#1#1#1#1#1#1#0 +
    #0#0#0#0#0#0#0#0#0#0#0#0#0#0#0#0#1#1#1#1#1#1#1#1 +
    #0#0#0#0#0#0#0#0#0#0#0#0#0#0#0#1#0#0#1#1#1#1#1#1 +
    #0#0#0#0#0#0#0#0#0#0#0#0#0#0#1#1#1#1#1#1#1#1#1#1 +
    #0#0#0#0#0#0#0#0#0#0#0#0#0#1#1#1#1#1#1#1#1#1#1#1 +
    #0#0#0#0#0#0#0#0#0#0#0#0#1#1#1#1#1#1#1#1#1#1#1#1 +
    #0#0#0#0#0#0#0#0#0#0#0#1#1#1#1#1#1#1#1#1#1#1#1#0 +
    #0#0#0#0#0#0#0#0#0#0#1#1#1#1#1#1#1#1#1#1#1#1#0#0 +
    #0#0#0#0#0#0#0#0#0#1#1#1#1#1#1#1#1#1#1#1#1#0#0#0 +
    #0#0#0#0#0#0#0#0#1#1#1#1#1#1#1#1#1#1#1#1#0#0#0#0 +
    #0#0#0#0#0#0#0#1#1#1#1#1#1#1#1#1#1#1#1#0#0#0#0#0 +
    #0#0#0#0#0#0#1#1#1#1#1#1#1#1#1#1#1#1#0#0#0#0#0#0 +
    #0#0#0#0#0#1#1#1#1#1#1#1#1#1#1#1#1#0#0#0#0#0#0#0 +
    #0#0#0#0#1#1#1#1#1#1#1#1#1#1#1#1#0#0#0#0#0#0#0#0 +
    #0#0#0#1#1#1#1#1#1#1#1#1#1#1#1#0#0#0#0#0#0#0#0#0 +
    #0#0#1#1#1#1#1#1#1#1#1#1#1#1#0#0#0#0#0#0#0#0#0#0 +
    #0#0#1#0#1#1#1#1#1#1#1#1#1#0#0#0#0#0#0#0#0#0#0#0 +
    #0#1#1#1#1#1#1#1#1#1#1#1#0#0#0#0#0#0#0#0#0#0#0#0 +
    #0#1#1#1#1#1#1#1#1#1#1#0#0#0#0#0#0#0#0#0#0#0#0#0 +
    #1#1#1#1#1#1#1#1#1#1#0#0#0#0#0#0#0#0#0#0#0#0#0#0 +
    #1#1#1#1#1#1#1#1#1#0#0#0#0#0#0#0#0#0#0#0#0#0#0#0 +
    #1#1#1#1#1#1#1#0#0#0#0#0#0#0#0#0#0#0#0#0#0#0#0#0 +
    #1#1#1#1#0#0#0#0#0#0#0#0#0#0#0#0#0#0#0#0#0#0#0#0);

const
  STATE_MOUSE_DOWN  = $0001; // 1. bit
  STATE_MOUSE_MOVE = $0002; // 2. bit
  STATE_MOUSE_UP       = $0004; // 3. bit
  STATE_MOUSE_DBLCLICK  = $0008; // 4. bit

type

  PMouseStruct = ^TMouseStruct;
  TMouseStruct = record
    IsMouseMove: Boolean;
    IsMouseDown: Boolean;
    IsMouseUp: Boolean;
    MouseButton: Byte;
    X, Y: Integer;
    Left,
    Right,
    Middle: Boolean;
    OldX, OldY: Integer;
  end;

type
  TCursorArray = array[0..0] of Char;
  PCursorArray = ^TCursorArray;

type
  PMouseCursor = ^TMouseCursor;
  TMouseCursor = record
    Width: Integer;
    Height: Integer;
    Data: PAnsiChar;
  end;

const
  CursorList: array[0..8] of TMouseCursor = (
    (Width: 12; Height: 21; Data: Cursor0),
    (Width: 7; Height: 16; Data: Cursor1),
    (Width: 17; Height: 22; Data: Cursor2),
    (Width: 21; Height: 21; Data: Cursor3),
    (Width: 15; Height: 15; Data: Cursor4),
    (Width: 9; Height: 21; Data: Cursor5),
    (Width: 21; Height: 9; Data: Cursor6),
    (Width: 15; Height: 15; Data: Cursor7),
    (Width: 24; Height: 24; Data: Cursor8));
var

  Mouse_Cycle: Byte;
  Mouse_Packet: array[0..2] of ShortInt;
  _storedAttrib: Byte = $17 xor $77;
  Mouse_State: TMouseStruct;

  Cursor: Integer = 0;
  LastClickTime: LongInt = 0;



procedure FormResizing(X,Y:Integer);
begin
  if PtInRect(Bounds((ActiveForm^.Left+ActiveForm^.Width) - 6,ActiveForm^.Top + ActiveForm^.Height-6, 12, 12), X, Y) then
  begin
    IsResizing := True;
    ResizeOffsetX := ActiveForm^.Width - X;
    ResizeOffsetY := ActiveForm^.Height - Y;
  end;
end;

procedure FormDragging(X,Y:Integer);
begin
   if PtInRect(Bounds(ActiveForm^.Left,ActiveForm^.Top ,ActiveForm^.Width,50), X, Y) then
   begin
     IsDragging := True;
     MouseOffsetX := X -  ActiveForm^.Left;
     MouseOffsetY := Y - ActiveForm^.Top;
   end;
end;


procedure FormDrag(X,Y:Integer);
begin
  if IsDragging  then
  begin
    Cursor := 3;
    ActiveForm^.Left:= X - MouseOffsetX;
    ActiveForm^.Top := Y - MouseOffsetY;

    if ActiveForm^.Left < 0 then ActiveForm^.Left:=0;
    if ActiveForm^.Top < 0 then ActiveForm^.Top:=0;
    if ActiveForm^.Left + ActiveForm^.WIDTH >  SCREEN_WIDTH  then
       ActiveForm^.Left:= SCREEN_WIDTH-ActiveForm^.WIDTH;
    if ActiveForm^.Top + ActiveForm^.HEIGHT >  SCREEN_HEIGHT  then
       ActiveForm^.Top:= SCREEN_HEIGHT-ActiveForm^.HEIGHT;
  end;
end;


procedure FormResize(X,Y:Integer);
begin
  if IsResizing and (ActiveForm^.BorderStyle=bsWindow) then
  begin
    Cursor := 4;
    ActiveForm^.Width := X + ResizeOffsetX;
    ActiveForm^.Height := Y + ResizeOffsetY;

    if ActiveForm^.Width  < 200 then ActiveForm^.Width := 200;
    if ActiveForm^.Height < 150 then ActiveForm^.Height := 150;
    if ActiveForm^.Width  > 800 then ActiveForm^.Width := 800;
    if ActiveForm^.Height > 600 then ActiveForm^.Height := 600;

    if ActiveForm^.Child<>nil then
       ResizeChild(ActiveForm^.Child,ActiveForm^.Width,ActiveForm^.Height);
  end;
end;


procedure SetMouseDown(X, Y: Integer; IsActive: Boolean);
var
  Current: PForm;
begin
  Current := Head;

  while Current <> nil do
  begin
     if PtInRect(Bounds(Current^.TaskBarX,Current^.TaskBarY ,48,48), X, Y) then
     begin
      Current^.Visible:=True;
      Current^.IsTaskBar:=False;
      ActiveForm:=Current;
      
      Exit;
     end;
     
    Current := Current^.Next;
  end;

   ActiveForm := FindActiveForm(ActiveForm,X,Y);
   if (ActiveForm<>nil) and ActiveForm^.Visible  then
   begin
     FormResizing(X,Y);
     FormDragging(X,Y);
     ActiveForm^.MouseDown(ActiveForm,X,Y,IsActive);
   end;

end;


procedure SetMouseMove(X, Y: Integer; IsActive: Boolean);
begin
  Cursor := 0;

  if ActiveForm<> nil then
  begin
    FormDrag(X,Y);
    FormResize(X,Y);
    ActiveForm^.MouseMove(ActiveForm,X,Y,IsActive);

  end;
end;

procedure SetMouseUp(X, Y: Integer; IsActive: Boolean);
begin
  IsResizing := False;
  IsDragging := False;
  Cursor := 0;
  if ActiveForm<> nil then
  begin
     ActiveForm^.MouseUp(ActiveForm,X,Y,IsActive);

  end;
end;

procedure SetMouseDblClick(X, Y: Integer; IsActive: Boolean);
var
 I,J:integer;
 Current: PForm;
 Desktop: PDesktop;
begin

  Current := Head;
  while Current <> nil do
  begin
    if PtInRect(Bounds(Current^.Left,Current^.Top ,Current^.Width,Current^.Height), X, Y) and
     Current^.IsTaskBar=False then
    begin
       Exit;
    end;

    Current := Current^.Next;
  end;

  Desktop := RootDesktop;
  while Desktop <> nil do
  begin
      if  (IsDragging=False)  and
         (X >= Desktop^.TargetX) and (X < Desktop^.TargetX + 60) and
         (Y >= Desktop^.TargetY) and (Y < Desktop^.TargetY + 60) then
      begin
         if Assigned(Desktop^.OnInit) then
         begin
            Desktop^.OnInit();
         end;

         if Assigned(Desktop^.CallBack) then
         begin
            Desktop^.CallBack(Desktop);
         end;

      Break;
     end;

      Desktop := Desktop^.Next;
   end;
end;


{

procedure AddState(NewStates: array of Word);
var
  I: Integer;
begin
  for I := Low(NewStates) to High(NewStates) do
    State := State or NewStates[I];
end;


procedure RemoveState(OldState: Word);
begin
  State := State and not OldState;
end;

function HasState(CheckState: Word): Boolean;
begin
  Result := (State and CheckState) = CheckState;
end;

procedure ClearState;
begin
  State := 0;
end;

}



function Get_Bit(const aValue: Integer; const Bit: Byte): Boolean;
begin
  Result := (aValue and (1 shl Bit)) <> 0;
end;

procedure Mouse_Draw(x, y: integer);
var
  w, h, addr: integer;
  c: Integer;
  I, J: Integer;
begin
  for addr := 0 to (CursorList[Cursor].Width * CursorList[Cursor].Height) - 1 do
  begin
    W := addr mod CursorList[Cursor].Width;
    H := addr div CursorList[Cursor].Width mod CursorList[Cursor].Height;

    case Ord(CursorList[Cursor].Data[addr]) of
      1: c := not ReadPixel(x + w, y + h);
      2: c := clWhite;
    else
      c := ReadPixel(x + w, y + h);
    end;
    PutPixel(x + w, y + h, C);
  end;
end;

function Mouse_Wait(const AType: Byte): Boolean;
var
  timeOut: Cardinal;
begin
  timeOut := $10000; // 100000;//
  case AType of
    0:
      begin
        while TimeOut > 0 do
        begin
          if (ReadPortB($64) and 1) = 1 then
          begin
            Result := True;
            exit;
          end;
          Dec(TimeOut);
        end;
      end;
  else
    begin
      while TimeOut > 0 do
      begin
        if (ReadPortB($64) and 2) = 0 then
        begin
          Result := True;
          exit;
        end;
        Dec(TimeOut);
      end;
    end;
  end;
  Result := (False);
end;

procedure Mouse_write(value: byte);
begin
  Mouse_Wait(1);

  WritePortB($64, $D4);
  Mouse_Wait(1);
  WritePortB($60, value);
end;

function Mouse_read: byte;
begin
  Mouse_Wait(0);
  mouse_read := ReadPortB($60);
end;



procedure Mouse_Callback();
var
  oldPosX,
  oldPosY: Cardinal;

  status: Byte;
  mouse_in: Byte;
  ClickTime:LongInt;
begin

  case Mouse_Cycle of
    0:
      begin
        Mouse_Packet[0] := ReadPortB($60);
        Inc(Mouse_Cycle);

      end;
    1:
      begin
        Mouse_Packet[1] := ReadPortB($60);
        Inc(Mouse_Cycle);
      end;
    2:
      begin
        Mouse_Packet[2] := ReadPortB($60);

        oldPosX := Mouse_State.X;
        oldPosY := Mouse_State.Y;

        if Mouse_State.IsMouseUp then
          Mouse_State.IsMouseUp := False;
        if (Mouse_Packet[1] <> 0) or (Mouse_Packet[2] <> 0) then
          Mouse_State.IsMouseMove := True
        else
          Mouse_State.IsMouseMove := False;

        Mouse_State.Left := Boolean(Mouse_Packet[0] and $01);
        Mouse_State.Right := Boolean(Mouse_Packet[0] and $02);
        Mouse_State.Middle := Boolean(Mouse_Packet[0] and $04);

        if (not Mouse_State.Left) and (not Mouse_State.Right) and (not
          Mouse_State.Middle) and Mouse_State.IsMouseDown then
        begin
          Mouse_State.IsMouseUp := True;
          Mouse_State.IsMouseDown := False;
        end;
        if Mouse_State.Left or Mouse_State.Right or Mouse_State.Middle then
        begin
          Mouse_State.IsMouseDown := True;
          Mouse_State.IsMouseUp := False;
          Mouse_State.MouseButton := Mouse_Packet[0];
        end;

        Inc(Mouse_State.X, Mouse_Packet[1]);
        Dec(Mouse_State.Y, Mouse_Packet[2]);

        if (Mouse_State.x <= 0) then
          Mouse_State.x := 0;
        if (Mouse_State.y <= 0) then
          Mouse_State.y := 0;
        if (Mouse_State.x >=  SCREEN_WIDTH) then
          Mouse_State.x :=  SCREEN_WIDTH;
        if (Mouse_State.y >=  SCREEN_HEIGHT) then
          Mouse_State.y :=  SCREEN_HEIGHT;



        if Mouse_State.Right and Mouse_State.IsMouseDown then
        begin

        end
        else
        if Mouse_State.Left and Mouse_State.IsMouseDown  then
        begin




          ClickTime := GetTickCount;
          if ((ClickTime - LastClickTime) < 50)  then  // 500 ms içinde çift týklama kontrolü
          begin


             SetMouseDblClick(Mouse_State.X, Mouse_State.Y,Mouse_State.Left);
             
          end
          else
          begin
              if (not IsDragging) and (not IsResizing)  then
             SetMouseDown(Mouse_State.X, Mouse_State.Y,Mouse_State.Left);

          end;
          LastClickTime := ClickTime;

       end;

        if Mouse_State.IsMouseUp then
        begin

          SetMouseUp(Mouse_State.X, Mouse_State.Y,Mouse_State.IsMouseUp);
        end;

        if Mouse_State.IsMouseMove then
        begin

           SetMouseMove(Mouse_State.X, Mouse_State.Y,Mouse_State.IsMouseMove);
        end;

        Mouse_Cycle := 0;
      end;
  end;

end;

procedure Mouse_init();
var
  status: Byte;
begin
  Mouse_Cycle := 0;
  Mouse_State.X := -8;
  Mouse_State.Y := -8;

  Mouse_State.Left := False;
  Mouse_State.Right := False;
  Mouse_State.Middle := False;
  Mouse_State.IsMouseMove := False;
  Mouse_State.IsMouseUp := False;
  Mouse_State.IsMouseDown := False;

  mouse_wait(1);
  WritePortB($64, $A8);
  mouse_wait(1);
  WritePortB($64, $20);
  mouse_wait(0);
  status := ReadPortB($60) or 2;
  mouse_wait(1);
  WritePortB($64, $60);
  mouse_wait(1);
  WritePortB($60, status);
  Mouse_Write($F6);
  Mouse_Read();
  Mouse_Write($F4);
  Mouse_Read();
  RegisterISR(44, @Mouse_Callback); ///

end;
