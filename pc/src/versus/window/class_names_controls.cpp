// class_names_controls.cpp -- the registered names of three more window classes
//
// The same function as in window/window_manager.cpp, for the classes whose code lies apart.
#include "../build.h"
#include "../../unreal_types.h"
#include "../engine/stats_arrays.h"
#include "window.h"
#include "../input/input_globals.h"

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
