// versus_windows_viewport_messages.cpp -- answers the messages of a viewport's window
#include "versus_windows_viewport.h"
#include "versus_core_globals.h"

struct HIMC__;
typedef HIMC__ *HIMC;
extern "C" {
__declspec(dllimport) LONG __stdcall DefWindowProcW(HWND Window, UINT Message, UINT wParam,
    LONG lParam);
__declspec(dllimport) HWND __stdcall SetParent(HWND Window, HWND NewParent);
__declspec(dllimport) BOOL __stdcall ValidateRect(HWND Window, const RECT *Rect);
__declspec(dllimport) LONG __stdcall GetMessageTime();
__declspec(dllimport) HWND __stdcall GetDesktopWindow();
__declspec(dllimport) HWND __stdcall SetActiveWindow(HWND Window);
__declspec(dllimport) BOOL __stdcall ScreenToClient(HWND Window, POINT *Point);
__declspec(dllimport) DWORD __stdcall GetCurrentProcessId();
__declspec(dllimport) BOOL __stdcall RegisterHotKey(HWND Window, INT Id, UINT Modifiers, UINT Key);
__declspec(dllimport) BOOL __stdcall UnregisterHotKey(HWND Window, INT Id);
HIMC __stdcall ImmGetContext(HWND Window);
HIMC __stdcall ImmAssociateContext(HWND Window, HIMC Context);
BOOL __stdcall ImmReleaseContext(HWND Window, HIMC Context);
LONG __stdcall ImmGetCompositionStringW(HIMC Context, DWORD Index, void *Buffer, DWORD Size);
}

#define LOWORD(Value) ((_WORD)(Value))
#define HIWORD(Value) ((_WORD)((DWORD)(Value) >> 16))
#define MAKELONG(Low, High) ((LONG)((_WORD)(Low) | (DWORD)(_WORD)(High) << 16))

enum {
    WM_CREATE = 0x0001,
    WM_DESTROY = 0x0002,
    WM_SIZE = 0x0005,
    WM_ACTIVATE = 0x0006,
    WM_SETFOCUS = 0x0007,
    WM_KILLFOCUS = 0x0008,
    WM_PAINT = 0x000f,
    WM_ERASEBKGND = 0x0014,
    WM_CANCELMODE = 0x001f,
    WM_SETCURSOR = 0x0020,
    WM_MOUSEACTIVATE = 0x0021,
    WM_POWER = 0x0048,
    WM_DISPLAYCHANGE = 0x007e,
    WM_KEYDOWN = 0x0100,
    WM_KEYUP = 0x0101,
    WM_CHAR = 0x0102,
    WM_SYSKEYDOWN = 0x0104,
    WM_SYSKEYUP = 0x0105,
    WM_SYSCHAR = 0x0106,
    WM_IME_COMPOSITION = 0x010f,
    WM_SYSCOMMAND = 0x0112,
    WM_MOUSEMOVE = 0x0200,
    WM_LBUTTONDOWN = 0x0201,
    WM_LBUTTONUP = 0x0202,
    WM_LBUTTONDBLCLK = 0x0203,
    WM_RBUTTONDOWN = 0x0204,
    WM_RBUTTONUP = 0x0205,
    WM_MBUTTONDOWN = 0x0207,
    WM_MBUTTONUP = 0x0208,
    WM_MOUSEWHEEL = 0x020a,
    WM_XBUTTONDOWN = 0x020b,
    WM_XBUTTONUP = 0x020c,
    WM_ENTERMENULOOP = 0x0211,
    WM_EXITMENULOOP = 0x0212,
    WM_HOTKEY = 0x0312
};
enum { WA_INACTIVE = 0, WA_ACTIVE = 1 };
enum { SIZE_RESTORED = 0, SIZE_MINIMIZED = 1, SIZE_MAXIMIZED = 2 };
enum { SW_RESTORE = 9 };
enum { MA_ACTIVATE = 1 };
enum { PWR_SUSPENDREQUEST = 1, PWR_FAIL = -1 };
enum { GCS_RESULTSTR = 0x0800 };
enum {
    SC_MAXIMIZE = 0xf030,
    SC_NEXTWINDOW = 0xf040,
    SC_PREVWINDOW = 0xf050,
    SC_TASKLIST = 0xf130,
    SC_SCREENSAVE = 0xf140,
    SC_HOTKEY = 0xf150,
    SC_MONITORPOWER = 0xf170
};
enum { MOD_ALT = 1, MOD_CONTROL = 2, VK_TAB = 9, VK_RETURN = 0x0d, VK_ESCAPE = 0x1b };
enum { IK_Alt = 0x12, IK_Unicode = 0xb9 };
enum { IST_Press = 1, IST_Release = 3 };
enum { BLIT_Fullscreen = 0x01, BLIT_NoWindowChange = 0x20 };
enum { LAST_Cursor = 6 };

