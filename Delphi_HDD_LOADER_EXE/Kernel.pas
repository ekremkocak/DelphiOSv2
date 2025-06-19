unit Kernel;
interface

  {$IMAGEBASE $00100000}

 const
  FormData =
    'object Form1: TForm1'#13#10+
    '  Left = 100'#13#10+
    '  Top = 100'#13#10+
    '  Width = 600'#13#10+
    '  Height = 200'#13#10+
    '  Caption = ''MyForm'''#13#10+
    '  object Button1: TButton'#13#10+
    '    Left = 50'#13#10+
    '    Top = 60'#13#10+
    '    Width = 100'#13#10+
    '    Height = 30'#13#10+
    '    Caption = ''ClickMe'''#13#10+
    '  end'#13#10+
    'end'#0;



const
  MAX_CAPTION_LENGTH = 11;
  TEXT_WIDTH = 100;
  TEXT_HEIGHT = 255;
  LINE_COUNT  = 24;
  LINE_TEXT_COUNT  = 24;

 const
  DESKTOP_WIDTH = 640;
  DESKTOP_HEIGHT = 480;

 Const
  PIXEL_WIDTH = 640;
  PIXEL_HEIGHT = 480;
  PIXEL_DEPTH = 3; // 24-bit (3 byte per pixel)
  PIXEL_SIZE = PIXEL_WIDTH * PIXEL_HEIGHT * PIXEL_DEPTH;
  MAX_COLORBOX = 14;

  Max_Threads=64;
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


