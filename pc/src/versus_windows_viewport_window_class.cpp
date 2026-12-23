// versus_windows_viewport_window_class.cpp -- the window that shows a viewport
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_input_globals.h"
#include "versus_stats_arrays.h"
#include "versus_windows_viewport_window.h"

const TCHAR *appPackage();
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

// WWindowsViewportWindow::GetWindowClassName
void WWindowsViewportWindow::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WWindowsViewportWindow");
}
