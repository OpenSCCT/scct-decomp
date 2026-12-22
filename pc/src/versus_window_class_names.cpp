// versus_window_class_names.cpp -- the name under which each window class is registered
//
// Every window class builds its Windows class name from the package that holds it and its own
// name, as versus_window_registration.cpp does when it registers the classes.
#include "versus_build.h"
#include "unreal_types.h"

const TCHAR *appPackage();
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);
extern const TCHAR WindowClassFormat[];     // "%sUnreal%s"

class WWindow {
public:
    virtual void GetWindowClassName(TCHAR *Result) = 0;
};

class WLabel : public WWindow {
public:
    void GetWindowClassName(TCHAR *Result);
};

// WLabel::GetWindowClassName
void WLabel::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WLabel");
}

class WButton : public WWindow {
public:
    void GetWindowClassName(TCHAR *Result);
};

// WButton::GetWindowClassName
void WButton::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WButton");
}

class WCoolButton : public WWindow {
public:
    void GetWindowClassName(TCHAR *Result);
};

// WCoolButton::GetWindowClassName
void WCoolButton::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WCoolButton");
}

class WEdit : public WWindow {
public:
    void GetWindowClassName(TCHAR *Result);
};

// WEdit::GetWindowClassName
void WEdit::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WEdit");
}

class WTerminalBase : public WWindow {
public:
    void GetWindowClassName(TCHAR *Result);
};

// WTerminalBase::GetWindowClassName
void WTerminalBase::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WTerminalBase");
}

class WEditTerminal : public WWindow {
public:
    void GetWindowClassName(TCHAR *Result);
};

// WEditTerminal::GetWindowClassName
void WEditTerminal::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WEditTerminal");
}

class WTerminal : public WWindow {
public:
    void GetWindowClassName(TCHAR *Result);
};

// WTerminal::GetWindowClassName
void WTerminal::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WTerminal");
}

class WLog : public WWindow {
public:
    void GetWindowClassName(TCHAR *Result);
};

// WLog::GetWindowClassName
void WLog::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WLog");
}

class WCrashBoxDialog : public WWindow {
public:
    void GetWindowClassName(TCHAR *Result);
};

// WCrashBoxDialog::GetWindowClassName
void WCrashBoxDialog::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WCrashBoxDialog");
}

class WListBox : public WWindow {
public:
    void GetWindowClassName(TCHAR *Result);
};

// WListBox::GetWindowClassName
void WListBox::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WListBox");
}

class WItemBox : public WWindow {
public:
    void GetWindowClassName(TCHAR *Result);
};

// WItemBox::GetWindowClassName
void WItemBox::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WItemBox");
}

class WProperties : public WWindow {
public:
    void GetWindowClassName(TCHAR *Result);
};

// WProperties::GetWindowClassName
void WProperties::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WProperties");
}

class WObjectProperties : public WWindow {
public:
    void GetWindowClassName(TCHAR *Result);
};

// WObjectProperties::GetWindowClassName
void WObjectProperties::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WObjectProperties");
}

class WConfigProperties : public WWindow {
public:
    void GetWindowClassName(TCHAR *Result);
};

// WConfigProperties::GetWindowClassName
void WConfigProperties::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WConfigProperties");
}

class WWizardPage : public WWindow {
public:
    void GetWindowClassName(TCHAR *Result);
};

// WWizardPage::GetWindowClassName
void WWizardPage::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WWizardPage");
}

class WWizardDialog : public WWindow {
public:
    void GetWindowClassName(TCHAR *Result);
};

// WWizardDialog::GetWindowClassName
void WWizardDialog::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WWizardDialog");
}

class WConfigWizard : public WWindow {
public:
    void GetWindowClassName(TCHAR *Result);
};

// WConfigWizard::GetWindowClassName
void WConfigWizard::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WConfigWizard");
}

class WConfigPageSafeOptions : public WWindow {
public:
    void GetWindowClassName(TCHAR *Result);
};

// WConfigPageSafeOptions::GetWindowClassName
void WConfigPageSafeOptions::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WConfigPageSafeOptions");
}

class WConfigPageSafeMode : public WWindow {
public:
    void GetWindowClassName(TCHAR *Result);
};

// WConfigPageSafeMode::GetWindowClassName
void WConfigPageSafeMode::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WConfigPageSafeMode");
}