type
  TAddFunc = function(a, b: Integer): Integer;stdcall;



   DWord = Cardinal;
  PDWORD = ^DWORD;
  TColor = Integer;

  PByteArray = ^TByteArray;
  TByteArray = array[0..$FFFFFF] of Byte;

  PCharArray = ^TCharArray;
  TCharArray = array[0..$FFFFFF] of Char;

  PKernel_Header=^TKernel_Header;
  TKernel_Header=Record
    Address:Cardinal;
    Size:Cardinal;
  end;

  PRectangle = ^TRectangle;
  TRectangle = packed record
    Left,Top,Width, Height: Integer;
  end;

  type
  PFont = ^TFont;
  TFont = record
    Width, Height: Integer;     // Karakterin geniþliði ve yüksekliði (örn: 8x15)
    BytesPerRow: Integer;
    Data: PByteArray;           // Her karakterin bitmap verisi (256 karakter * Height byte)
  end;

  {$I Fonts/8x8.inc}
  {$I Fonts/8x16.inc}
 // {$I Fonts/16x32.inc}

  type
  TCity = record
    Name: String[11];
    UTCOffset: Integer;
  end;

  const
  Cities: array[0..3] of TCity = (
    (Name: 'Istanbul'; UTCOffset: +3),
    (Name: 'London';   UTCOffset:  0),
    (Name: 'Tokyo';    UTCOffset: +9),
    (Name: 'New York'; UTCOffset: -5)
  );


 const
  TFontList: array[0..1] of TFont = (
    (Width: 8; Height: 8;BytesPerRow:1; Data: @Font_8x8),
    (Width: 8; Height: 16;BytesPerRow:1; Data: @Font_8x16)
   // (Width: 16; Height: 32;BytesPerRow:2; Data: @Font_16x32)
  );

  type
  PThreadHook=^TThreadHook;
  TThreadHook = procedure() of Object;
  TThreadHookArray = array[0..Max_Threads] of TThreadHook;

  PObjectThread=^TObjectThread;
  TObjectThread=packed record
     ID:Integer;
     framebuffer:LongWord;
     ThreadHook:TThreadHook;
  end;



  type
  TBMPHeader = packed record
    Signature: Word;          // 2 byte -> 'BM' (0x4D42) olmalý
    FileSize: Cardinal;       // 4 byte -> BMP dosyasýnýn toplam boyutu
    Reserved: Cardinal;       // 4 byte -> Genellikle sýfýr
    DataOffset: Cardinal;     // 4 byte -> Piksel verisinin baþlangýç adresi
    HeaderSize: Cardinal;     // 4 byte -> Genellikle 40 (BITMAPINFOHEADER için)
    Width: Integer;           // 4 byte -> Resmin geniþliði (pixel cinsinden)
    Height: Integer;          // 4 byte -> Resmin yüksekliði (pozitif/negatif olabilir)
    Planes: Word;             // 2 byte -> Her zaman 1 olmalý
    Bits: Word;               // 2 byte -> Renk derinliði (1, 4, 8, 16, 24, 32 bit)
    Compression: Cardinal;    // 4 byte -> Sýkýþtýrma türü (0 = BI_RGB, sýkýþtýrma yok)
    ImageSize: Cardinal;      // 4 byte -> Görüntü veri boyutu (sýkýþtýrma varsa önemli)
    XPixelsPerMeter: Integer; // 4 byte -> Yatay çözünürlük (ppm)
    YPixelsPerMeter: Integer; // 4 byte -> Dikey çözünürlük (ppm)
    ColorsUsed: Cardinal;     // 4 byte -> Renk paletindeki kullanýlan renk sayýsý
    ColorsImportant: Cardinal;// 4 byte -> Önemli olan renk sayýsý (genellikle 0)
  end;
  PBMPHeader = ^TBMPHeader;

 

 type
   TMsgDlgType = (mtInformation, mtConfirmation, mtError, mtWarning);
   TMsgDlgBtn = (mbYes, mbNo, mbCancel, mbOk);
   TMsgDlgBtns = set of TMsgDlgBtn;


 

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



  TMsgDlgCallBack = procedure(Sender:PObject;Msg:PChar;Button: TMsgDlgBtn)of object;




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
    procedure Show(Form:PForm);
    procedure Close(Form:PForm);
    procedure Minimized(Form:PForm);
    procedure Maximized(Form:PForm);
    procedure MouseDown(Form:PForm;X, Y: Integer; IsActive: Boolean);
    procedure MouseMove(Form:PForm;X, Y: Integer; IsActive: Boolean);
    procedure MouseUp(Form:PForm;X, Y: Integer; IsActive: Boolean);
    procedure CloseFormHandler(Sender:PObject;X, Y: Integer; IsActive: Boolean);
    procedure MaximizeFormHandler(Sender:PObject;X, Y: Integer; IsActive: Boolean);
    procedure MinimizeFormHandler(Sender:PObject;X, Y: Integer; IsActive: Boolean);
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

  PButton=^TButton;
  TButton = object(TComponent)
   public
      procedure Paint(Sender:PObject;X, Y: Integer);
  end;


  

  PEdit=^TEdit;
  TEdit=Object(TComponent)
  public
   Text:String[29];
   procedure KeyDown(Sender:PObject;Key:Char);
   procedure MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
   procedure Paint(Sender:PObject;X, Y: Integer);
   procedure SetText(Value:PChar);
 end;

  PValEdit=^TValEdit;
  TValEdit=Object(TComponent)
  public
   Text:String[11];
   Value:Integer;
   procedure KeyDown(Sender:PObject;Key:Char);
   procedure MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
   procedure Paint(Sender:PObject;X, Y: Integer);
 end;

  PMemo=^TMemo;
  TMemo=Object(TComponent)
  public
   Text: array[0..TEXT_HEIGHT - 1, 0..TEXT_WIDTH - 1] of Char;
   CursorX, CursorY: Integer;
   TextHeight: Integer;
   procedure KeyDown(Sender:PObject;Key:Char);
   procedure MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
   procedure Paint(Sender:PObject;X, Y: Integer);
   procedure ScrollUp;
   procedure Resize(NewHeight: Integer);
 end;


 PListBox=^TListBox;
 TListBox=Object(TComponent)
 public
  Lines: array[0..LINE_COUNT] of array[0..LINE_TEXT_COUNT] of Char;  // 256 satýr, her satýr 64 karakter
  LineCount: Integer;
  SelectedIndex: Integer;
  ScrollOffset: Integer; // Yeni alan

  Procedure AddString(Str:PChar);
  procedure Paint(Sender:PObject; X, Y: Integer);
  procedure MouseDown(Sender:PObject;X, Y: Integer; IsActive: Boolean);
  procedure KeyDown(Sender:PObject;Key:Char);

  procedure ScrollUp;
  procedure ScrollDown(VisibleLines: Integer);

 end;

 PTerminal=^TTerminal;
 TTerminal=Object(TComponent)
 public
   Text: array[0..TEXT_HEIGHT - 1, 0..TEXT_WIDTH - 1] of Char;
   CursorX, CursorY: Word;
   TextHeight: Integer;
   procedure KeyDown(Sender:PObject;Key:Char);
   procedure MouseDown(Sender:PObject;X, Y: Integer; IsActive: Boolean);
   procedure Paint(Sender:PObject; X, Y: Integer);
   procedure ScrollUp;
   procedure ClearScreen;
   procedure Resize(NewHeight: Integer);
   procedure PrintChar(X, Y: Integer; C: Char);
   procedure PrintStr(X, Y: Integer; Str: PChar);
 end;


 PHeader=^THeader;
 THeader=Object(TComponent)
 public
   procedure MouseDown(Sender:PObject;X, Y: Integer; IsActive: Boolean);
   procedure Paint(Sender:PObject;X, Y: Integer);
 end;

 PStatusBar=^TStatusBar;
 TStatusBar=Object(TComponent)
 public
   procedure MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
   procedure Paint(Sender:PObject;X, Y: Integer);
 end;

 PLabel=^TLabel;
 TLabel=Object(TComponent)
 public
   procedure Paint(Sender:PObject;X, Y: Integer);
 end;

 PCheckBox=^TCheckBox;
 TCheckBox=Object(TComponent)
 public
   Checked:Boolean;
   procedure MouseDown(Sender:PObject;X, Y: Integer; IsActive: Boolean);
   procedure Paint(Sender:PObject;X, Y: Integer);
 end;


 PComboBox=^TComboBox;
 TComboBox=Object(TComponent)
 public
    Lines: array[0..LINE_COUNT] of array[0..LINE_TEXT_COUNT] of Char;  // 256 satýr, her satýr 64 karakter
    LineCount: Integer;
    SelectedIndex: Integer;
    Checked:Boolean;
    ScrollOffset: Integer;
    procedure MouseDown(Sender:PObject;X, Y: Integer; IsActive: Boolean);
    procedure MouseMove(Sender: PObject; X, Y: Integer; IsActive: Boolean);
    procedure Paint(Sender:PObject;X, Y: Integer);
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
   procedure Paint(Sender:PObject;X, Y: Integer);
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
   procedure Paint(Sender:PObject; X, Y: Integer);
   procedure MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
   procedure MouseMove(Sender:PObject; X, Y: Integer; IsActive: Boolean);
   procedure MouseUp(Sender:PObject; X, Y: Integer; IsActive: Boolean);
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
     procedure Paint(Sender:PObject; X, Y: Integer);
     procedure MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
     procedure MouseMove(Sender:PObject; X, Y: Integer; IsActive: Boolean);
     procedure MouseLeave(Sender: PObject; X, Y: Integer);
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
    procedure Paint(Sender: PObject; X, Y: Integer);
    procedure MouseMove(Sender: PObject; X, Y: Integer; IsActive: Boolean);
    procedure MouseDown(Sender: PObject; X, Y: Integer; IsActive: Boolean);
    procedure MouseLeave(Sender: PObject; X, Y: Integer);
  end;

  PPaintBox=^TPaintBox;
  TPaintBox=Object(TComponent)
  public
    PaintColor:TColor;
    IsMove:Boolean;
    Pixels:array[0..PIXEL_SIZE-1] of Byte;
    procedure SetPixel(x, y: Integer; C: TColor = clWhite);
    procedure FillRect(X,Y,W,H:Integer; C:TColor);
    procedure MouseUp(Sender:PObject; X, Y: Integer; IsActive: Boolean);
    procedure MouseMove(Sender: PObject; X, Y: Integer; IsActive: Boolean);
    procedure MouseDown(Sender:PObject; X, Y: Integer; IsActive: Boolean);
    procedure Paint(Sender:PObject;X, Y: Integer);
  end;


   TMessages = object
   Private
      Msg: PChar;
      Form1:PForm;
      Edit1:PEdit;
      CallBack:TMsgDlgCallBack;
      procedure Paint(Sender:PObject; X, Y: Integer);
      procedure BtnClick(Sender: PObject; X, Y: Integer; IsActive: Boolean);
   public
      procedure ShowMessage(AMsg: PChar; DlgType: TMsgDlgType=mtInformation; Buttons: TMsgDlgBtns=[mbCancel]);
      procedure ShowMessageDlg(ACallBack:TMsgDlgCallBack;AMsg: PChar; DlgType: TMsgDlgType; Buttons: TMsgDlgBtns);
      procedure InputBox(ACallBack:TMsgDlgCallBack;AMsg: PChar; DlgType: TMsgDlgType; Buttons: TMsgDlgBtns);
   end;




  

