// window_classes.cpp -- registers the window classes of the program and takes over those of the system
#include "window.h"
#include "window_resources.h"
#include "../engine/editor_globals.h"

#define ICON_GAME 128       // resources of the module, names invented
#define ICON_EDITOR 28500
#define WINDOW_ICON MAKEINTRESOURCE(GIsEditor ? ICON_EDITOR : ICON_GAME)

// WWindow::RegisterWindowClass: a new window class with the procedure and the icon of the program.
WNDPROC WWindow::RegisterWindowClass(const TCHAR *Name, UINT Style)
{
    if (GUnicodeOS) {
        WNDCLASSEXW Class;
        appMemzero(&Class, sizeof(Class));
        Class.cbSize = sizeof(Class);
        Class.style = Style;
        Class.lpfnWndProc = StaticProc;
        Class.hInstance = hInstanceWindow;
        Class.hIcon = LoadIconX(hInstanceWindow, WINDOW_ICON);
        Class.lpszClassName = Name;
        Class.hIconSm = LoadIconX(hInstanceWindow, WINDOW_ICON);
        RegisterClassExW(&Class);
    } else {
        WNDCLASSEXA Class;
        appMemzero(&Class, sizeof(Class));
        Class.cbSize = sizeof(Class);
        Class.style = Style;
        Class.lpfnWndProc = StaticProc;
        Class.hInstance = hInstanceWindow;
        Class.hIcon = LoadIconX(hInstanceWindow, WINDOW_ICON);
        Class.lpszClassName = TCHAR_TO_ANSI(Name);
        Class.hIconSm = LoadIconX(hInstanceWindow, WINDOW_ICON);
        RegisterClassExA(&Class);
    }
    return 0;
}

// WControl::RegisterWindowClass: registers a class of the system again under a name of the program, with the
// procedure of the program. Returns the procedure of the system.
WNDPROC WControl::RegisterWindowClass(const TCHAR *Name, const TCHAR *BaseClass)
{
    WNDPROC SuperProc;
    if (GUnicodeOS) {
        WNDCLASSEXW Class;
        appMemzero(&Class, sizeof(Class));
        Class.cbSize = sizeof(Class);
        GetClassInfoExW(0, BaseClass, &Class);
        SuperProc = Class.lpfnWndProc;
        Class.lpfnWndProc = StaticProc;
        Class.lpszClassName = Name;
        Class.hInstance = hInstanceWindow;
        RegisterClassExW(&Class);
    } else {
        WNDCLASSEXA Class;
        appMemzero(&Class, sizeof(Class));
        Class.cbSize = sizeof(Class);
        GetClassInfoExA(0, TCHAR_TO_ANSI(BaseClass), &Class);
        SuperProc = Class.lpfnWndProc;
        Class.lpfnWndProc = StaticProc;
        Class.lpszClassName = TCHAR_TO_ANSI(Name);
        Class.hInstance = hInstanceWindow;
        RegisterClassExA(&Class);
    }
    return SuperProc;
}