extern UINT WindowMessageMouseWheel;
extern DWORD GFocusTime;                // when the window last got the input focus, until a key

UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, DWORD &Value);
void appMemzeroCall(void *Dest, INT Count);
void *operator new[](unsigned int Size);
void operator delete[](void *Memory);
void LogKey(const FString &KeyName, const FString &Text);

// The index of the first element equal to Item, or -1; an array member in the original.
template<class T> inline INT FindItemIndex(const TArray<T> &Array, const T &Item)
{
    for (INT i = 0; i < Array.Num(); i++) {
        if (Array(i) == Item)
            return i;
    }
    return -1;
}

// UWindowsViewport::ViewportWndProc: the window's answer to one message.
// FAKEMATCH: the original has two blocks of code that never runs, each with two nested objects that
// need destroying: retail keeps their four unwind states but no code. Where they were and what they
// did is not known. The two disabled key logs stand for them.
LONG UWindowsViewport::ViewportWndProc(UINT Message, UINT wParam, LONG lParam)
{
    UWindowsClient *Client = GetOuterUWindowsClient();
    if (HoldCount || FindItemIndex(Client->Viewports, this) == -1 || !Actor)
        return DefWindowProcW(Window->hWnd, Message, wParam, lParam);

    if (Message == WindowMessageMouseWheel) {
        Message = WM_MOUSEWHEEL;
        wParam = MAKELONG(0, wParam);
    }

    DWORD ProcessId;
    switch (Message) {
    case WM_CREATE:
        Status = 1;
        Client->MakeCurrent(this);
        ImmAssociateContext(Window->hWnd, 0);
        SetFocus(Window->hWnd);
        return 0;

    case WM_DESTROY: {
        if (BlitFlags & BLIT_Fullscreen)
            SetDisplaySize();
        DWORD ParentWindow = 0;
        Parse(GCmdLine, L"HWND=", ParentWindow);
        if (ParentWindow) {
            SetParent(Window->hWnd, 0);
            SetFocus((HWND)ParentWindow);
        }
        SetField_c8(0);
        if (Status == 1) {
            Status = 2;
            delete this;
        }
        return 0;
    }

    case WM_PAINT:
        if (BlitFlags & 0x191) {
            unk_9c = 1;
            ValidateRect(Window->hWnd, 0);
            return 0;
        }
        return 1;

    case WM_ACTIVATE:
        switch (LOWORD(wParam)) {
        case WA_ACTIVE:
            if (Mouse)
                Mouse->Acquire();
            if (Joystick)
                Joystick->Acquire();
            if (BlitFlags & BLIT_Fullscreen) {
                RegisterHotKey(Window->hWnd, Client->HotKeyAltEsc, MOD_ALT, VK_ESCAPE);
                RegisterHotKey(Window->hWnd, Client->HotKeyAltTab, MOD_ALT, VK_TAB);
                RegisterHotKey(Window->hWnd, Client->HotKeyCtrlEsc, MOD_CONTROL, VK_ESCAPE);
                RegisterHotKey(Window->hWnd, Client->HotKeyCtrlTab, MOD_CONTROL, VK_TAB);
            }
            ShowWindow(Window->hWnd, SW_RESTORE);
            break;
        case WA_INACTIVE:
            if (Mouse)
                Mouse->Unacquire();
            if (Joystick)
                Joystick->Unacquire();
            SetField_c8(0);
            if (BlitFlags & BLIT_Fullscreen) {
                UnregisterHotKey(Window->hWnd, Client->HotKeyAltEsc);
                UnregisterHotKey(Window->hWnd, Client->HotKeyAltTab);
                UnregisterHotKey(Window->hWnd, Client->HotKeyCtrlEsc);
                UnregisterHotKey(Window->hWnd, Client->HotKeyCtrlTab);
            }
            PostMessageW(Window->hWnd, WM_KILLFOCUS, 0, 0);
            break;
        }
        return 0;

    case WM_SIZE: {
        INT NewX = LOWORD(lParam);
        INT NewY = HIWORD(lParam);
        UBOOL bMaximized = 0;
        if (wParam == SIZE_MAXIMIZED) {
            SetMouseCapture(1, 1, 0);
            bMaximized = 1;
        } else if (wParam == SIZE_MINIMIZED) {
            SetMouseCapture(0, 0, 0);
        }
        if (BlitFlags & BLIT_Fullscreen) {
            if (wParam == SIZE_RESTORED) {
                HoldCount++;
                Window->MoveWindow(SavedWindowRect, 1);
                HoldCount--;
            }
            return 0;
        }
        if (RenDev && (BlitFlags & 0x90)) {
            RenDev->SetRes(this, NewX, NewY, bFullscreenOnly || bMaximized, 0, 1);
            return 0;
        }
        ResizeViewport(BlitFlags | BLIT_NoWindowChange, NewX, NewY, 1);
        return 0;
    }

    case WM_KILLFOCUS: {
        GetWindowThreadProcessId(wParam ? (HWND)wParam : GetForegroundWindow(), &ProcessId);
        if (ProcessId != GetCurrentProcessId())
            RenDev->VirtualSlot34();
        UBOOL bWasCaptured = Captured;
        SetMouseCapture(0, 0, 0);
        Captured = bWasCaptured;
        SetField_c8(0);
        Input->ResetInput();
        GetOuterUWindowsClient()->MakeCurrent(0);
        return 0;
    }

    case WM_SETFOCUS:
        if (Client->Engine->Audio)
            Client->Engine->Audio->Exec(L"RESETSOUNDS", *GLog);
        GFocusTime = GetMessageTime();
        if (Captured)
            SetMouseCapture(1, 1, 0);
        if (Input)
            Input->ResetInput();
        if (Mouse)
            Mouse->Acquire();
        if (Joystick)
            Joystick->Acquire();
        GetOuterUWindowsClient()->MakeCurrent(this);
        SetModeCursor();
        ImmAssociateContext(Window->hWnd, 0);
        if (RenDev)
            RenDev->UpdateGamma(this);
        return 0;

    case WM_KEYDOWN:
    case WM_SYSKEYDOWN: {
        if (Captured)
            SetMouseCapture(1, 1, 0);
        if (GFocusTime) {
            CauseInputEvent(IK_Alt, IST_Release, 0.f);
            GFocusTime = 0;
        }
        INT Key = GetNumberPadKey(wParam, lParam);
        if (0) {
            FString KeyName;
            FString Text;
            LogKey(KeyName, Text);
        }
        if (Key >= 0 && Key < 255)
            CauseInputEvent(Key, IST_Press, 0.f);
        return 0;
    }

    case WM_KEYUP:
    case WM_SYSKEYUP: {
        if (GFocusTime) {
            CauseInputEvent(IK_Alt, IST_Release, 0.f);
            GFocusTime = 0;
        }
        INT Key = GetNumberPadKey(wParam, lParam);
        if (0) {
            FString KeyName;
            FString Text;
            LogKey(KeyName, Text);
        }
        if (Key >= 0 && Key < 255)
            CauseInputEvent(Key, IST_Release, 0.f);
        return 0;
    }

    case WM_CHAR:
    case WM_SYSCHAR:
        if (wParam != VK_RETURN && Client->Engine->InputKey(this, wParam, wParam))
            return 0;
        if (Message == WM_SYSCHAR)
            return DefWindowProcW(Window->hWnd, Message, wParam, lParam);
        return 0;

    case WM_IME_COMPOSITION:
        if (lParam & GCS_RESULTSTR) {
            HIMC Context = ImmGetContext(Window->hWnd);
            INT Size = ImmGetCompositionStringW(Context, GCS_RESULTSTR, 0, 0);
            TCHAR *Text = new TCHAR[Size + 1];
            appMemzeroCall(Text, (Size + 1) * sizeof(TCHAR));
            INT Length = ImmGetCompositionStringW(Context, GCS_RESULTSTR, Text, Size)
                / sizeof(TCHAR);
            for (INT i = 0; i < Length; i++) {
                if (Text[i])
                    Client->Engine->InputKey(this, IK_Unicode, Text[i]);
            }
            delete[] Text;
            ImmReleaseContext(Window->hWnd, Context);
            return 0;
        }
        return DefWindowProcW(Window->hWnd, Message, wParam, lParam);

    case WM_SETCURSOR:
        if (LOWORD(lParam) == 1 || GIsSlowTask)
            return 0;
        return DefWindowProcW(Window->hWnd, Message, wParam, lParam);

    case WM_MOUSEACTIVATE:
        return MA_ACTIVATE;

    case WM_CANCELMODE:
        SetField_c8(0);
        return 0;

    case WM_SYSCOMMAND: {
        DWORD Command = wParam & 0xfff0;
        if (Command == SC_SCREENSAVE || Command == SC_MONITORPOWER)
            return 0;
        if (Command == SC_MAXIMIZE) {
            ToggleFullscreen();
            return 0;
        }
        if ((BlitFlags & BLIT_Fullscreen)
            && (Command == SC_NEXTWINDOW || Command == SC_PREVWINDOW || Command == SC_TASKLIST
                || Command == SC_HOTKEY))
            return 0;
        return DefWindowProcW(Window->hWnd, Message, wParam, lParam);
    }

    case WM_ERASEBKGND:
    case WM_DISPLAYCHANGE:
        return 0;

    case WM_POWER:
        if (wParam) {
            if (wParam == PWR_SUSPENDREQUEST)
                return PWR_FAIL;
            return DefWindowProcW(Window->hWnd, Message, wParam, lParam);
        }
        return 0;

    case WM_MOUSEMOVE: {
        POINT Point;
        GetCursorPos(&Point);
        ScreenToClient(GetWindow(), &Point);
        Client->Viewports(0)->WindowsMouseX = Point.x;
        Client->Viewports(0)->WindowsMouseY = Point.y;
        if (bShowWindowsMouse && SelectedCursor <= LAST_Cursor)
            SetCursor(Cursors[SelectedCursor]);
        return 0;
    }

    case WM_LBUTTONDOWN:
    case WM_RBUTTONDOWN:
    case WM_MBUTTONDOWN:
    case WM_XBUTTONDOWN:
        return DefWindowProcW(Window->hWnd, Message, wParam, lParam);

    case WM_LBUTTONUP:
    case WM_RBUTTONUP:
    case WM_MBUTTONUP:
    case WM_XBUTTONUP:
        return DefWindowProcW(Window->hWnd, Message, wParam, lParam);

    case WM_LBUTTONDBLCLK:
    case WM_MOUSEWHEEL:
        return 0;

    case WM_ENTERMENULOOP:
        Client->bInMenuLoop = 1;
        SetField_c8(0);
        UpdateWindowFrame();
        if (Mouse)
            Mouse->Unacquire();
        if (Joystick)
            Joystick->Unacquire();
        return 0;

    case WM_EXITMENULOOP:
        Client->bInMenuLoop = 0;
        if (Mouse)
            Mouse->Acquire();
        if (Joystick)
            Joystick->Acquire();
        return 0;

    case WM_HOTKEY:
        if (HIWORD(lParam) == VK_TAB && LOWORD(lParam) == MOD_ALT) {
            HWND Desktop = GetDesktopWindow();
            SetForegroundWindow(Desktop);
            SetActiveWindow(Desktop);
            return 0;
        }
        return 0;

    default:
        break;
    }
    return DefWindowProcW(Window->hWnd, Message, wParam, lParam);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *Address);
LONG Driver_WndProc(UWindowsViewport **Viewports, UINT Message, UINT wParam, LONG lParam)
{
    Escape(&UWindowsViewport::Mouse);
    Escape(&UWindowsViewport::Joystick);
    return Viewports[0]->ViewportWndProc(Message, wParam, lParam)
        + Viewports[1]->ViewportWndProc(Message + 1, wParam + 1, lParam + 1);
}