type
  TInit = Procedure()of Object;
  PDesktop = ^TDesktop;
  TDesktopCallBack = procedure(Sender:PDesktop);
  PInit=^TInit;


  TDesktop = record
     Next, Previous: PDesktop;
     Active:Boolean;
     Desktop:Boolean;
     Caption:PChar;
     StartX, StartY: SmallInt;
     TargetX, TargetY: SmallInt;
     CurrentSize: SmallInt;
     TargetSize: SmallInt;
     Icon:LongWord;
     OnInit:TInit;
     CallBack:TDesktopCallBack;
   end;


  TForm_Init =procedure ();



const
  MaxPacketSize = 1518; // Maximum size of IP packet
  MAX_ARP_TABLE_SIZE = 512;

type

  TMacAddress = array[0..5] of Byte;
  TIPAddress = array[0..3] of Byte;


  PEthernetHeader=^TEthernetHeader;
  TEthernetHeader = packed record
    DstMAC: TMacAddress;
    SrcMAC: TMacAddress;
    EthType: Word;
  end;

  TIPHeader = packed record
    VerIHL: Byte;
    TypeOfService: Byte;
    TotalLength: Word;
    Identification: Word;
    FlagsFragmentOffset: Word;
    TTL: Byte;
    Protocol: Byte;
    HeaderChecksum: Word;
    SrcIP: LongWord;
    DestIP: LongWord;
  end;

  TUDPHeader = packed record
    SrcPort: Word;
    DestPort: Word;
    Length: Word;
    Checksum: Word;
  end;


type
  TTCPHeader = packed record
    SrcPort: Word;
    DestPort: Word;
    SeqNum: LongWord;
    AckNum: LongWord;
    DataOffset: Byte;
    Flags: Byte;
    Window: Word;
    Checksum: Word;
    UrgentPointer: Word;
  end;


  type
  PDHCPPacket=^TDHCPPacket;

  TDhcpPacket = packed record
    Op: Byte;
    Htype: Byte;
    Hlen: Byte;
    Hops: Byte;
    Xid: LongWord;
    Secs: Word;
    Flags: Word;
    CiAddr: LongWord;
    YiAddr: LongWord;
    SiAddr: LongWord;
    GiAddr: LongWord;
    ChAddr: array[0..15] of Byte;
    Sname: array[0..63] of Byte;
    FileName: array[0..127] of Byte;
    MagicCookie: LongWord;
    Options: array[0..311] of Byte; // DHCP Options
  end;

