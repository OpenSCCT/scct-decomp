// window_manager.cpp -- the name under which each window class is registered
//
// Every window class builds its Windows class name from the package that holds it and its own
// name, as window/registration.cpp does when it registers the classes.
#include "../build.h"
#include "../../unreal_types.h"
#include "../engine/stats_arrays.h"
#include "property_window.h"
#include "terminal.h"
#include "dialog.h"

const TCHAR *appPackage();
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

// WLabel::GetWindowClassName
void WLabel::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WLabel");
}

// WButton::GetWindowClassName
void WButton::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WButton");
}

// WCoolButton::GetWindowClassName
void WCoolButton::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WCoolButton");
}

// WEdit::GetWindowClassName
void WEdit::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WEdit");
}

// WTerminalBase::GetWindowClassName
void WTerminalBase::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WTerminalBase");
}

// WEditTerminal::GetWindowClassName
void WEditTerminal::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WEditTerminal");
}

// WTerminal::GetWindowClassName
void WTerminal::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WTerminal");
}

// WLog::GetWindowClassName
void WLog::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WLog");
}

// WCrashBoxDialog::GetWindowClassName
void WCrashBoxDialog::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WCrashBoxDialog");
}

// WListBox::GetWindowClassName
void WListBox::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WListBox");
}

// WItemBox::GetWindowClassName
void WItemBox::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WItemBox");
}

// WProperties::GetWindowClassName
void WProperties::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WProperties");
}

// WObjectProperties::GetWindowClassName
void WObjectProperties::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WObjectProperties");
}

// WConfigProperties::GetWindowClassName
void WConfigProperties::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WConfigProperties");
}

// WWizardPage::GetWindowClassName
void WWizardPage::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WWizardPage");
}

// WWizardDialog::GetWindowClassName
void WWizardDialog::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WWizardDialog");
}

// WConfigWizard::GetWindowClassName
void WConfigWizard::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WConfigWizard");
}

// WConfigPageSafeOptions::GetWindowClassName
void WConfigPageSafeOptions::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WConfigPageSafeOptions");
}

// WConfigPageSafeMode::GetWindowClassName
void WConfigPageSafeMode::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WConfigPageSafeMode");
}
