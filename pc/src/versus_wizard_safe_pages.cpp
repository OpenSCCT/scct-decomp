// versus_wizard_safe_pages.cpp -- texts and buttons of the wizard pages shown after a failed start
//
// The page names are those of the window classes they register; see versus_window_wizard_pages.cpp.
#include "versus_wizard_page.h"

extern "C" __declspec(dllimport) INT __stdcall EndDialog(HWND Window, INT Result);

// WConfigPageSafeOptions::GetNextText: the page is the last one.
const TCHAR *WConfigPageSafeOptions::GetNextText()
{
    return L"Run!";
}

// WConfigPageSafeMode::GetPackageName: the package that holds the page's texts.
const TCHAR *WConfigPageSafeMode::GetPackageName()
{
    return L"Startup";
}

// WConfigPageSafeMode::OnRunButton: closes the wizard and lets the game start.
void WConfigPageSafeMode::OnRunButton()
{
    EndDialog(*Wizard, 1);
}
