Unit System;

{$H-,I-,S-,L-}

Interface



const
  clBlack = ($000000);
  clMaroon =($000080);
  clGreen = ($008000);
  clOlive = ($008080);
  clNavy = ($800000);
  clPurple = ($800080);
  clTeal = ($808000);
  clGray = ($808080);
  clSilver = ($C0C0C0);
  clRed = ($0000FF);
  clLime = ($00FF00);
  clYellow = ($00FFFF);
  clBlue = ($FF0000);
  clFuchsia = ($FF00FF);
  clAqua = ($FFFF00);
  clLtGray = ($C0C0C0);
  clDkGray = ($808080);
  clWhite = ($FFFFFF);
  clMedGray = $A4A0A0;
  clCream = $F0FBFF;
  clNone = $1FFFFFFF;
  clBtnFace= $FFF0F0F0;

  const
  SCREEN_WIDTH = 1024;
  SCREEN_HEIGHT = 768;

  
  FORM_WIDTH = 640;
  FORM_HEIGHT = 480;

  FONT_WIDTH = 8;
  FONT_HEIGHT = 12;

  const
  MAX_CAPTION_LENGTH = 11;
  TEXT_WIDTH = 100;
  TEXT_HEIGHT = 255;
  LINE_COUNT  = 24;
  LINE_TEXT_COUNT  = 24;

 //  SCREEN_WIDTH = 1280;
//  SCREEN_HEIGHT = 1024;
  SCREEN_DEPTH = 3; // 24-bit (3 byte per pixel)
  SCREEN_SIZE = SCREEN_WIDTH * SCREEN_HEIGHT * SCREEN_DEPTH;



type
   PByteArray = ^TByteArray;
   TByteArray = array[0..$FFFFFF] of Byte;


