// dialog.cpp -- dialogs from the resources of the module, their texts in the language of the player, and wizards
//
// The names of the functions are those of Versus.
#include "dialog.h"
#include "../core/app_text.h"
#include "../core/program_state.h"
#include "../engine/editor_globals.h"

#define WM_GETTEXT 0x000d
#define WM_SETICON 0x0080
#define ICON_BIG 1
#define GWL_WNDPROC (-4)
#define DIALOG_WIZARD 104               // resources of the module, names invented
#define BUTTON_CANCEL 2
#define BUTTON_BACK 3
#define BUTTON_NEXT 1004
#define BUTTON_FINISH 1005
#define LABEL_WIZARD_PAGE 1061

// What the function called for every control needs. The name is invented.
struct FDialogTexts {
    const TCHAR *Section;
    const TCHAR *Package;
    WWindow *Window;
};

const TCHAR *LineFormat(const TCHAR *Source);
BOOL __stdcall LocalizeTextEnumProc(HWND Window, LPARAM Param);

// WDialog::LocalizeText
void WDialog::LocalizeText(const TCHAR *Section, const TCHAR *Package)
{
    FDialogTexts Texts;
    Texts.Section = Section;
    Texts.Package = Package;
    Texts.Window = this;
    EnumChildWindows(*this, LocalizeTextEnumProc, (LPARAM)&Texts);
    LocalizeTextEnumProc(*this, (LPARAM)&Texts);
}

// LocalizeTextEnumProc: a control whose text is a key gets the text that the key names.
BOOL __stdcall LocalizeTextEnumProc(HWND Window, LPARAM Param)
{
    FString Key;
    if (!GUnicodeOS) {
        ANSICHAR Text[1024] = "";
        SendMessageA(Window, WM_GETTEXT, 1024, (LPARAM)Text);
        Key = appFromAnsi(Text);
    } else {
        TCHAR Text[1024] = L"";
        SendMessageW(Window, WM_GETTEXT, 1024, (LPARAM)Text);
        Key = Text;
    }
    if (FString(Key).Left(4) == L"IDC_") {
        const FDialogTexts *Texts = (const FDialogTexts *)Param;
        SendMessageTextX(Window, WM_SETTEXT, 0,
            LineFormat(Localize(Texts->Section, *Key, Texts->Package, 0, 0, 1)));
    } else if (Key == L"IDOK") {
        SendMessageTextX(Window, WM_SETTEXT, 0, LineFormat(LocalizeGeneral("OkButton", L"Window", 0)));
    } else if (Key == L"IDCANCEL") {
        SendMessageTextX(Window, WM_SETTEXT, 0, LineFormat(LocalizeGeneral("CancelButton", L"Window", 0)));
    }
    SendMessageX(Window, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), 1);
    return 1;
}

// LineFormat: the text with a line end where the source has a backslash and an n.
const TCHAR *LineFormat(const TCHAR *Source)
{
    static TCHAR Result[4096];
    TCHAR *Dest = Result;
    while (*Source) {
        if (*Source++ == '\\' && *Source++ == 'n')
            *Dest++ = '\n';
        else
            *Dest++ = Source[-1];
    }
    *Dest = 0;
    return Result;
}

// WDialog::DoModal
INT WDialog::DoModal(HINSTANCE Instance)
{
    GWindows.AddItem(this);
    ModalCount++;
    INT Result = WINDOW_CALL(
        DialogBoxParamW(Instance, MAKEINTRESOURCE(ControlId), OwnerWindow ? OwnerWindow->hWnd : 0,
            (DLGPROC)StaticProc, (LPARAM)this),
        DialogBoxParamA(Instance, (LPCSTR)MAKEINTRESOURCE(ControlId), OwnerWindow ? OwnerWindow->hWnd : 0,
            (DLGPROC)StaticProc, (LPARAM)this));
    ModalCount--;
    return Result;
}

// WDialog::OnInitDialog: the controls the dialog declares get the windows of its template, whose messages pass through
// WWindow::StaticProc from then on. Then its texts are translated.
void WDialog::OnInitDialog()
{
    SendMessageX(hWnd, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), 1);
    for (INT i = 0; i < Controls.Num(); i++) {
        WControl *Control = static_cast<WControl *>(Controls(i));
        Control->hWnd = GetDlgItem(*this, Control->ControlId);
        GWindows.AddItem(Control);
        Control->WindowDefWndProc = (WNDPROC)GetWindowLongX(Control->hWnd, GWL_WNDPROC);
        SetWindowLongX(Control->hWnd, GWL_WNDPROC, (LONG)StaticProc);
    }
    for (INT j = 0; j < Controls.Num(); j++)
        Controls(j)->OnCreate();

    TCHAR Section[256];
    appSprintf(Section, L"IDDIALOG_%s", *PersistentName);
    LocalizeText(Section, GetPackageName());
}

