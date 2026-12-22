// versus_window_class_registration.cpp -- registers the Window package's window classes
#include "versus_window_registration.h"
#include "versus_app_memzero.h"

__declspec(dllimport) HICON __stdcall LoadIconX(HINSTANCE Instance, const TCHAR *IconName);

// The icon the resources of every program built on the package hold for its windows.
#define WINDOW_ICON ((const TCHAR *)128)

// The ANSI registration needs a converted name; a Unicode system never takes that branch.
#define RegisterWindowClassEx(Cls) \
    { \
        if (GUnicodeOS) { \
            RegisterClassExW(&Cls); \
        } else { \
            tagWNDCLASSEXA AnsiClass; \
            memcpy(&AnsiClass, &Cls, sizeof(AnsiClass)); \
            AnsiClass.lpszClassName = TCHAR_TO_ANSI(Cls.lpszClassName); \
            RegisterClassExA(&AnsiClass); \
        } \
    }

// WWindow::RegisterWindowClass: a new window class with the package's procedure and icon.
WNDPROC WWindow::RegisterWindowClass(const TCHAR *Name, UINT Style)
{
    WNDCLASSEXW Cls;
    appMemzero(&Cls, sizeof(Cls));
    Cls.cbSize = sizeof(Cls);
    Cls.style = Style;
    Cls.lpfnWndProc = StaticProc;
    Cls.hInstance = hInstanceWindow;
    Cls.hIcon = LoadIconX(hInstanceWindow, WINDOW_ICON);
    Cls.lpszClassName = Name;
    Cls.hIconSm = LoadIconX(hInstanceWindow, WINDOW_ICON);
    RegisterWindowClassEx(Cls);
    return 0;
}

// WControl::RegisterWindowClass: a copy of a system class; returns the procedure it replaces.
WNDPROC WControl::RegisterWindowClass(const TCHAR *Name, const TCHAR *BaseClass)
{
    WNDCLASSEXW Cls;
    appMemzero(&Cls, sizeof(Cls));
    Cls.cbSize = sizeof(Cls);
    GetClassInfoExW(0, BaseClass, &Cls);
    WNDPROC SuperProc = Cls.lpfnWndProc;
    Cls.lpfnWndProc = StaticProc;
    Cls.lpszClassName = Name;
    Cls.hInstance = hInstanceWindow;
    RegisterWindowClassEx(Cls);
    return SuperProc;
}

// Scaffolding for the link, not part of the unit.
void Driver_ClassRegistration(const TCHAR **Names, WNDPROC *Procedures)
{
    Procedures[0] = WWindow::RegisterWindowClass(Names[0], 8);
    Procedures[1] = WWindow::RegisterWindowClass(Names[1], 0);
    Procedures[2] = WControl::RegisterWindowClass(Names[2], Names[3]);
    Procedures[3] = WControl::RegisterWindowClass(Names[4], Names[5]);
}
