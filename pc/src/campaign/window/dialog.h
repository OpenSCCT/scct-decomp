// dialog.h -- dialogs made from the templates of the module's resources, and wizards of several pages
//
// The class names are the texts of the GetWindowClassName functions. The slots and offsets are those of the tables
// 0x110b8fa8 (WDialog), 0x110b91f0 (WWizardPage) and 0x110b9330 (WWizardDialog) and of the code that uses them. The
// names of the functions and members repeat those of Versus. OnPageShown and OnFinish are invented.
#ifndef CAMPAIGN_WINDOW_DIALOG_H
#define CAMPAIGN_WINDOW_DIALOG_H

#include "window.h"
#include "window_resources.h"

class WDialog : public WWindow {
public:
    WDialog(FName InPersistentName, INT InDialogId, WWindow *InOwnerWindow = 0)     // 0x121a0
        : WWindow(InPersistentName, InOwnerWindow)
    {
        ControlId = InDialogId;
    }
    virtual void Show(UBOOL bShow);
    virtual LONG CallDefaultProc(UINT Message, UINT wParam, LONG lParam);
    virtual void OnInitDialog();
    virtual INT DoModal(HINSTANCE Instance);                    // opens it and waits for its end
    virtual void LocalizeText(const TCHAR *Section, const TCHAR *Package);
    // Opens the dialog inside a control of its owner, or in the owner itself.
    void OpenChildWindow(INT InControlId, UBOOL bVisible);      // 0x132b0
    // Ends DoModal (0x73b0, name invented).
    void CloseDialog(INT Result) { EndDialog(hWnd, Result); }
};

// One page of a wizard dialog.
class WWizardPage : public WDialog {
public:
    WWizardPage(const TCHAR *InName, INT InControlId, WWindow *InOwner);
    ~WWizardPage();
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual void OnPageShown();
    virtual WWizardPage *GetNext();
    virtual const TCHAR *GetBackText();
    virtual const TCHAR *GetNextText();
    virtual const TCHAR *GetFinishText();
    virtual const TCHAR *GetCancelText();
    virtual UBOOL GetShow();
    virtual void OnCancel();

    WWindow *Owner;
};

// A dialog that shows one page after another.
class WWizardDialog : public WDialog {
public:
    WWizardDialog();
    ~WWizardDialog();
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual void OnInitDialog();
    virtual UBOOL OnClose();
    virtual void OnDestroy();
    virtual void Advance(WWizardPage *NewPage);
    virtual void RefreshPage();
    virtual void OnBack();
    virtual void OnNext();
    virtual void OnFinish();
    virtual void OnCancel();

    WCoolButton BackButton;
    WCoolButton NextButton;
    WCoolButton FinishButton;
    WCoolButton CancelButton;
    WLabel PageHolder;
    TArray<WWizardPage *> Pages;
    INT unk_2e0;
};

#endif // CAMPAIGN_WINDOW_DIALOG_H