Type
  PGUID = ^TGUID;
  TGUID = Record
    D1  : LongWord;
    D2  : Word;
    D3  : Word;
    D4  : Array[0..7] of Byte;
  End;

  TColor=Cardinal;

  PWideString = ^WideString;

  PInitContext = ^TInitContext;
  TInitCOntext = record
    OuterContext: PInitContext;
    ExcFrame: Pointer;
    InitTable: Pointer;
    InitCount: Integer;
    Module: Pointer;
    DLLSaveEBP: Pointer;
    DLLSaveEBX: Pointer;
    DLLSaveESI: Pointer;
    DLLSaveEDI: Pointer;
    ExitProcessTLS: procedure;
    DLLInitState: Byte;
  end;

  PRectangle = ^TRectangle;
  TRectangle = packed record
    Left,Top,Width, Height: Integer;
  end;


  type

  PObject=^TObject;
  PForm = ^TForm;
  PComponent=^TComponent;

   TMouseDown = procedure(Sender:PObject;X, Y: Integer; IsActive: Boolean)of Object;
   TMouseMove = procedure(Sender:PObject; X, Y: Integer; IsActive: Boolean)of Object;
   TMouseUp = procedure(Sender:PObject; X, Y: Integer; IsActive: Boolean)of Object;
   TKeyDown= procedure(Sender:PObject;Key:Char) of Object ;
   TPaint = procedure(Sender:PObject;X, Y: Integer)of Object;
   TMouseLeave=procedure(Sender:PObject; X, Y: Integer)of Object;
   TEnter=Procedure(Sender: PObject; Item:PChar)of Object;



 // TMsgDlgCallBack = procedure(Sender:PObject;Msg:PChar;Button: TMsgDlgBtn)of object;

 // TComponentType = (ctNone,ctForm, ctButton, ctEdit, ctMemo, ctPaintBox);

 


  TObject=Object
    Visible:Boolean;
    Caption:Array[0..39] of Char;
    Left,Top,Width, Height: Integer;
    Color:TColor;
    Tag:SmallInt;
    BorderColor:TColor;
    Handle:LongWord;
    ObjectSize:LongWord;
    OnMouseDown:TMouseDown;
    OnMouseMove:TMouseMove;
    OnMouseUp:TMouseUp;
    OnPaint:TPaint;
    OnKeyDown:TKeyDown;
    OnMouseLeave:TMouseLeave;
    OnEnter:TEnter;
  end;

  TFormButton = (fbClose, fbMinimize, fbMaximize);
  TFormButtons = set of TFormButton;
  TBorderStyle = (bsNone, bsDialog, bsWindow);

  TForm = object(TObject)
  public
    IsExe:Boolean;
    Next: PForm;
    Child: PComponent;
    Previous: PForm;
    ActiveControl:PComponent;
    IsTaskBar:Boolean;
    TaskBarX:SmallInt;
    TaskBarY:SmallInt;
    IsMaximized:Boolean;
    Modal:Boolean;
    IconFileName:PChar;
    BgColor:TColor;
    HeaderColor:TColor;
    framebuffer:LongWord;
    BorderStyle:TBorderStyle;
  {  procedure Show(Form:PForm);
    procedure Close(Form:PForm);
    procedure Minimized(Form:PForm);
    procedure Maximized(Form:PForm);
    procedure MouseDown(Form:PForm;X, Y: Integer; IsActive: Boolean);
    procedure MouseMove(Form:PForm;X, Y: Integer; IsActive: Boolean);
    procedure MouseUp(Form:PForm;X, Y: Integer; IsActive: Boolean);
    procedure CloseFormHandler(Sender:PObject;X, Y: Integer; IsActive: Boolean);
    procedure MaximizeFormHandler(Sender:PObject;X, Y: Integer; IsActive: Boolean);
    procedure MinimizeFormHandler(Sender:PObject;X, Y: Integer; IsActive: Boolean); }
  end;


   TComponent = object(TObject)
    public
    Previous: PComponent;
    Next: PComponent;
    Parent: PForm;
    LeftRatio: Double;
    TopRatio: Double;
    WidthRatio: Double;
    HeightRatio: Double;
    Enabled:Boolean;
    IsFloating:Boolean;
  end;


  type

  PButton=^TButton;
  TButton = object(TComponent)
  public
   // procedure Paint(Sender:PObject;X, Y: Integer);
  end;


  PEdit=^TEdit;
  TEdit=Object(TComponent)
  public
   Text:String[29];

  // procedure KeyDown(Sender:PObject;Key:Char);
  // procedure MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
  // procedure Paint(Sender:PObject;X, Y: Integer);
  procedure SetText(Value:PChar);
  end;


 PValEdit=^TValEdit;

  TValEdit=Object(TComponent)
  public
   Text:String[11];
   Value:Integer;
  // procedure KeyDown(Sender:PObject;Key:Char);
  // procedure MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
   //procedure Paint(Sender:PObject;X, Y: Integer);
 end;


 PMemo=^TMemo;

  TMemo=Object(TComponent)
  public
   Text: array[0..TEXT_HEIGHT - 1, 0..TEXT_WIDTH - 1] of Char;
   CursorX, CursorY: Integer;
   TextHeight: Integer;
  // procedure KeyDown(Sender:PObject;Key:Char);
   //procedure MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
  // procedure Paint(Sender:PObject;X, Y: Integer);
  // procedure ScrollUp;
  // procedure Resize(NewHeight: Integer);
 end;


 PListBox=^TListBox;

 TListBox=Object(TComponent)
 public
  Lines: array[0..LINE_COUNT] of array[0..LINE_TEXT_COUNT] of Char;  // 256 satýr, her satýr 64 karakter
  LineCount: Integer;
  SelectedIndex: Integer;
  ScrollOffset: Integer; // Yeni alan

  Procedure AddString(Str:PChar);
 // procedure Paint(Sender:PObject; X, Y: Integer);
 // procedure MouseDown(Sender:PObject;X, Y: Integer; IsActive: Boolean);
 // procedure KeyDown(Sender:PObject;Key:Char);

 // procedure ScrollUp;
 // procedure ScrollDown(VisibleLines: Integer);

 end;

 PTerminal=^TTerminal;
 TTerminal=Object(TComponent)
 public
   Text: array[0..TEXT_HEIGHT - 1, 0..TEXT_WIDTH - 1] of Char;
   CursorX, CursorY: Word;
   TextHeight: Integer;
  // procedure KeyDown(Sender:PObject;Key:Char);
  // procedure MouseDown(Sender:PObject;X, Y: Integer; IsActive: Boolean);
  // procedure Paint(Sender:PObject; X, Y: Integer);
  // procedure ScrollUp;
  // procedure ClearScreen;
  // procedure Resize(NewHeight: Integer);
  // procedure PrintChar(X, Y: Integer; C: Char);
  // procedure PrintStr(X, Y: Integer; Str: PChar);
 end;


 PHeader=^THeader;
 THeader=Object(TComponent)
 public
 //  procedure MouseDown(Sender:PObject;X, Y: Integer; IsActive: Boolean);
  // procedure Paint(Sender:PObject;X, Y: Integer);
 end;

 PStatusBar=^TStatusBar;
 TStatusBar=Object(TComponent)
 public
  // procedure MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
  // procedure Paint(Sender:PObject;X, Y: Integer);
 end;

 PLabel=^TLabel;
 TLabel=Object(TComponent)
 public
  // procedure Paint(Sender:PObject;X, Y: Integer);
 end;

 PCheckBox=^TCheckBox;
 TCheckBox=Object(TComponent)
 public
   Checked:Boolean;
  // procedure MouseDown(Sender:PObject;X, Y: Integer; IsActive: Boolean);
  // procedure Paint(Sender:PObject;X, Y: Integer);
 end;


 PComboBox=^TComboBox;
 TComboBox=Object(TComponent)
 public
    Lines: array[0..LINE_COUNT] of array[0..LINE_TEXT_COUNT] of Char;  // 256 satýr, her satýr 64 karakter
    LineCount: Integer;
    SelectedIndex: Integer;
    Checked:Boolean;
    ScrollOffset: Integer;
  //  procedure MouseDown(Sender:PObject;X, Y: Integer; IsActive: Boolean);
   // procedure MouseMove(Sender: PObject; X, Y: Integer; IsActive: Boolean);
   // procedure Paint(Sender:PObject;X, Y: Integer);
    Procedure AddString(Str:PChar);
 end;

 PProgressBar=^TProgressBar;
 TProgressBar=Object(TComponent)
 public
   StartColor:TColor;
   EndColor: TColor;
   Alpha: Byte;
   Position:Integer;
   IsVertical:Boolean;
 //  procedure Paint(Sender:PObject;X, Y: Integer);
 end;

 TScrollBarScroll = procedure(Sender:PObject;var ScrollPos: Integer)of Object;
 PScrollBar=^TScrollBar;
 TScrollBar=Object(TComponent)
 public
   IsMove:Boolean;
   IsVertical:Boolean;
   Rect1:TRectangle;
   Position:Integer;
   OnScrollBarScroll:TScrollBarScroll;
  // procedure Paint(Sender:PObject; X, Y: Integer);
  // procedure MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
  // procedure MouseMove(Sender:PObject; X, Y: Integer; IsActive: Boolean);
  // procedure MouseUp(Sender:PObject; X, Y: Integer; IsActive: Boolean);
 end;

 type
  PMainMenuItem = ^TMainMenuItem;
  TMainMenuItem = record
    Caption: array[0..63] of Char;
    SubItems: array[0..31] of array[0..63] of Char; // Alt menüler
    SubItemCount: Integer;
  end;

  PPopupMenu=^TPopupMenu;
  PMainMenu=^TMainMenu;
  TMainMenu=Object(TComponent)
  public
    Items: array[0..15] of TMainMenuItem;  // En fazla 16 ana menü
    ItemCount: Integer;
    SelectedIndex: Integer;
    PopupMenu: PPopupMenu;
   //  procedure Paint(Sender:PObject; X, Y: Integer);
   //  procedure MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
   //  procedure MouseMove(Sender:PObject; X, Y: Integer; IsActive: Boolean);
   //  procedure MouseLeave(Sender: PObject; X, Y: Integer);
     procedure AddMainMenu(const Args: array of PChar);
    procedure AddSubMenu(MainIndex: Integer; const Args: array of PChar);
  end;

  


 // PPopupMenu = ^TPopupMenu;
  TPopupMenu = object(TComponent)
  public
    Items: array[0..31] of array[0..63] of Char;  // En fazla 32 madde, her biri max 64 karakter
    ItemCount: Integer;
    FVisible: Boolean;
    SelectedIndex: Integer;
    procedure AddItem(const AText: PChar);
    procedure Clear;
    procedure Show(X, Y: Integer);
    procedure Hide;
  //  procedure Paint(Sender: PObject; X, Y: Integer);
  //  procedure MouseMove(Sender: PObject; X, Y: Integer; IsActive: Boolean);
  //  procedure MouseDown(Sender: PObject; X, Y: Integer; IsActive: Boolean);
  //  procedure MouseLeave(Sender: PObject; X, Y: Integer);
  end;


  PPaintBox=^TPaintBox;

  TPaintBox=Object(TComponent)
  public
   // PaintColor:TColor;
   // IsMove:Boolean;
   // Pixels:array[0..PIXEL_SIZE-1] of Byte;
   // procedure SetPixel(x, y: Integer; C: TColor = clWhite);
   // procedure FillRect(X,Y,W,H:Integer; C:TColor);
   // procedure MouseUp(Sender:PObject; X, Y: Integer; IsActive: Boolean);
   // procedure MouseMove(Sender: PObject; X, Y: Integer; IsActive: Boolean);
   // procedure MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
   // procedure Paint(Sender:PObject;X, Y: Integer);
  end;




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



 

