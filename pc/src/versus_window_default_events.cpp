// versus_window_default_events.cpp -- short event functions of the window classes
//
// Only the members and the slots these functions need are declared. The class names and the
// layouts are those of versus_window_control_events.h and versus_property_items.h; slots without
// a known name are numbered.

typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef int INT;
typedef struct HWND__ *HWND;

extern "C" {
__declspec(dllimport) HWND __stdcall SetFocus(HWND Window);
__declspec(dllimport) INT __stdcall ReleaseCapture();
__declspec(dllimport) INT __stdcall EndDialog(HWND Dialog, INT Result);
}

class FOutputDevice;
extern FOutputDevice *GLogHook;

class WWindow {
public:
    virtual const TCHAR *GetPackageName();
    virtual void VirtualSlot14(HWND Other);     // the window receives the focus
    virtual void VirtualSlot27(UBOOL bShow);    // the window is shown or hidden
    virtual void VirtualSlot51();               // a mouse button is released
    virtual void OnDestroy();

    operator HWND() const { return hWnd; }

    HWND hWnd;                                  // 0x04
    BYTE unk_8[0x3c - 0x8];
};

class WTerminal : public WWindow {
public:
    virtual void VirtualSlot14(HWND Other);
    virtual void VirtualSlot27(UBOOL bShow);

    BYTE unk_3c[0x40 - 0x3c];
    WWindow Display;                            // 0x40
    BYTE unk_7c[0x2a8 - 0x7c];
    UBOOL Shown;                                // 0x2a8
};

class WLog : public WTerminal {
public:
    virtual void OnDestroy();
};

class WDialog : public WWindow {
public:
    virtual void EndDialogTrue();
};

class WDragInterceptor : public WWindow {
public:
    virtual void VirtualSlot51();
};

// 0x2149d0: WWindow::GetPackageName
const TCHAR *WWindow::GetPackageName()
{
    return L"Window";
}

// 0x215d70: WTerminal::VirtualSlot27
void WTerminal::VirtualSlot27(UBOOL bShow)
{
    Shown = bShow;
}

// 0x215e00: WTerminal::VirtualSlot14: the edit box takes the focus.
void WTerminal::VirtualSlot14(HWND Other)
{
    SetFocus(Display);
}

// 0x216530: WLog::OnDestroy: the log stops being sent to the window.
void WLog::OnDestroy()
{
    GLogHook = 0;
    WWindow::OnDestroy();
}

// 0x216bd0: WDialog::EndDialogTrue
void WDialog::EndDialogTrue()
{
    EndDialog(hWnd, 1);
}

// 0x216ef0: WDragInterceptor::VirtualSlot51: letting go of the button ends the drag.
void WDragInterceptor::VirtualSlot51()
{
    ReleaseCapture();
}
