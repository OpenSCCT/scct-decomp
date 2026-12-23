// viewport_window_class.cpp -- the window that shows a viewport
#include "../build.h"
#include "../../unreal_types.h"
#include "../input/input_globals.h"
#include "../engine/stats_arrays.h"
#include "viewport_window.h"

const TCHAR *appPackage();
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

// WWindowsViewportWindow::GetWindowClassName
void WWindowsViewportWindow::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WWindowsViewportWindow");
}