Procedure _Halt0;
Procedure _HandleFinally;
procedure _InitLib(Context: PinitContext);


Implementation

Uses sysinit;

procedure TEdit.SetText(Value:Pchar);
begin
  Systems.StrCopy(@Text[1],Value);
end;

procedure TListBox.AddString(Str: PChar);
begin
  //StrCat(Lines,Str);
  //StrCat(Lines,#13);
   if LineCount < LINE_COUNT then
  begin
    Systems.StrLCopy(@Lines[LineCount], Str, LINE_TEXT_COUNT);  // En fazla 63 karakter kopyala
    Lines[LineCount][LINE_TEXT_COUNT] := #0;            // Güvenli sonlandýrma
    Inc(LineCount);
  end;
end;

procedure TComboBox.AddString(Str: PChar);
begin
  if LineCount < LINE_COUNT then
  begin
    Systems.StrLCopy(@Lines[LineCount], Str, LINE_TEXT_COUNT);  // En fazla 63 karakter kopyala
    Lines[LineCount][LINE_TEXT_COUNT] := #0;            // G venli sonland rma
    Inc(LineCount);
  end;
end;

procedure TMainMenu.AddMainMenu(const Args: array of PChar);
var
 I:Integer;
begin
  For I:=0 to High(Args) do
  begin
    if ItemCount < Length(Items) then
    begin
      Systems.StrLCopy(Items[ItemCount].Caption, Args[I], 63);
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
      Systems.StrLCopy(Items[MainIndex].SubItems[SubCount], Args[I], 63);
      Inc(Items[MainIndex].SubItemCount);
    end;
   end;
  end;
end;

procedure TPopupMenu.AddItem(const AText: PChar);
begin
  if ItemCount < Length(Items) then
  begin
    Systems.StrLCopy(Items[ItemCount], AText, 63);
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




 
Procedure _Halt0;
Asm
   pop eax
   leave // kill the stack frame
End;

Procedure _HandleFinally;
begin


End;

procedure _InitLib(Context: PinitContext);
asm
end;



End.
