// user32.h -- imports by DLL, with the handle types they take.
#ifndef CAMPAIGN_LIB_WIN32_USER32_H
#define CAMPAIGN_LIB_WIN32_USER32_H

// The Win32 menu handle type, as windef.h declares it.

struct HMENU__
{
    int unused;
};

typedef struct HMENU__* HMENU;

// The Win32 window handle type, as windef.h declares it.

struct HWND__
{
    int unused;
};

typedef struct HWND__* HWND;

// The Win32 RECT structure, as windef.h declares it.

struct tagRECT
{
    long left;
    long top;
    long right;
    long bottom;
};

typedef struct tagRECT RECT;

// The Win32 window procedure type, as winuser.h declares it.

typedef long (__stdcall* WNDPROC)(HWND, unsigned int, unsigned int, long);

// A function imported from USER32.dll. The retail import table names it CallWindowProcA.

extern "C" __declspec(dllimport) long __stdcall CallWindowProcA(WNDPROC Procedure, HWND Window,
                                                                unsigned int Message,
                                                                unsigned int WParam, long LParam);

// A function imported from USER32.dll. The retail import table names it CallWindowProcW.

extern "C" __declspec(dllimport) long __stdcall CallWindowProcW(WNDPROC Procedure, HWND Window,
                                                                unsigned int Message,
                                                                unsigned int WParam, long LParam);

// A function imported from USER32.dll. The retail import table names it GetMenu.

extern "C" __declspec(dllimport) HMENU __stdcall GetMenu(HWND Window);

// A function imported from USER32.dll. The retail import table names it GetMenuState.

#define MF_BYCOMMAND 0x00000000L
#define MF_CHECKED 0x00000008L

extern "C" __declspec(dllimport)
unsigned int __stdcall GetMenuState(HMENU Menu, unsigned int Id, unsigned int Flags);

// A function imported from USER32.dll. The retail import table names it InvalidateRect.

extern "C" __declspec(dllimport) int __stdcall InvalidateRect(HWND Window, const RECT* Rect,
                                                               int Erase);

// A function imported from USER32.dll. The retail import table names it IsWindow.

extern "C" __declspec(dllimport) int __stdcall IsWindow(HWND Window);

// A function imported from USER32.dll. The retail import table names it PostThreadMessageA.

extern "C" __declspec(dllimport) int __stdcall PostThreadMessageA(unsigned long Thread,
                                                                  unsigned int Message,
                                                                  unsigned int WParam, long LParam);

// A function imported from USER32.dll. The retail import table names it PostThreadMessageW.

extern "C" __declspec(dllimport) int __stdcall PostThreadMessageW(unsigned long Thread,
                                                                  unsigned int Message,
                                                                  unsigned int WParam, long LParam);

// A function imported from USER32.dll. The retail import table names it SendMessageA.

extern "C" __declspec(dllimport) long __stdcall SendMessageA(HWND Window, unsigned int Message,
                                                             unsigned int WParam, long LParam);

// A function imported from USER32.dll. The retail import table names it SendMessageW.

extern "C" __declspec(dllimport) long __stdcall SendMessageW(HWND Window, unsigned int Message,
                                                             unsigned int WParam, long LParam);

// A function imported from USER32.dll. The retail import table names it SetWindowPos.

#define HWND_TOPMOST ((HWND)-1)
#define HWND_NOTOPMOST ((HWND)-2)
#define SWP_NOSIZE 0x0001
#define SWP_NOMOVE 0x0002
#define SWP_NOACTIVATE 0x0010
#define SWP_SHOWWINDOW 0x0040

extern "C" __declspec(dllimport)
int __stdcall SetWindowPos(
    HWND Window,
    HWND InsertAfter,
    int X,
    int Y,
    int Width,
    int Height,
    unsigned int Flags);

#endif
