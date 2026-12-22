// versus_window_create.cpp -- creates the system window of a WWindow
#include "versus_window_objects.h"

extern "C" __declspec(dllimport) HWND __stdcall CreateWindowExA(DWORD ExStyle,
    const char *ClassName, const char *WindowName, DWORD Style, INT X, INT Y, INT Width,
    INT Height, HWND Parent, HMENU Menu, HINSTANCE Instance, void *Param);

enum { WS_SIZEBOX = 0x40000 };

// Parse: reads the number that follows Match in Stream.
inline UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, INT &Value)
{
    const TCHAR *Found = appStrfind(Stream, Match);
    if (Found) {
        Value = appAtoi(Found + appStrlen(Match));
        return 1;
    }
    return 0;
}

// WWindow::PerformCreateWindowEx: a window with a persistent name opens where it was last, one
// step further for every window of that name that is already open.
void WWindow::PerformCreateWindowEx(DWORD ExStyle, const TCHAR *WindowName, DWORD Style, INT X,
    INT Y, INT Width, INT Height, HWND Parent, HMENU Menu, HINSTANCE Instance)
{
    if (PersistentName != NAME_None) {
        const TCHAR *Position = GConfig->GetStr(L"WindowPositions", 0, *PersistentName, 0);
        if (Position) {
            Parse(Position, L"X=", X);
            Parse(Position, L"Y=", Y);
            if (Style & WS_SIZEBOX) {
                Parse(Position, L"XL=", Width);
                Parse(Position, L"YL=", Height);
            }
            INT Count = 0;
            for (INT i = 0; i < GWindows.Num(); i++)
                Count += GWindows(i)->PersistentName == PersistentName;
            if (Count) {
                X += Count * 16;
                Y += Count * 16;
            }
            VerifyPosition();
        }
    }
    GWindows.AddItem(this);
    TCHAR ClassName[256];
    GetWindowClassName(ClassName);
    TCHAR_CALL_OS(CreateWindowExW(ExStyle, ClassName, WindowName, Style, X, Y, Width, Height,
        Parent, Menu, hInstanceWindow, this),
        CreateWindowExA(ExStyle, TCHAR_TO_ANSI(ClassName), TCHAR_TO_ANSI(WindowName), Style, X, Y,
            Width, Height, Parent, Menu, hInstanceWindow, this));
}

// Scaffolding for the link, not part of the unit.
void Driver_CreateWindow(WWindow **Windows, HWND Parent, HMENU Menu)
{
    Windows[0]->PerformCreateWindowEx(0, L"A", 0, 1, 2, 3, 4, Parent, Menu, 0);
    Windows[1]->PerformCreateWindowEx(1, L"B", 1, 5, 6, 7, 8, Parent, Menu, 0);
}
