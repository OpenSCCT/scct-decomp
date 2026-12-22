// versus_windows_viewport_open.cpp -- opens a viewport's window and gives it a render device
#include "versus_windows_viewport.h"

struct HDC__;
typedef HDC__ *HDC;
struct HIMC__;
typedef HIMC__ *HIMC;

extern "C" {
__declspec(dllimport) HWND __stdcall GetDesktopWindow();
__declspec(dllimport) HDC __stdcall GetDC(HWND Window);
__declspec(dllimport) INT __stdcall GetDeviceCaps(HDC DC, INT Index);
__declspec(dllimport) BOOL __stdcall AdjustWindowRect(RECT *Rect, DWORD Style, BOOL bMenu);
__declspec(dllimport) unsigned long __cdecl wcstoul(const TCHAR *Text, TCHAR **End, INT Base);
HIMC __stdcall ImmGetContext(HWND Window);
HIMC __stdcall ImmCreateContext();
HIMC __stdcall ImmAssociateContext(HWND Window, HIMC Context);
BOOL __stdcall ImmReleaseContext(HWND Window, HIMC Context);
}

#define FAILED(Result) ((LONG)(Result) < 0)

enum { BITSPIXEL = 12 };
enum { BLIT_Temporary = 0x02 };
enum { SHOW_ChildWindow = 0x200 };
enum { GWL_STYLE = -16 };
enum {
    WS_POPUP = 0x80000000,
    WS_CHILD = 0x40000000,
    WS_VISIBLE = 0x10000000,
    WS_CLIPSIBLINGS = 0x04000000,
    WS_CAPTION = 0x00c00000,
    WS_EX_APPWINDOW = 0x00040000
};
enum { CW_USEDEFAULT = 0x80000000 };
enum { SWP_NOACTIVATE = 0x10, SW_SHOWNOACTIVATE = 4 };
enum { DISCL_NONEXCLUSIVE = 2, DISCL_FOREGROUND = 4 };

const TCHAR *appStrfind(const TCHAR *Text, const TCHAR *Find);
inline INT appStrlen(const TCHAR *Text) { return wcslen(Text); }
inline INT appStrcmp(const TCHAR *A, const TCHAR *B) { return wcscmp(A, B); }

extern const TCHAR NoTitle[];           // L"" in zero-filled data

// Parse: reads the number that follows Match in Stream.
inline UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, DWORD &Value)
{
    TCHAR *End;
    const TCHAR *Found = appStrfind(Stream, Match);
    if (Found) {
        Found += appStrlen(Match);
        Value = wcstoul(Found, &End, 10);
        return 1;
    }
    return 0;
}

// An entry of the name table with its text, which unreal_name.h leaves out for Versus.
struct FNameEntryText : public FNameEntry {
    FNameEntry *HashNext;
    TCHAR Text[64];
};
inline const TCHAR *GetText(FName Name)
{
    return ((FNameEntryText *)FName::Names[Name.Index])->Text;
}

// Reports a failed DirectInput call; only the text's construction is left in this build.
inline void DirectInputError(FString Text, LONG Result)
{
}

