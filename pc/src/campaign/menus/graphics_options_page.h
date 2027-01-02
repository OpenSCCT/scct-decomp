// graphics_options_page.h -- the page with the advanced settings of the display
//
// The names are invented, except those of the page and its widgets, which the program looks up by their text.
#ifndef CAMPAIGN_MENUS_GRAPHICS_OPTIONS_PAGE_H
#define CAMPAIGN_MENUS_GRAPHICS_OPTIONS_PAGE_H

#include "drop_list.h"
#include "settings_base_page.h"
#include "shader_options_page.h"

// VIEW: part of URenderDevice, to be joined with ../render/render_device.h
// Some of its questions have a bool for an answer there.
class CRenderDeviceQuestions {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual bool SupportsShaderModel2();
    virtual void VirtualSlot36();
    virtual bool SupportsShaderModel3();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual bool VirtualSlot40();
    virtual bool VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual bool GetHWShadowMapping();
    virtual bool GetVSync();
};

// P_DisplayAdvanced: 0xe4 bytes. Vtables at VA 0x110e5768, 0x110e5750 and 0x110e5744.
class CGraphicsOptionsPage : public CSettingsPage {
public:
    CGraphicsOptionsPage(CMenuManager *InManager);
    virtual ~CGraphicsOptionsPage();
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnPagePopped(magma::Page *Page, magma::Page *NewPage);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual bool FindWidgets();
    virtual void SetTexts();                            // 0x25fd90
    // CGraphicsOptionsPage::IsChanged: whether anything here or on the page of the shaders is changed; class and
    // method names are invented
    virtual bool IsChanged() { return bChanged || ShaderPage->IsChanged(); }
    virtual void Save();
    virtual void Refresh();
    virtual void ShowDefaults();

private:
    UClient *GetClient() { return (UClient *)Manager->GetInteraction()->GetViewport()->GetOuter(); }
    URenderDevice *GetRenderDevice() { return Manager->GetEngine()->GRenDev; }
    CRenderDeviceQuestions *GetQuestions() { return (CRenderDeviceQuestions *)GetRenderDevice(); }

    void UseShadowMapping(bool bOn);
    void UseVSync(bool bOn);
    void Restart();
    void Check(magma::CheckButton *CheckButton, bool bOn);
    void SaveConfig();
    void UseShaderModel(INT Value);
    void UseAntiAliasing(INT Value);
    void UseAnisotropy(INT Value);
    void UseTrilinear(INT Value);
    void UseShadowQuality(INT Value);
    void UseSpecular(INT Value);
    void UseHiResTextures(INT Value);
    void UpdateWidgets();

    INT bNeedsRestart;                                  // 0x44
    CShaderOptionsPage *ShaderPage;                     // 0x48
    magma::CheckButton *TrilinearButton;                // 0x4c
    magma::CheckButton *SpecularButton;                 // 0x50
    magma::CheckButton *HiResButton;                    // 0x54
    magma::Text *TrilinearValue;                        // 0x58
    magma::Text *SpecularValue;                         // 0x5c
    magma::Text *HiResValue;                            // 0x60
    magma::Widget *CatchAllButton;                      // 0x64, closes the open list
    magma::Widget *ShaderPageButton;                    // 0x68
    magma::Widget *OpenButton;                          // 0x6c, the button of the open list
    CDropList ShaderModelList;                          // 0x70
    CDropList AntiAliasingList;                         // 0x84
    CDropList AnisotropyList;                           // 0x98
    CDropList ShadowQualityList;                        // 0xac
    magma::Child *ShadowMappingLabel;                   // 0xc0
    magma::CheckButton *ShadowMappingButton;            // 0xc4
    magma::Child *ShadowMappingValueWidget;             // 0xc8
    magma::Text *ShadowMappingValue;                    // 0xcc
    magma::CheckButton *VSyncButton;                    // 0xd0
    magma::Text *VSyncValue;                            // 0xd4
    TArray<FString> AntiAliasingNames;                  // 0xd8
};

#endif // CAMPAIGN_MENUS_GRAPHICS_OPTIONS_PAGE_H