type

  PArpPacket=^TArpPacket;
  TArpPacket = packed record
    HardwareType: Word;
    ProtocolType: Word;
    HardwareSize: Byte;
    ProtocolSize: Byte;
    Opcode: Word;
    SrcMAC: TMacAddress;
    SrcIP: TIPAddress;
    DstMAC: TMacAddress;
    DstIP: TIPAddress;
  end;

  TArpTableEntry = record
    IpAddr: TIPAddress;
    MacAddr: TMacAddress;
  end;






 {
   THook = procedure();

  type
  PRTL8139Dev = ^TRTL8139Dev;
  TRTL8139Dev = Record
    Active: Boolean;
    mac_addr: array[0..5] of Byte;
    ParsePacket:procedure(Data:array of byte;Size:Integer);
    RegisterISR:Procedure (irqnum:Byte; ISRHook:THook);
    SendPacket: procedure (data:PByteArray; len:Integer);
    Init : function(VAR RTL8139Dev1:PRTL8139Dev):Boolean;
  end;}
  




 type
  THandleTCPPacket = procedure(Const TCPHeader: TTCPHeader;Packet:array of Byte ;PacketLen:Integer) of Object;
  TConnect = procedure(IPHeader:TIPHeader;TCPHeader: TTCPHeader)of Object;
  TDisconnect = procedure(TCPHeader: TTCPHeader)of Object;

 type
  PSocket=^TSocket;
  TSocket =record
    Next:PSocket;
    Client:Boolean;
    Active: Boolean;
    IP: LongWord;
    Port: Word;
    HandleTCPPacket: THandleTCPPacket;
    Connect:TConnect;
    Disconnect:TDisconnect;
  end;



 // Yüklü görüntülerin takibi (çift baðlantýlý liste)
type
  PImageNode = ^TImageNode;
  TImageNode = record
    FileName:array[0..39] of Char;
    Base: Pointer;
    Size: DWORD;
    Next: PImageNode;
    Prev: PImageNode;
  end;
var
  ImageListHead: PImageNode = nil;




