// versus_windows_viewport_window_class.cpp -- the window that shows a viewport
#include "versus_build.h"
#include "unreal_types.h"

const TCHAR *appPackage();
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);
extern const TCHAR WindowClassFormat[];     // "%sUnreal%s"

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
