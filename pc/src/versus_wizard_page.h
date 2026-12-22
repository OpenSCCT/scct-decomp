// versus_wizard_page.h -- one page of a wizard dialog, with the window it closes
//
// Follows versus_wizard_dialog.h, whose WWizardPage has all the virtual functions but not the member
// the base's OnCancel reads. The slots are those of the vtables around 0x10c0e414. The function names
// are ours.
#ifndef VERSUS_WIZARD_PAGE_H
#define VERSUS_WIZARD_PAGE_H

#include "versus_property_items.h"

class WDialog : public WWindow {
public:
    virtual void Show(UBOOL bShow);
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void LocalizeText(const TCHAR *Section, const TCHAR *Package);
};

class WWizardPage : public WDialog {
public:
    WWindow *Owner;

    virtual void VirtualSlot60();
    virtual WWizardPage *GetNext();
    virtual const TCHAR *GetBackText();
    virtual const TCHAR *GetNextText();
    virtual const TCHAR *GetFinishText();
    virtual const TCHAR *GetCancelText();
    virtual UBOOL GetShow();
    virtual void OnCancel();
};

#endif // VERSUS_WIZARD_PAGE_H
