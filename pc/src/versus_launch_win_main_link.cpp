// versus_launch_win_main_link.cpp -- WinMain's callees, linked in as context for it
//
// The link gives each function a weight from the doubles that it and its callees keep on the stack.
// WinMain reaches the weight at which the link aligns its stack to eight bytes, because of three
// callees: the core's start-up, the engine's creation and the main loop. The bodies here keep what
// decides that and what decides the calling conventions. Never a unit of its own.
typedef int INT;
typedef unsigned int UINT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef double DOUBLE;
typedef float FLOAT;
typedef struct HWND__ *HWND;

extern "C" __declspec(dllimport) INT __stdcall UpdateWindow(HWND Window);

class UEngine;
class UGameEngine;

extern TCHAR GCmdLine[];
extern UBOOL GIsRunning;
extern UBOOL GIsRequestingExit;
extern DOUBLE GSecondsPerCycle;

DOUBLE appSeconds();
UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param);
void InitSplash(const TCHAR *Filename);
UGameEngine *CreateEngine();
void Escape(void *Address);

// Min, 0xf3c0.
__declspec(noinline) DOUBLE Min(DOUBLE A, DOUBLE B)
{
    return A <= B ? A : B;
}

#pragma optimize("", off)

// FAKEMATCH: the original is the start-up of the platform layer, 0xe980. Only its doubles are here:
// it is unoptimised, and it takes the smallest of several measurements of the clock.
void appPlatformInit()
{
    DOUBLE Measured = appSeconds();
    Escape(&Measured);
    GSecondsPerCycle = Min(GSecondsPerCycle, Measured);
}

#pragma optimize("", on)

// FAKEMATCH: the original is InitEngine, 0xa730. Only its unread start time and two of its calls
// are here.
__declspec(noinline) UGameEngine *InitEngine()
{
    DOUBLE StartTime = appSeconds();
    if (ParseParam(GCmdLine, L"safe")) {
        InitSplash(0);
        return 0;
    }
    UGameEngine *Engine = CreateEngine();
    Escape(Engine);
    return Engine;
}

// The main loop's object, 0x58 bytes. Tick is the recorded 0x7ef0, linked from its own file.
class FEngineLoop {
public:
    UEngine *Engine;            // +0x00
    UBOOL PumpMessages;         // +0x04
    DWORD ThreadId;             // +0x08
    void *Thread;               // +0x0c
    DOUBLE LastTime;            // +0x10
    DOUBLE TickRateTime;        // +0x18
    INT unk_20[14];

    FEngineLoop(UEngine *InEngine, UBOOL InPumpMessages);
    ~FEngineLoop();
    void Tick();
};

// FAKEMATCH: the original is the loop's constructor, 0x7c70, which this only outlines.
__declspec(noinline) FEngineLoop::FEngineLoop(UEngine *InEngine, UBOOL InPumpMessages)
    : Engine(InEngine), PumpMessages(InPumpMessages)
{
    GIsRunning = 1;
    LastTime = appSeconds();
    Escape(this);
}

// FAKEMATCH: the original is the loop's destructor, 0x8150, which this only outlines.
__declspec(noinline) FEngineLoop::~FEngineLoop()
{
    GIsRunning = 0;
    Escape(this);
}

// MainLoop, 0x8240.
void MainLoop(UEngine *Engine)
{
    FEngineLoop Loop(Engine, 1);
    while (GIsRunning && !GIsRequestingExit)
        Loop.Tick();
}

typedef struct HINSTANCE__ *HINSTANCE;
typedef struct HICON__ *HICON;
typedef struct HMENU__ *HMENU;

struct NOTIFYICONDATAW {
    DWORD cbSize;
    HWND hWnd;
    UINT uID;
    UINT uFlags;
    UINT uCallbackMessage;
    HICON hIcon;
    TCHAR szTip[64];
};
__declspec(dllimport) HICON __stdcall LoadIconX(HINSTANCE Instance, const TCHAR *Name);
extern INT (__stdcall *ShellNotifyIconW)(DWORD Message, NOTIFYICONDATAW *Data);
extern "C" int __cdecl atexit(void (__cdecl *Function)());
void __cdecl RemoveIcon();

extern UBOOL GIsClient;
extern HINSTANCE hInstance;
extern HINSTANCE hInstanceWindow;
extern NOTIFYICONDATAW NID;
extern UBOOL GNotify;

class FLogDevice {
public:
    virtual void Serialize(const TCHAR *Text, INT Event);
};
extern FLogDevice *GLogHook;

class WWindow {
public:
    virtual void Unused();
    virtual ~WWindow();
    virtual void Show(UBOOL bShow);
    HWND hWnd;
    INT PersistentName;
    INT ControlIds;
    DWORD Destroyed : 1;
    DWORD MdiChild : 1;
    WWindow *OwnerWindow;
    void PerformCreateWindowEx(DWORD ExStyle, const TCHAR *Name, DWORD Style, INT X, INT Y,
        INT Width, INT Height, HWND Parent, HMENU Menu, HINSTANCE Instance);
};
class WLogBase : public WWindow {
public:
    BYTE unk_18[0x3c - 0x18];
};
class WLog : public WLogBase, public FLogDevice {
public:
    BYTE unk_40[0x2ac - 0x40];
    UINT NidMessage;
    void OpenWindow(UBOOL bShow, UBOOL bMdi);
};

extern "C" __declspec(dllimport) HWND __stdcall CreateWindowExW(DWORD ExStyle, const TCHAR *Class,
    const TCHAR *Name, DWORD Style, INT X, INT Y, INT Width, INT Height, HWND Parent, HMENU Menu,
    HINSTANCE Instance, void *Param);
void VerifyPosition(WWindow *Window);

// FAKEMATCH: the original is WWindow::PerformCreateWindowEx, which this only outlines.
__declspec(noinline) void WWindow::PerformCreateWindowEx(DWORD ExStyle, const TCHAR *Name,
    DWORD Style, INT X, INT Y, INT Width, INT Height, HWND Parent, HMENU Menu, HINSTANCE Instance)
{
    if (PersistentName)
        VerifyPosition(this);
    hWnd = CreateWindowExW(ExStyle, L"", Name, Style, X, Y, Width, Height, Parent, Menu, Instance,
        this);
}

// FAKEMATCH: the original is WLog::OpenWindow, 0x216420, which this only outlines.
__declspec(noinline) void WLog::OpenWindow(UBOOL bShow, UBOOL bMdi)
{
    MdiChild = bMdi;
    PerformCreateWindowEx(MdiChild ? 64 : 0, L"Unreal Log Window",
        MdiChild ? 0x46cf0000 : 0x00cc0000, 0x80000000, 0x80000000, 512, 256,
        OwnerWindow ? OwnerWindow->hWnd : 0, 0, hInstance);
    Show(bShow);
    UpdateWindow(hWnd);
    GLogHook = this;
    if (!GIsClient) {
        NID.cbSize = sizeof(NID);
        NID.hWnd = hWnd;
        NID.uID = 0;
        NID.uFlags = 7;
        NID.uCallbackMessage = NidMessage;
        NID.hIcon = LoadIconX(hInstanceWindow, (const TCHAR *)128);
        NID.szTip[0] = 0;
        ShellNotifyIconW(0, &NID);
        GNotify = 1;
        atexit(RemoveIcon);
    }
}