WINDOW_FUNCTIONS(WWizardPage)

// WWizardPage::GetBackText
const TCHAR *WWizardPage::GetBackText()
{
    return LocalizeGeneral("BackButton", L"Window", 0);
}

// WWizardPage::GetNextText
const TCHAR *WWizardPage::GetNextText()
{
    return LocalizeGeneral("NextButton", L"Window", 0);
}

// WWizardPage::GetCancelText
const TCHAR *WWizardPage::GetCancelText()
{
    return LocalizeGeneral("CancelButton", L"Window", 0);
}

// WWizardPage::WWizardPage
WWizardPage::WWizardPage(const TCHAR *InName, INT InControlId, WWindow *InOwner)
    : WDialog(InName, InControlId, InOwner), Owner(InOwner)
{
}

WINDOW_FUNCTIONS(WWizardDialog)

// WWizardDialog::OnCancel
void WWizardDialog::OnCancel()
{
    Pages.Last()->OnCancel();
}

// WWizardDialog::OnClose: closing the window is the cancel button.
UBOOL WWizardDialog::OnClose()
{
    Pages.Last()->OnCancel();
    throw NO_ROUTE;
}

// WWizardDialog::WWizardDialog
WWizardDialog::WWizardDialog()
    : WDialog(L"WizardDialog", DIALOG_WIZARD),
      BackButton(this, BUTTON_BACK, FDelegate(this, (TDelegate)&WWizardDialog::OnBack)),
      NextButton(this, BUTTON_NEXT, FDelegate(this, (TDelegate)&WWizardDialog::OnNext)),
      FinishButton(this, BUTTON_FINISH, FDelegate(this, (TDelegate)&WWizardDialog::OnFinish)),
      CancelButton(this, BUTTON_CANCEL, FDelegate(this, (TDelegate)&WWizardDialog::OnCancel)),
      PageHolder(this, LABEL_WIZARD_PAGE), unk_2e0(0)
{
}

// WWizardDialog::OnInitDialog
void WWizardDialog::OnInitDialog()
{
    WDialog::OnInitDialog();
    SendMessageX(hWnd, WM_SETICON, ICON_BIG, (LPARAM)LoadIconX(hInstance, WINDOW_ICON));
    RefreshPage();
}

// WWizardDialog::Advance: opens a page after the ones already seen, passing over a page that has nothing to show.
void WWizardDialog::Advance(WWizardPage *NewPage)
{
    Pages.AddItem(NewPage);
    if (hWnd)
        RefreshPage();
    if (!Pages.Last()->GetShow())
        OnNext();
}

// WWizardDialog::RefreshPage: shows the last page and the buttons it wants.
void WWizardDialog::RefreshPage()
{
    if (Pages.Num()) {
        WWizardPage *Page = Pages.Last();
        if (!Page->hWnd)
            Page->OpenChildWindow(LABEL_WIZARD_PAGE, 1);
        BackButton.ShowText(Pages.Num() > 1 ? Page->GetBackText() : 0);
        NextButton.ShowText(Page->GetNextText());
        FinishButton.ShowText(Page->GetFinishText());
        CancelButton.ShowText(Page->GetCancelText());
        if (Pages.Num() > 1)
            Pages(Pages.Num() - 2)->Show(0);
        Pages.Last()->OnPageShown();
    }
}

// WDialog::OpenChildWindow
void WDialog::OpenChildWindow(INT InControlId, UBOOL bVisible)
{
    GWindows.AddItem(this);
    HWND Parent = InControlId ? GetDlgItem(OwnerWindow->hWnd, InControlId) : OwnerWindow ? OwnerWindow->hWnd : 0;
    WINDOW_CALL(
        CreateDialogParamW(hInstanceWindow, MAKEINTRESOURCE(ControlId), Parent, (DLGPROC)StaticProc, (LPARAM)this),
        CreateDialogParamA(hInstanceWindow, (LPCSTR)MAKEINTRESOURCE(ControlId), Parent, (DLGPROC)StaticProc,
            (LPARAM)this));
    Show(bVisible);
}

// WWizardDialog::OnBack: closes the last page and goes back to the one before, passing over a page that has nothing to
// show.
void WWizardDialog::OnBack()
{
    if (Pages.Num() > 1) {
        Pages(Pages.Num() - 2)->Show(1);
        delete Pages.Pop();
        RefreshPage();
        if (!Pages.Last()->GetShow())
            OnBack();
    }
}
