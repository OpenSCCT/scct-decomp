// versus_wizard_page.cpp -- what a wizard page offers unless it says otherwise
#include "versus_wizard_page.h"

extern "C" __declspec(dllimport) INT __stdcall EndDialog(HWND Window, INT Result);

// WWizardPage::GetBackText
const TCHAR *WWizardPage::GetBackText()
{
    return L"< &Back";
}

// WWizardPage::GetNextText
const TCHAR *WWizardPage::GetNextText()
{
    return L"&Next >";
}

// WWizardPage::GetCancelText
const TCHAR *WWizardPage::GetCancelText()
{
    return L"Cancel";
}

// WWizardPage::OnCancel: closes the wizard.
void WWizardPage::OnCancel()
{
    EndDialog(*Owner, 0);
}
