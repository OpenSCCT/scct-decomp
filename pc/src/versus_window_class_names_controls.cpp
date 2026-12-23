// versus_window_class_names_controls.cpp -- the registered names of three more window classes
//
// The same function as in versus_window_class_names.cpp, for the classes whose code lies apart.
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_stats_arrays.h"
#include "versus_window_types.h"
#include "versus_input_globals.h"

const TCHAR *appPackage();
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

// WDragInterceptor::GetWindowClassName
void WDragInterceptor::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WDragInterceptor");
}

// WComboBox::GetWindowClassName
void WComboBox::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WComboBox");
}

// WTrackBar::GetWindowClassName
void WTrackBar::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WTrackBar");
}
