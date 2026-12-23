// versus_windows_viewport_window_class.cpp -- the window that shows a viewport
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_input_globals.h"

const TCHAR *appPackage();
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

class WWindow {
public:
    virtual void GetWindowClassName(TCHAR *Result) = 0;
};

class WWindowsViewportWindow : public WWindow {
public:
    virtual void GetWindowClassName(TCHAR *Result);
};

// WWindowsViewportWindow::GetWindowClassName
void WWindowsViewportWindow::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WWindowsViewportWindow");
}