type
  physical_addr = Cardinal;

  procedure loader;forward;
  procedure Main(); forward;
  procedure loader_end();
  procedure Cls(C: TColor); forward;
  function Vesa_Init():Boolean; forward;

  procedure RegisterThread(callback: TThreadHook);forward;
  procedure PaintTaskBar(); forward;
  procedure DrawIcon(X,Y:Integer;Buffer:PByteArray);  forward;
  function AddButton(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PButton;forward;
  function AddHeader(Parent: PForm; Caption: PChar; X, Y, W, H: Integer; Color: TColor): PHeader;forward;
  function AddForm(Caption:PChar;Width:Integer=640;Height :Integer= 480;Color:TColor =clBtnFace ;
           Buttons: TFormButtons = [fbClose];BorderStyle:TBorderStyle=bsWindow): PForm; forward;



  procedure HandleArpPacket(EthernetHeader: TEthernetHeader;Packet: array of byte; Len: Integer); forward;


// procedure DhcpHandlePacket(const Packet: TDhcpPacket);forward;
 

  function htonl(hostlong: LongWord): LongWord; forward;
  function ntohl(Value: LongWord): LongWord; forward;
  function htons(hostshort: Word): Word;forward;
  function ntohs(netshort: Word): Word;forward;

  function IPPCharToLongWord(ip: pchar): LongWord; forward;
  function PCharToPort(p: pchar): Word; forward;

  function FindSocket(Port: Word): PSocket; forward;
  procedure ParsePacket(Data:array of byte;Size:Integer);forward;


    function FindImage(FileName: PChar): PImageNode;forward;
    procedure UnloadImage(Address: Pointer);forward;

     function MemAlloc(ARequestedMemory: Integer): Pointer; forward;
     procedure FreeMem(AMemoryAddress: Pointer; AMemoryLength: Integer); forward;


 var
   TaskBarIcon:SmallInt=0;
   DrawTransparent:Boolean;
    ThreadHooks: TThreadHookArray;



   Kernel_Header:TKernel_Header;
   f: file;
   fsize: cardinal;
   fnc: pointer;
   Test:array of byte;
   
    DesktopLeft, DesktopTop: Integer;
  NumColumns, NumRows: Integer;

   Messages:TMessages;
   RootDesktop: PDesktop=Nil;
   ScreenWidth, ScreenHeight: Integer;
   IsIconOpen:Boolean=True;
   MaxSize:LongWord=0;
   PathClick:Boolean=False;
   BaseAddr:Cardinal=$20000;

   SelectedCity: Integer = 0;



   FreeMemory:LongWord;

  ArpTable: array[0..MAX_ARP_TABLE_SIZE - 1] of TArpTableEntry;
  ArpTableSize: Integer = 0;
  ArpTableCurr: Integer = 0;

  BroadcastMacAddress: TMacAddress = ($ff, $ff, $ff, $ff, $ff, $ff);

   // RTL8139Dev:PRTL8139Dev;
   // RTL8139ModuleEntry: TRTL8139ModuleEntry;








  msgint:Integer=0;
  msgint1:Integer=0;

   msg:pchar=' ';

   syscolor:TColor=clPurple;

   SocketList: PSocket = nil; //





implementation

 

  
procedure loader();
asm
  mov esp, $9000                          // esp'yi kernel_stack_top olarak ayarla
  call Main
  cli
  hlt 
end;



 {$L addstr.obj}




function  addstr():integer;cdecl;external;






{$I Interrupts/Ports.inc}
{$I Systems/Systems.inc}



procedure WriteLnInt(str:Integer);
begin
 msgint:=str;
end;

procedure WriteLnInt1(str:Integer);
begin
 msgint1:=str;
end;


procedure WriteLn(str:pchar);
begin
 msg:=str;
end;

procedure WriteLn1(str:pchar);
begin
 msg:=str;
end;





procedure RemoveLastFolder(var CurrentPath:array of Char);
var
  LastSlash: PChar;
begin
  // Eðer zaten kök dizindeysek (örneðin 'C:\') daha fazla geri gitme
  if StrLen(CurrentPath) <= 3 then Exit;

  // Son '\' karakterini bul
  LastSlash := StrRScan(CurrentPath, '\');

  if LastSlash <> nil then
  begin
    // Önceki '\' karakterini bul
    repeat
      Dec(LastSlash);
    until (LastSlash^ = '\') or (LastSlash = @CurrentPath[0]);

    // Son '\' iþaretini string bitiþi yap
    LastSlash^ := #0;

    // Yeni dizine '\' ekleyerek tamamla (örneðin 'C:\Temp' › 'C:\')
    StrCat(CurrentPath, '\');
  end;
end;

procedure UpdatePath(var CurrentPath:array of Char;NewFolder: PChar);
begin
  // Eðer üst klasöre çýkýlacaksa
  if (StrComp(NewFolder, '..') = 0) then
  begin
    // Son '\' karakterini bulup sil
    if StrLen(CurrentPath) > 3 then
    begin
      StrRScan(CurrentPath, '\')^ := #0;
      StrCat(CurrentPath, '\'); // Sonuna '\' ekle
    end;
  end
  else
  begin
    // Yeni klasörü yola ekle
    StrCat(CurrentPath, NewFolder);
    StrCat(CurrentPath, '\'); // Sonuna '\' ekle
  end;
end;

{$I Interrupts/gdt.inc}
{$I Interrupts/idt.inc}
{$I Interrupts/Intr32.inc}
{$I Interrupts/Pit.inc }
{$I Systems/Memory.inc}

{$I Devices/Vesa.inc}
{$I Devices/Fat32.inc}
//{$I Module/Module.inc}
{$I Systems/IniFile.inc}
//{$I Heap.inc}
{$I Systems/Forms.inc}
{$I Devices/Keyboard.inc}
{$I Devices/Mouse.inc}
{$I Interrupts/Pci.inc}

{$I Systems/ExeFile.inc}


{$I Network/ne2000.inc}
{$I Network/RTL8139.inc}
{$I Network/NetWork.inc}

{$I Network/Http.inc}
{$I Network/UDP.inc}
{$I Network/TCP.inc}
//{$I Network/dhcp.inc}

{$I Systems/Components.inc}
{$I Systems/Applications.inc}

{$I Systems/SystemFuncs.inc}


//{$I App/Sys.inc}



 
procedure DrawIcon(X,Y:Integer;Buffer:PByteArray);
var
  I, J: Word;
  bmpRec: PBMPHeader;
  BytesRead :Integer;
  framebuffer: PByteArray;
  Backbuffer: PByteArray;
  Bits: Integer;
begin

  bmpRec:= PBMPHeader(Buffer);
  Bits := bmpRec.Bits div 8;

  for J := bmpRec^.Height - 1 downto 0 do
  begin
    Backbuffer := @Buffer[SizeOf(TBMPHeader)+((0 + J) * bmpRec^.Width + 0) *Bits];
    framebuffer:= @Screen_Buffer[((Y + ((bmpRec^.Height - 1) - J)) * SCREEN_WIDTH + X)* SCREEN_DEPTH];

      for I := 0 to bmpRec.Width - 1 do
      begin
        if ((Backbuffer[I *  Bits] <> $FF) and (Backbuffer[(I *  Bits) + 1] <> $00) and (Backbuffer[(I *  Bits) + 2] <> $FF)) then
        begin
          framebuffer[I * SCREEN_DEPTH] := Backbuffer[I * Bits];
          framebuffer[(I * SCREEN_DEPTH) + 1] := Backbuffer[(I * Bits) +1];
          framebuffer[(I * SCREEN_DEPTH) + 2] := Backbuffer[(I * Bits)+2 ];
        end;
      end;
    end;
end;


procedure PaintTaskBar();
var
  X, Y, I, J, TotalWidth, StartX: Integer;
  IconSize: Integer;
  Spacing: Integer;
  AppCount: Integer;
  Current: PForm;
begin
  AppCount := 0;
  Current := Head;

  while Current <> nil do
  begin
    if ((Current^.Visible or Current^.IsTaskBar)) and (Current^.BorderStyle=bsWindow)  then
       Inc(AppCount);
    Current := Current^.Next;
  end;

  if AppCount = 0 then Exit;

  IconSize := 48;
  Spacing := 10;
  TotalWidth := (AppCount * IconSize) + ((AppCount - 1) * Spacing);
  StartX := (SCREEN_WIDTH - TotalWidth) div 2;
  Y := SCREEN_HEIGHT - 50;
  J := 0;

  Current := Head;
  while Current <> nil do
  begin
    if ((Current^.Visible or Current^.IsTaskBar)) and (Current^.BorderStyle=bsWindow) then
    begin

      Current^.TaskBarX:=StartX + (J * (IconSize + Spacing));
      Current^.TaskBarY:=Y;

       if   ActiveForm=Current then
         DrawRect(Current^.TaskBarX-2 , Current^.TaskBarY-2,52,52, clBlack);

       DrawIcon(StartX + (J * (IconSize + Spacing)), Y, PByteArray(FindFileAddr(RootFile,Current^.IconFileName)));
       Inc(J);

    end;

    Current := Current^.Next;
  end;
end;








procedure InitMemory;
begin
  // Diyelim ki 16 MB'dan sonra 1 MB alan ayýrdýk
 // MemInit(Pointer($01000000), 1024 * 1024); // 1 MB heap
end;





procedure Write2Digit(X, Y: Integer; N: Byte; Color: TColor = clWhite);
begin
  if N < 10 then
  begin
    WriteChar(X, Y, '0', Color);
    WriteChar(X + FONT_WIDTH, Y, Chr(Ord('0') + N), Color);
  end
  else
  begin
    WriteChar(X, Y, Chr(Ord('0') + (N div 10)), Color);
    WriteChar(X + FONT_WIDTH, Y, Chr(Ord('0') + (N mod 10)), Color);
  end;
end;

procedure PrintTimeAndDate;
var
  H, M, S, D, Mo, Y: Byte;
  X, YPos: Integer;
  City: TCity;
begin
  City := Cities[SelectedCity];

  // CMOS'tan zaman al
  S := BCDToBin(ReadCMOS($00));
  M := BCDToBin(ReadCMOS($02));
  H := BCDToBin(ReadCMOS($04));
  D := BCDToBin(ReadCMOS($07));
  Mo := BCDToBin(ReadCMOS($08));
  Y := BCDToBin(ReadCMOS($09));

  // UTC farký uygula
  H := (H + City.UTCOffset + 24) mod 24;

  X := SCREEN_WIDTH - 75;
  YPos := SCREEN_HEIGHT - 20;

  DrawRect(X-10, SCREEN_HEIGHT-45, 77, 40, clGray);

  // Ekrana yaz
  WriteStr(X, YPos - FONT_HEIGHT*2 , @City.Name[1],clWhite);
  Write2Digit(X, YPos - FONT_HEIGHT, H);
  WriteChar(X + 2 * FONT_WIDTH, YPos - FONT_HEIGHT, ':');
  Write2Digit(X + 3 * FONT_WIDTH, YPos - FONT_HEIGHT, M);
  WriteChar(X + 5 * FONT_WIDTH, YPos - FONT_HEIGHT, ':');
  Write2Digit(X + 6 * FONT_WIDTH, YPos - FONT_HEIGHT, S);

  Write2Digit(X, YPos, D);
  WriteChar(X + 2 * FONT_WIDTH, YPos, '.');
  Write2Digit(X + 3 * FONT_WIDTH, YPos, Mo);
  WriteChar(X + 5 * FONT_WIDTH, YPos, '.');
  Write2Digit(X + 6 * FONT_WIDTH, YPos, Y);
end;


procedure AddDesktop(var Head: PDesktop; NewDesktop: PDesktop);
var
  Current: PDesktop;
begin
  if Head = nil then
  begin
    Head := NewDesktop;
    Exit;
  end;

  Current := Head;
  while Current^.Next <> nil do
    Current := Current^.Next;

  Current^.Next := NewDesktop;
  NewDesktop^.Previous := Current;
end;


function FindDesktop(Head: PDesktop; const Name: PChar): PDesktop;
begin
  while Head <> nil do
  begin
    if StrComp(Head^.Caption, Name) = 0 then
    begin
      Result:=(Head);
      Exit;
    end;
    Head := Head^.Next;
  end;
  Result := nil;
end;


function CountDesktops(Head: PDesktop): Integer;
var
  Count: Integer;
  Current: PDesktop;
begin
  Count := 0;
  Current := Head;

  while Current <> nil do
  begin
    Inc(Count);
    Current := Current^.Next;
  end;

  Result := Count;
end;


procedure CreateDesktop(var Head: PDesktop;Caption:PChar;Init:TInit;Icon:PChar;Desktop:boolean=True;CallBack:TDesktopCallBack=nil);
var
  Result:PDesktop;
begin
  Result:=nil;
  Result := PDesktop(MemAlloc(SizeOf(TDesktop)));
  if Result<> nil then
  begin
    Result^.Next := nil;
    Result^.Previous := nil;
    Result^.Active := False;
    Result^.OnInit:=Init;
    Result^.Icon := FindFileAddr(RootFile,Icon);
    Result^.Caption:=Caption;
    Result^.Desktop:=Desktop;
    Result^.CallBack:=CallBack;

    AddDesktop(Head,Result);
  end;
end;




procedure InitDesktopLayout(Head: PDesktop);
var
  IconSpacing,Spacing, i, j: Integer;
  NumColumns, NumRows: Integer;
  D: PDesktop;
  DesktopLeft, DesktopTop: Integer;
  AltLeft, AltTop: Integer;
begin
  IconSpacing := 60;
  Spacing := 10;
  NumColumns := 5;

  // Ortadaki desktop ikonlarýnýn konumu
  DesktopLeft := ((Screen_Width - 640) div 2) + 50;
  DesktopTop := ((Screen_Height - 480) div 2) + 50;

  // Alt sol köþe dizimi için baþlangýç
  AltLeft := 30;  // ekranýn solundan biraz boþluk
  AltTop := Screen_Height - 50; // ekranýn altýndan yukarý doðru gideceðiz

  i := 0;  // Desktop=True sayaç
  j := 0;  // Desktop=False sayaç

  D := Head;
  while D <> nil do
  begin
    D^.TargetSize := 48;
    D^.CurrentSize := 10;
    D^.StartX := Screen_Width - 5;
    D^.StartY := Screen_Height - 5;

    if D^.Desktop then
    begin
      // Ortaya hizala
      D^.TargetX := DesktopLeft + ((i mod NumColumns) * (D^.TargetSize + IconSpacing));
      D^.TargetY := DesktopTop + ((i div NumColumns) * (D^.TargetSize + IconSpacing));
      Inc(i);
    end
    else
    begin
      // Sol alt köþeye hizala, satýr sayýsýna göre yukarý çýk
      D^.TargetX := AltLeft + ((j mod NumColumns) * (D^.TargetSize + Spacing));
      D^.TargetY := AltTop - ((j div NumColumns) * (D^.TargetSize + Spacing));
      Inc(j);
    end;

    D := D^.Next;
  end;
end;






procedure PaintDesktop(Head: PDesktop; MouseX, MouseY: Integer; IsMouseDown: Boolean);
var
  x, y, Size, TextWidth: Integer;
  D: PDesktop;
  i:integer;
begin
  DrawTransparentRect((SCREEN_WIDTH-640) div 2, (SCREEN_HEIGHT-480) div 2, 640, 480, clBlack, 100);
  i:=20;
  D := Head;
  while D <> nil do
  begin
    size := D^.CurrentSize;
    x := D^.StartX + ((D^.TargetX - D^.StartX) * size div D^.TargetSize);
    y := D^.StartY + ((D^.TargetY - D^.StartY) * size div D^.TargetSize);
    TextWidth := StrLen(D^.Caption) * 8;

     if (MouseX >= D^.TargetX) and (MouseX < D^.TargetX + 60) and
        (MouseY >= D^.TargetY) and (MouseY < D^.TargetY + 60) and
        (D^.Icon<>0) then
     begin
         DrawRect(x-3, y-3, size+6, size+6,clBtnFace);
     end;



    if (X=D^.TargetX) and (Y=D^.TargetY) Then
    begin

      if D^.Icon<>0 then
      begin
         DrawIcon(X,Y,PByteArray(D^.Icon));
         WriteStr(X + (48 div 2) - (TextWidth div 2), Y + 48 + 8,D^.Caption,clWhite);
      end;
      //else
       // DrawRect(x, y, size, size,clGray);
    end
    else
        DrawRect(x, y, size, size,clGray);

    if IsIconOpen then
    begin

      if D^.CurrentSize < D^.TargetSize then
         D^.CurrentSize := D^.CurrentSize + 1;

      end
      else
      begin
        if D^.CurrentSize > 10 then
           D^.CurrentSize := D^.CurrentSize - 1;
      end;


    D := D^.Next;
  end;
end;




procedure DesktopCallBack(Sender:PDesktop);
begin
   Messages.ShowMessageDlg(DesktopForm.MsgDlgCallBack,'Bilgisayari kapat', mtInformation, [mbYes, mbNo]);
end;


procedure Desktop_Init();
begin
   CreateDesktop(RootDesktop,'Home form ',HomeForm1.Init,'Home.bmp');


   CreateDesktop(RootDesktop,'My Computer',DirForm1.Init,'Save.bmp');
   CreateDesktop(RootDesktop,'Test form ',TestForm1.Init,'Folder.bmp');

   CreateDesktop(RootDesktop,'Applications',AppForm1.Init,'Terminal.bmp');


   CreateDesktop(RootDesktop,'Pictures',PictureForm1.Init,'Image.bmp');
   PictureForm1.SetPath('Home\Pictures');

   CreateDesktop(RootDesktop,'Settings',Settings1.Init ,'Setting.bmp');
   CreateDesktop(RootDesktop,'TCP Client',TCPClinetForm1.Init,'Mail.bmp');
   CreateDesktop(RootDesktop,'TCP Server',TCPServerForm1.Init,'Mail.bmp');
   CreateDesktop(RootDesktop,'Http Server',TNetWorkForm1.Init,'Mail.bmp');


   CreateDesktop(RootDesktop,'Start',nil,'Home.bmp',False,DesktopCallBack);
   CreateDesktop(RootDesktop,'Start',nil,'Setting.bmp',False,DesktopCallBack);


   InitDesktopLayout(RootDesktop);
end;


procedure RegisterThread(callback: TThreadHook);
var
  I: Integer;
begin
  I := 0;
  while (Assigned(ThreadHooks[i])) and (i < Max_Threads) do
  begin
    i := i + 1;
  end;
  if i <= Max_Threads then
  begin
    ThreadHooks[i] := callback;
  end;
end;

procedure Thread_handler();
var
  I: Integer;
begin
  for I := 0 to Max_Threads do
  begin
    if Assigned(ThreadHooks[I]) then
      ThreadHooks[I]();
  end;
end;

procedure Main();
var
  ShowWelcome: Boolean;
  StartTime, CurrentTime: LongWord;
  BarWidth:Integer;

  FileStream:TFile;
  Buffer:PByteArray;


   Regs: TReg32;
   key:Byte;

   funct1:procedure();
   AddFunc: TAddFunc;
   i:integer;

   DLLBase: DWORD;
  Proc: Pointer;
begin

 Gdt_init();
 Idt_init();
 Vesa_Init();
 Pid_init();
 pci_init();
 Memory_Init();
 Fat32_Init();
 Mouse_init();
 Keyboard_Init();
 Desktop_Init();
// Module_init();
 RTL8139_init();
 NE2000_Init();
 InitMemory();




 InitKernelFunctions;





 RegisterISR($80, @SyscallHandler80);

 FreeMemory:=GetFreeMemoryAmount();

 ShowWelcome := CompareINIValue('Systems\Systems.ini','showWelcome','True');


   // DhcpDiscover();
  StartTime := GetTickCount;
  BarWidth:=0;

  OpenFile(FileStream,'WALL.BMP');
  Buffer := PByteArray(MemAlloc(FileStream.FileSize));
  ReadFile(FileStream,Buffer,FileStream.FileSize);


//   DLLBase := LoadDLLToMemory('kernel.dll');


 // AddFunc := GetProcAddressEx(DLLBase, 'Add');

 //  if Assigned(AddFunc) then
  // i:= AddFunc(55,60);

 {AddFunc:= GetProcAddress('kernel.dll','Add');

  if Assigned(AddFunc) then
   i:= AddFunc(5,60);   }

  // ParseFormData(pchar(FormData));

  while true do
  begin

      CurrentTime := GetTickCount;
    if ShowWelcome and (BarWidth< SCREEN_HEIGHT-100) then
    begin
       DrawRect(0, 0, SCREEN_WIDTH,SCREEN_HEIGHT,clPurple);
       DrawGradient(100, 620,BarWidth, 30,clBlue,clNavy, 128,false);
       Inc(BarWidth,2);

       WriteStr((SCREEN_WIDTH - (StrLen('HOSGELDINIZ') * 8)) div 2, (SCREEN_HEIGHT - 16) div 2,'HOSGELDINIZ', clWhite);
      if (CurrentTime - StartTime) > 400 then  // 3 saniye sonra geç
        ShowWelcome := False;
    end
    else
    begin

         //

   //  Cls(clBtnFace); // clPurple
    Move(Buffer[SizeOf(TBMPHeader)],Screen_Buffer[0], SCREEN_SIZE);

  // DrawGradient(0, 0, SCREEN_WIDTH,SCREEN_HEIGHT, clGray,clblack,128);


  //  DrawIcon((SCREEN_WIDTH-640) div 2,(SCREEN_HEIGHT -480) div 2,Buffer);


  //  WriteStr(50,40,IntToStr(FreeMemory),clBlack);
   //   WriteStr(50,50,IntToStr(GetFreeMemoryAmount),clBlack);
   // WriteStr(50,60,IntToStr(FreeMemory-GetFreeMemoryAmount),clBlack);

    WriteStr(50,100,PChar(IntToStr(GetTotalMemory)),clBlack);
    WriteStr(50,110,PChar(IntToStr(CountForms)),clBlack);


     WriteStr(50,150,PChar(IntToStr(i)),clBlack);
  
  // PutChar8x16(10,10,'E',clBlack);

 // WriteStr(10,40,msg,clBlack,1);

    DrawTransparentRect(0,SCREEN_HEIGHT-50, SCREEN_WIDTH,50,clBlack,100);
     PaintTaskBar();

    PaintDesktop(RootDesktop,Mouse_State.X, Mouse_State.Y,Mouse_State.IsMouseDown);


  if Head<> nil then
      PaintForms();


 // Thread_handler();

  
     PrintTimeAndDate;
  

   //  WriteInt(10,10,CountDesktops(RootDesktop),clBlack);
    WriteStr(10,200,msg,clblack);

  //  WriteInt(10,100,i,clBlack);


     Mouse_Draw(Mouse_State.X, Mouse_State.Y);

     end;
     Move(Screen_Buffer[0], Pointer(Vesa_Info.PhysBasePtr)^, SCREEN_SIZE);
  end;
end;






procedure loader_end();
const
  Kernel_End:array[0..1] of byte=(1,1);
begin
   assignfile(f,'kernel.bin');
   rewrite(f,1);
   fnc := @loader;
   fsize := (cardinal(@Kernel_End) - cardinal(@loader));//
   Kernel_Header.Address:=cardinal(@loader);
   Kernel_Header.Size:=fsize;
   blockwrite(f, Kernel_Header,SizeOf(TKernel_Header));
   blockwrite(f, fnc^, fsize);
   closefile(f);
end;



initialization

  loader_end();


end.

