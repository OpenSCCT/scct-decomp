// versus_window_dialogs.h -- the dialogs and wizards of the Window package and the launcher (Versus)
//
// The includer brings FString and TArray. Slots and offsets come from the retail tables (WWizardPage
// 0x10c0f068, WConfigPageSafeOptions 0x10c0e400, WConfigPageSafeMode 0x10c0ec08, WConfigWizard
// 0x10c0ea18) and from the code that uses them. The class names are the texts their
// GetWindowClassName functions give; the names of functions and members are ours.
#ifndef VERSUS_WINDOW_DIALOGS_H
#define VERSUS_WINDOW_DIALOGS_H

#include "versus_window_types.h"
#include "versus_windows_bitmap.h"

// A window made from a dialog template of the module's resources.
class WDialog : public WWindow {
public:
    WDialog(FName InPersistentName, INT InDialogId, WWindow *InOwnerWindow = 0)
        : WWindow(InPersistentName, InOwnerWindow)
    {
        ControlId = InDialogId;
    }
    ~WDialog();
    virtual void Show(UBOOL bShow);
    virtual void OnInitDialog();
    virtual INT VirtualSlot58(HINSTANCE Instance);              // opens it and waits for its end
    virtual void LocalizeText(const TCHAR *Section, const TCHAR *Package);
    void OpenChildWindow(INT InControlId, UBOOL bVisible);
    void EndDialogTrue();
    void EndDialogFalse();
};

// One page of a wizard dialog.
class WWizardPage : public WDialog {
public:
    WWizardPage(const TCHAR *InText, INT InControlId, WWindow *InOwner);
    ~WWizardPage();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual void VirtualSlot60();
    virtual WWizardPage *GetNext();
    virtual const TCHAR *GetBackText();
    virtual const TCHAR *GetNextText();
    virtual const TCHAR *GetFinishText();
    virtual const TCHAR *GetCancelText();
    virtual UBOOL GetShow();
    virtual void OnCancel();

    WWindow *Owner;
};

class WWizardDialog : public WDialog {
public:
    WWizardDialog();
    ~WWizardDialog();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual void OnInitDialog();
    virtual UBOOL CloseWindow();
    virtual void OnDestroy();
    virtual void Advance(WWizardPage *NewPage);
    virtual void RefreshPage();
    virtual void OnBack();
    virtual void OnNext();
    virtual void VirtualSlot64();
    virtual void OnCancel();

    WCoolButton BackButton;
    WCoolButton NextButton;
    WCoolButton FinishButton;
    WCoolButton CancelButton;
    WLabel PageHolder;
    TArray<WWizardPage *> Pages;
    INT unk_2f8;
};

// The wizard the launcher opens after a failed start: the wizard dialog with a picture.
class WConfigWizard : public WWizardDialog {
public:
    WConfigWizard();
    ~WConfigWizard();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual void OnInitDialog();

    WLabel LogoStatic;
    FWindowsBitmap LogoBitmap;
    void *unk_34c;
    FString Title;
};

// The page that chooses which safe options the game starts with.
class WConfigPageSafeOptions : public WWizardPage {
public:
    WConfigPageSafeOptions(WWizardDialog *InWizard);
    ~WConfigPageSafeOptions();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual void OnInitDialog();
    virtual WWizardPage *GetNext();
    virtual const TCHAR *GetNextText();

    WWizardDialog *Wizard;
    WButton NoSoundButton;
    WButton DefaultResButton;
    WButton ResetConfigButton;
    WButton NoProcessorButton;
    WButton NoJoyButton;
};

// The page that offers the ways to go on after a failed start.
class WConfigPageSafeMode : public WWizardPage {
public:
    WConfigPageSafeMode(WWizardDialog *InWizard);
    ~WConfigPageSafeMode();
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    void OnRunButton();
    void OnSafeOptionsButton();
    void OnWebButton();

    WWizardDialog *Wizard;
    WCoolButton RunButton;
    WCoolButton SafeOptionsButton;
    WCoolButton WebButton;
};

// The dialog that reports a critical error: the text, three buttons and the two strings to show.
class WCrashBoxDialog : public WDialog {
public:
    WCrashBoxDialog(const TCHAR *InCaption, const TCHAR *InMessage);
    ~WCrashBoxDialog();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual void VirtualSlot25();
    virtual void OnInitDialog();
    void OnCopy();
    void EndDialogTrue();
    void EndDialogFalse();

    WEdit Display;
    WCoolButton CopyButton;
    WCoolButton OkButton;
    WCoolButton CancelButton;
    FString Caption;
    FString Message;
};

#endif // VERSUS_WINDOW_DIALOGS_H