// UWindowsViewport::OpenWindow: opens the window of the size and at the place asked for, inside
// the window that the command line or the caller names, or sets up drawing to memory without one.
void UWindowsViewport::OpenWindow(DWORD InParentWindow, UBOOL bTemporary, INT NewX, INT NewY,
    INT OpenX, INT OpenY)
{
    HDC DesktopDC = GetDC(GetDesktopWindow());
    GetDeviceCaps(DesktopDC, BITSPIXEL);
    UClient *Client = GetOuterUClient();

    if (NewX != -1)
        NewX = (NewX + 1) & ~1;
    if (!InParentWindow)
        Parse(GCmdLine, L"HWND=", InParentWindow);

    if (bTemporary) {
        BlitFlags = BLIT_Temporary;
        ColorBytes = 2;
        SizeX = NewX;
        SizeY = NewY;
        ScreenPointer = (BYTE *)GMalloc->Malloc(NewX * NewY * 2, L"TemporaryViewportData");
        Window->hWnd = 0;
    } else {
        BlitFlags = 0;
        FRect Area(100, 100, 100 + (NewX == -1 ? Client->WindowedViewportX : NewX),
            100 + (NewY == -1 ? Client->WindowedViewportY : NewY));
        DWORD Style;
        if (InParentWindow && (Actor->ShowFlags & SHOW_ChildWindow)) {
            Style = WS_VISIBLE | WS_CHILD | WS_CLIPSIBLINGS;
            AdjustWindowRect(Area, Style, 0);
        } else {
            Style = WS_VISIBLE | WS_CAPTION;
            AdjustWindowRect(Area, Style, 0);
        }
        INT X = OpenX == -1 ? CW_USEDEFAULT : OpenX;
        INT Y = OpenY == -1 ? CW_USEDEFAULT : OpenY;
        INT Width = Area.Max.X - Area.Min.X;
        INT Height = Area.Max.Y - Area.Min.Y;
        if (!Window->hWnd) {
            ParentWindow = (HWND)InParentWindow;
            Window->PerformCreateWindowEx(WS_EX_APPWINDOW, NoTitle, Style, X, Y, Width, Height,
                (HWND)InParentWindow, 0, hInstanceWindow);
            if (ParentWindow && (Actor->ShowFlags & SHOW_ChildWindow))
                SetWindowLongW(Window->hWnd, GWL_STYLE, WS_POPUP | WS_VISIBLE);
        } else {
            SetWindowPos(Window->hWnd, 0, X, Y, Width, Height, SWP_NOACTIVATE);
        }
        ShowWindow(Window->hWnd, SW_SHOWNOACTIVATE);
    }

    if (!RenDev && appStrcmp(GetText(Name), L"VisibiltyViewport") == 0)
        TryRenderDevice((EName)0x16, (EName)0xd2, NewX, NewY, 0);
    if (!RenDev)
        TryRenderDevice((EName)0xbf, (EName)0xc8, NewX, NewY, 1);

    if (Mouse) {
        Mouse->Unacquire();
        LONG Result = Mouse->SetCooperativeLevel(Window->hWnd,
            DISCL_NONEXCLUSIVE | DISCL_FOREGROUND);
        if (FAILED(Result))
            DirectInputError(L"Couldn't set cooperative level", Result);
        Mouse->Acquire();
    }
    if (Joystick) {
        Joystick->Unacquire();
        LONG Result = Joystick->SetCooperativeLevel(Window->hWnd,
            DISCL_NONEXCLUSIVE | DISCL_FOREGROUND);
        if (FAILED(Result))
            DirectInputError(L"Couldn't set cooperative level", Result);
        Joystick->Acquire();
    }

    RenDev->UpdateGamma(this);
    UpdateWindowFrame();

    HIMC Context = ImmGetContext(Window->hWnd);
    if (!Context) {
        Context = ImmCreateContext();
        if (Context)
            ImmAssociateContext(Window->hWnd, Context);
    } else {
        ImmReleaseContext(Window->hWnd, Context);
    }
    bInputContext = Context != 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *Address);
// The abstract class brings _purecall into the link as its last symbol. The recorder names the
// unnamed texts of this file by their distance from that symbol.
struct FDriverAbstract {
    FDriverAbstract() { Escape(this); }
    virtual void Pure() = 0;
};
struct FDriverConcrete : public FDriverAbstract {
    virtual void Pure();
};
class UDriverViewport : public UWindowsViewport {
public:
    UDriverViewport() { Escape(this); }
};
void Driver_OpenWindow()
{
    Escape(&GMalloc);
    FDriverConcrete Object;
    Escape(&Object);
    UDriverViewport Viewport;
    Escape(&Viewport);
}
