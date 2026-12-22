// versus_window_class_names_controls.cpp -- the registered names of three more window classes
//
// The same function as in versus_window_class_names.cpp, for the classes whose code lies apart.
#include "versus_build.h"
#include "unreal_types.h"

const TCHAR *appPackage();
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);
extern const TCHAR WindowClassFormat[];     // "%sUnreal%s"

class WWindow {
public:
    virtual void GetWindowClassName(TCHAR *Result) = 0;
};

class WDragInterceptor : public WWindow {
public:
    void GetWindowClassName(TCHAR *Result);
};

// WDragInterceptor::GetWindowClassName
void WDragInterceptor::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WDragInterceptor");
}

class WComboBox : public WWindow {
public:
    void GetWindowClassName(TCHAR *Result);
};

// WComboBox::GetWindowClassName
void WComboBox::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WComboBox");
}

class WTrackBar : public WWindow {
public:
    void GetWindowClassName(TCHAR *Result);
};

// WTrackBar::GetWindowClassName
void WTrackBar::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WTrackBar");
}
