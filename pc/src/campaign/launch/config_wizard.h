// config_wizard.h -- the wizard of the launcher: it chooses the renderer at the first start and helps after a crash
//
// The class names are the texts of the GetWindowClassName functions. The other names are those of the same classes in
// Versus or, for the pages that Versus lacks, invented.
#ifndef CAMPAIGN_LAUNCH_CONFIG_WIZARD_H
#define CAMPAIGN_LAUNCH_CONFIG_WIZARD_H

#include "../window/dialog.h"
#include "../window/windows_bitmap.h"
#include "../object/registry_object_info.h"

// The wizard with a picture beside its pages (table 0x110b9470).
class WConfigWizard : public WWizardDialog {
public:
    WConfigWizard();
    ~WConfigWizard();
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual void OnInitDialog();

    WLabel LogoStatic;
    FWindowsBitmap LogoBitmap;
    INT unk_330;
    FString Title;
};

// The page that chooses which safe options the game starts with (table 0x110b95b8).
class WConfigPageSafeOptions : public WWizardPage {
public:
    WConfigPageSafeOptions(WWizardDialog *InWizard);
    ~WConfigPageSafeOptions();
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual void OnInitDialog();
    virtual WWizardPage *GetNext();
    virtual const TCHAR *GetNextText();

    WWizardDialog *Wizard;
    WButton NoSoundButton;
    WButton No3DSoundButton;
    WButton No3DVideoButton;
    WButton NoDirectDrawButton;
    WButton DefaultResButton;
    WButton ResetConfigButton;
    WButton NoProcessorButton;
    WButton NoJoyButton;
};

// The page that lists the renderers (table 0x110baf08).
class WConfigPageRenderer : public WWizardPage {
public:
    WConfigPageRenderer(WWizardDialog *InWizard);
    ~WConfigPageRenderer();
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual void OnPaint();
    virtual void OnInitDialog();
    virtual void OnPageShown();
    virtual WWizardPage *GetNext();
    FString GetCurrentDriver();             // 0xd0d0
    void RefreshList();                     // 0x1d530
    void ShowDescription();                 // 0x14090

    WWizardDialog *Wizard;
    WListBox RendererList;
    WButton ShowCompatibleButton;
    WButton ShowAllButton;
    WLabel DescriptionLabel;
    INT PaintCount;
    TArray<FRegistryObjectInfo> Classes;
};

// The page that tells which level of detail suits the machine (table 0x110bb0e8).
class WConfigPageDetail : public WWizardPage {
public:
    WConfigPageDetail(WWizardDialog *InWizard);
    ~WConfigPageDetail();
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual void OnInitDialog();
    virtual WWizardPage *GetNext();

    WWizardDialog *Wizard;
    WEdit DetailEdit;
};

#define DIALOG_FIRST_TIME 2019              // a resource of the module, name invented

// The last page before the first start (table 0x110bb610).
class WConfigPageFirstTime : public WWizardPage {
public:
    WConfigPageFirstTime(WWizardDialog *InWizard)
        : WWizardPage(L"ConfigPageFirstTime", DIALOG_FIRST_TIME, InWizard), Wizard(InWizard) {}
    ~WConfigPageFirstTime();
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual WWizardPage *GetNext();
    virtual const TCHAR *GetNextText();

    WWizardDialog *Wizard;
};

// The page that asks for current drivers of the graphics card (table 0x110bb770).
class WConfigPageDriver : public WWizardPage {
public:
    WConfigPageDriver(WWizardDialog *InWizard);
    ~WConfigPageDriver();
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual void OnInitDialog();
    virtual WWizardPage *GetNext();

    WWizardDialog *Wizard;
    WUrlButton WebButton;
    WLabel CardLabel;
};

// The page that offers the ways to go on after a failed start (table 0x110bbab0).
class WConfigPageSafeMode : public WWizardPage {
public:
    WConfigPageSafeMode(WWizardDialog *InWizard);
    ~WConfigPageSafeMode();
    virtual const TCHAR *GetPackageName();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual const TCHAR *GetNextText();
    void OnRunButton();                     // 0x7ac0
    void OnVideoButton();                   // 0x21390
    void OnSafeOptionsButton();             // 0x14120
    void OnWebButton();                     // 0x7b10

    WWizardDialog *Wizard;
    WCoolButton RunButton;
    WCoolButton VideoButton;
    WCoolButton SafeOptionsButton;
    WCoolButton WebButton;
};

#endif // CAMPAIGN_LAUNCH_CONFIG_WIZARD_H
