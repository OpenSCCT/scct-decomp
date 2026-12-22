// versus_windows_viewport_resize.cpp -- changes a viewport's size and its window or full screen
#include "versus_windows_viewport.h"

extern "C" {
__declspec(dllimport) BOOL __stdcall AdjustWindowRect(RECT *Rect, DWORD Style, BOOL bMenu);
__declspec(dllimport) BOOL __stdcall RegisterHotKey(HWND Window, INT Id, UINT Modifiers, UINT Key);
__declspec(dllimport) BOOL __stdcall UnregisterHotKey(HWND Window, INT Id);
__declspec(dllimport) BOOL __stdcall SetMenu(HWND Window, HMENU Menu);
}

enum {
    BLIT_Fullscreen = 0x01,
    BLIT_Temporary = 0x02,
    BLIT_NoWindowChange = 0x20
};
enum { WM_SETREDRAW = 0x000b };
enum { GWL_STYLE = -16, WS_CAPTION = 0x00c00000, WS_THICKFRAME = 0x00040000 };
enum { MOD_ALT = 1, MOD_CONTROL = 2, VK_TAB = 9, VK_ESCAPE = 0x1b };
enum { SHOW_ChildWindow = 0x200 };

// An entry of the name table with its text, which unreal_name.h leaves out for Versus.
struct FNameEntryText : public FNameEntry {
    FNameEntry *HashNext;
    TCHAR Text[64];
};
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }

class UClass : public UObject {
public:
    const TCHAR *GetName() const { return ((FNameEntryText *)FName::Names[Name.Index])->Text; }
};

// UWindowsViewport::ResizeViewport: takes the size asked for, or the configured one for -1, and
// moves the window or changes between it and the full screen.
UBOOL UWindowsViewport::ResizeViewport(DWORD NewBlitFlags, INT NewX, INT NewY, UBOOL bSaveSize)
{
    UWindowsClient *Client = GetOuterUWindowsClient();

    UViewport *SavedViewport = 0;
    if (Client->Engine->Audio && !(ObjectFlags & 0x00800000))
        SavedViewport = Client->Engine->Audio->GetViewport();

    FRect WindowRect = SavedWindowRect;
    if (Window->hWnd && !(BlitFlags & BLIT_Fullscreen) && !(NewBlitFlags & BLIT_NoWindowChange))
        WindowRect = Window->GetWindowRect();

    INT Width = NewX != -1 ? NewX
        : NewBlitFlags & BLIT_Fullscreen ? Client->FullscreenViewportX
                                         : Client->WindowedViewportX;
    INT Height = NewX != -1 ? NewY
        : NewBlitFlags & BLIT_Fullscreen ? Client->FullscreenViewportY
                                         : Client->WindowedViewportY;
    Width = (Width + 1) & ~1;

    if (BlitFlags & BLIT_Fullscreen) {
        SetFocus(Window->hWnd);
        WindowRect = SavedWindowRect;
        unk_c0 = SavedCaps;
        SetTopness();
        SetField_c8(0);
        UnregisterHotKey(Window->hWnd, Client->HotKeyAltEsc);
        UnregisterHotKey(Window->hWnd, Client->HotKeyAltTab);
        UnregisterHotKey(Window->hWnd, Client->HotKeyCtrlEsc);
        UnregisterHotKey(Window->hWnd, Client->HotKeyCtrlTab);
    }
    if ((NewBlitFlags & BLIT_Fullscreen) && !(BlitFlags & BLIT_Fullscreen)) {
        SavedWindowRect = WindowRect;
        SavedCaps = unk_c0;
        if (Client->ConfigProperties) {
            Client->ConfigReturnFullscreen = 0;
            DestroyWindow(Client->ConfigProperties->hWnd);
        }
        HoldCount++;
        SendMessageX(Window->hWnd, WM_SETREDRAW, 0, 0);
        SetMenu(Window->hWnd, 0);
        SetWindowLongW(Window->hWnd, GWL_STYLE,
            GetWindowLongW(Window->hWnd, GWL_STYLE) & ~(WS_CAPTION | WS_THICKFRAME));
        bBorderRemoved = 1;
        SendMessageX(Window->hWnd, WM_SETREDRAW, 1, 0);
        HoldCount--;
    }

    if (!(NewBlitFlags & BLIT_Temporary))
        ScreenPointer = 0;
    if ((NewBlitFlags & BLIT_Fullscreen) && RenDev
        && appStricmp(RenDev->Class->GetName(), L"OpenGLRenderDevice") == 0) {
        HoldCount++;
        SendMessageX(Window->hWnd, WM_SETREDRAW, 0, 0);
        Window->MoveWindow(FRect(0, 0, Width, Height), 0);
        SendMessageX(Window->hWnd, WM_SETREDRAW, 1, 0);
        HoldCount--;
    }

    DWORD OldBlitFlags = BlitFlags;
    BlitFlags = NewBlitFlags & ~BLIT_NoWindowChange;
    SizeX = Width;
    SizeY = Height;
    if (!(NewBlitFlags & BLIT_Fullscreen) && (OldBlitFlags & BLIT_Fullscreen))
        SetMouseCapture(0, 0, 0);
    if (NewBlitFlags & BLIT_Fullscreen) {
        SetField_c8(1);
        SetMouseCapture(1, 1, 0);
        RegisterHotKey(Window->hWnd, Client->HotKeyAltEsc, MOD_ALT, VK_ESCAPE);
        RegisterHotKey(Window->hWnd, Client->HotKeyAltTab, MOD_ALT, VK_TAB);
        RegisterHotKey(Window->hWnd, Client->HotKeyCtrlEsc, MOD_CONTROL, VK_ESCAPE);
        RegisterHotKey(Window->hWnd, Client->HotKeyCtrlTab, MOD_CONTROL, VK_TAB);
    } else if (!(NewBlitFlags & BLIT_Temporary) && !(NewBlitFlags & BLIT_NoWindowChange)) {
        if (bBorderRemoved) {
            HoldCount++;
            SetWindowLongW(Window->hWnd, GWL_STYLE,
                GetWindowLongW(Window->hWnd, GWL_STYLE) | WS_CAPTION | WS_THICKFRAME);
            HoldCount--;
        }
        FRect Area(0, 0, Width, Height);
        AdjustWindowRect(Area, GetWindowLongW(Window->hWnd, GWL_STYLE), 0);
        if (!(Actor->ShowFlags & SHOW_ChildWindow)) {
            HoldCount++;
            Window->MoveWindow(FRect(WindowRect.Min, WindowRect.Min + Area.Size()), 1);
            HoldCount--;
        }
        SetField_c8(0);
    }

    if (SavedViewport && SavedViewport != Client->Engine->Audio->GetViewport())
        Client->Engine->Audio->SetViewport(SavedViewport);

    UpdateWindowFrame();
    bWindowsMouseAvailable = !(NewBlitFlags & BLIT_Fullscreen);

    if (RenDev && bSaveSize) {
        if (NewBlitFlags & BLIT_Fullscreen) {
            if (Width && Height) {
                Client->FullscreenViewportX = Width;
                Client->FullscreenViewportY = Height;
            }
        } else {
            if (Width && Height) {
                Client->WindowedViewportX = Width;
                Client->WindowedViewportY = Height;
            }
        }
        Client->SaveConfig(0x4000, 0, 1);
    }

    ScaleX = Width * (1.0f / 640.0f);
    ScaleY = Height * (1.0f / 480.0f);
    SizeX = Width > 640 ? 640 : Width;
    SizeY = Height > 480 ? 480 : Height;
    return 1;
}
