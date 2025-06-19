type
  PMemBlock = ^TMemBlock;
  TMemBlock = record
    Size: Cardinal;
    IsFree: Boolean;
    Next: PMemBlock;
  end;

var
  HeapStart: Pointer;
  HeapSize: Cardinal;
  MemHead: PMemBlock;

procedure MemInit(MemBase: Pointer; Size: Cardinal);
begin
  HeapStart := MemBase;
  HeapSize := Size;

  MemHead := PMemBlock(MemBase);
  MemHead^.Size := Size - SizeOf(TMemBlock);
  MemHead^.IsFree := True;
  MemHead^.Next := nil;
end;

function GetMem1(Size: Cardinal): Pointer;
var
  Current: PMemBlock;
  NewBlock: PMemBlock;
begin
  Result := nil;
  if Size = 0 then Exit;

  Current := MemHead;
  while Current <> nil do
  begin
    if Current^.IsFree and (Current^.Size >= Size) then
    begin
      if Current^.Size > Size + SizeOf(TMemBlock) then
      begin
        NewBlock := PMemBlock(Pointer(Cardinal(Current) + SizeOf(TMemBlock) + Size));
        NewBlock^.Size := Current^.Size - Size - SizeOf(TMemBlock);
        NewBlock^.IsFree := True;
        NewBlock^.Next := Current^.Next;

        Current^.Size := Size;
        Current^.Next := NewBlock;
      end;

      Current^.IsFree := False;
      Result := Pointer(Cardinal(Current) + SizeOf(TMemBlock));
      Exit;
    end;
    Current := Current^.Next;
  end;
end;

procedure FreeMem1(P: Pointer);
var
  Block: PMemBlock;
  Current: PMemBlock;
begin
  if P = nil then Exit;

  Block := PMemBlock(Cardinal(P) - SizeOf(TMemBlock));
  Block^.IsFree := True;

  // Birleþtirme (coalescing)
  Current := MemHead;
  while Current <> nil do
  begin
    if Current^.IsFree and (Current^.Next <> nil) and Current^.Next^.IsFree then
    begin
      Current^.Size := Current^.Size + SizeOf(TMemBlock) + Current^.Next^.Size;
      Current^.Next := Current^.Next^.Next;
    end;
    Current := Current^.Next;
  end;
end;
