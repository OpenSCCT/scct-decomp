// versus_wizard_dialog.cpp -- the wizard dialog's pages, and what every dialog does when it opens
#include "versus_wizard_dialog.h"

// WWizardDialog::OnInitDialog
void WWizardDialog::OnInitDialog()
{
    WDialog::OnInitDialog();
    SendMessageX(hWnd, WM_SETICON, ICON_BIG, (LONG)LoadIconX(hInstance, IDICON_WIZARD));
    RefreshPage();
}

// WWizardDialog::Advance: opens a page after the ones already seen, passing over a page that has
// nothing to show.
void WWizardDialog::Advance(WWizardPage *NewPage)
{
    Pages.AddItem(NewPage);
    if (hWnd)
        RefreshPage();
    if (!Pages.Last()->GetShow())
        OnNext();
}

// WWizardDialog::OnDestroy
void WWizardDialog::OnDestroy()
{
    for (INT i = 0; i < Pages.Num(); i++)
        delete Pages(i);
    WWindow::OnDestroy();
}

// WWizardDialog::OnNext
void WWizardDialog::OnNext()
{
    if (Pages.Num() && Pages.Last()->GetNextText()) {
        WWizardPage *NewPage = Pages.Last()->GetNext();
        if (NewPage)
            Advance(NewPage);
    }
}
