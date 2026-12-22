// versus_wizard_dialog_pages.cpp -- moving between the pages of a wizard dialog
#include "versus_wizard_dialog.h"

#define IDC_WizardPage 0x425

extern "C" __declspec(dllimport) HWND __stdcall GetDlgItem(HWND Dialog, INT Id);
__declspec(dllimport) HWND __stdcall CreateDialogParamX(void *Instance, const TCHAR *Template,
    HWND Parent, WNDPROC Function, LONG Param);

// Every window that exists.
extern TArray<WWindow *> GWindows;

// The last item of an array, which leaves it. The name is ours.
template <class T> inline T Pop(TArray<T> &Array)
{
    T Item = Array.Last();
    Array.Remove(Array.Num() - 1, 1);
    return Item;
}

// WDialog::OpenChildWindow: opens the dialog inside a control of its owner. The name is ours, and
// without the forced expansion the compiler calls it, which the executable does not.
__forceinline void WDialog::OpenChildWindow(INT InControlId, UBOOL bVisible)
{
    GWindows.AddItem(this);
    HWND Parent = GetDlgItem(OwnerWindow->hWnd, InControlId);
    CreateDialogParamX(hInstanceWindow, (const TCHAR *)ControlId, Parent, StaticProc, (LONG)this);
    Show(bVisible);
}

// A button that has a text is shown with it, and one without is hidden. The name is ours.
inline void ShowButton(WCoolButton &Button, const TCHAR *Text)
{
    if (Text)
        Button.SetText(Text);
    Button.Show(Text != 0);
}

// WWizardDialog::RefreshPage: shows the last page and the buttons it wants.
void WWizardDialog::RefreshPage()
{
    if (Pages.Num()) {
        WWizardPage *Page = Pages.Last();
        if (!Page->hWnd)
            Page->OpenChildWindow(IDC_WizardPage, 1);
        ShowButton(BackButton, Pages.Num() > 1 ? Page->GetBackText() : 0);
        ShowButton(NextButton, Page->GetNextText());
        ShowButton(FinishButton, Page->GetFinishText());
        ShowButton(CancelButton, Page->GetCancelText());
        if (Pages.Num() > 1)
            Pages(Pages.Num() - 2)->Show(0);
        Pages.Last()->VirtualSlot60();
    }
}

// WWizardDialog::OnBack: closes the last page and goes back to the one before, passing over a page
// that has nothing to show.
void WWizardDialog::OnBack()
{
    if (Pages.Num() > 1) {
        Pages(Pages.Num() - 2)->Show(1);
        delete Pop(Pages);
        RefreshPage();
        if (!Pages.Last()->GetShow())
            OnBack();
    }
}

// WWizardDialog::OnCancel
void WWizardDialog::OnCancel()
{
    Pages.Last()->OnCancel();
}

// WWizardDialog::VirtualSlot55: closing the window is the cancel button.
UBOOL WWizardDialog::VirtualSlot55()
{
    Pages.Last()->OnCancel();
    throw L"NoRoute";
}
