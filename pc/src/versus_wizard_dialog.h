// versus_wizard_dialog.h -- the wizard dialog and its pages, with their virtual functions
//
// The slots and offsets are the ones the retail code of the two classes uses. The function names
// are ours, taken from what the wizard does with each.
#ifndef VERSUS_WIZARD_DIALOG_H
#define VERSUS_WIZARD_DIALOG_H

#include "versus_property_items.h"

#define WM_SETICON 0x0080
#define ICON_BIG 1
#define IDICON_WIZARD ((const TCHAR *)128)

__declspec(dllimport) void *__stdcall LoadIconX(void *Instance, const TCHAR *Name);

class WDialog : public WWindow {
public:
    virtual void Show(UBOOL bShow);
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void LocalizeText(const TCHAR *Section, const TCHAR *Package);
    void OnInitDialog();
    void OpenChildWindow(INT InControlId, UBOOL bVisible);
};

class WWizardPage : public WDialog {
public:
    virtual void VirtualSlot60();
    virtual WWizardPage *GetNext();
    virtual const TCHAR *GetBackText();
    virtual const TCHAR *GetNextText();
    virtual const TCHAR *GetFinishText();
    virtual const TCHAR *GetCancelText();
    virtual UBOOL GetShow();
    virtual void OnCancel();
};

class WWizardDialog : public WDialog {
public:
    WCoolButton BackButton;
    WCoolButton NextButton;
    WCoolButton FinishButton;
    WCoolButton CancelButton;
    WLabel PageHolder;
    TArray<WWizardPage *> Pages;

    virtual void Advance(WWizardPage *NewPage);
    virtual void RefreshPage();
    virtual void OnBack();
    virtual void OnNext();
    virtual void VirtualSlot64();
    virtual void OnCancel();
    virtual UBOOL VirtualSlot55();
    virtual void OnDestroy();
    void OnInitDialog();
};

#endif // VERSUS_WIZARD_DIALOG_H
