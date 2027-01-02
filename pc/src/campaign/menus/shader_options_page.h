// shader_options_page.h -- the page with the options of the shaders
//
// The names are invented, except those of the page and its widgets, which the program looks up by their text.
#ifndef CAMPAIGN_MENUS_SHADER_OPTIONS_PAGE_H
#define CAMPAIGN_MENUS_SHADER_OPTIONS_PAGE_H

#include "page.h"
#include "../engine/client.h"

// P_ShaderAdvanced: 0x84 bytes. Vtable at VA 0x110e4adc.
class CShaderOptionsPage : public CMenuPage {
public:
    CShaderOptionsPage(CMenuManager *InManager);        // 0x25a9b0
    virtual ~CShaderOptionsPage();
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual bool FindWidgets();
    virtual void SetTexts();

    void SetShaderModel(INT InShaderModel);             // 0x25ab50
    bool IsChanged() const { return bChanged; }
    INT NeedsRestart();                                 // 0x25ab60
    void SetNeedsRestart(INT bInNeedsRestart);          // 0x25ab70
    // What the player has chosen, or what is in use without a choice.
    INT GetHDR();
    INT GetShadows();
    // Shows what is in use and what the card can do.
    void Refresh();
    // Uses what the player has chosen.
    void Apply();
    void UpdateButtons();                               // 0x25aef0

private:
    UClient *GetClient() { return (UClient *)Manager->GetInteraction()->GetViewport()->GetOuter(); }
    URenderDevice *GetRenderDevice() { return Manager->GetEngine()->GRenDev; }

    void Check(magma::CheckButton *Button, bool bOn);
    void UseHDR(INT Value);
    void UseShadows(INT Value);
    void UseParallaxMapping(INT Value);
    void UseToneMapping(INT Value);
    bool SetAlpha(magma::Content *Content, BYTE Alpha);
    void ShowOption(UBOOL bOn, bool bAvailable, magma::CheckButton *Button, magma::Text *Label, magma::Text *Value);

    INT bNeedsRestart;                                  // 0x40
    magma::CheckButton *HDRButton;                      // 0x44
    magma::CheckButton *ShadowsButton;                  // 0x48
    magma::CheckButton *ParallaxButton;                 // 0x4c
    magma::CheckButton *ToneButton;                     // 0x50
    magma::CheckButton *SkinButton;                     // 0x54
    magma::Text *HDRValue;                              // 0x58
    magma::Text *ShadowsValue;                          // 0x5c
    magma::Text *ParallaxValue;                         // 0x60
    magma::Text *ToneValue;                             // 0x64
    magma::Text *SkinValue;                             // 0x68
    magma::Text *HDRLabel;                              // 0x6c
    magma::Text *ShadowsLabel;                          // 0x70
    magma::Text *ParallaxLabel;                         // 0x74
    magma::Text *ToneLabel;                             // 0x78
    bool bChanged;                                      // 0x7c
    INT ShaderModel;                                    // 0x80, 2 or 3
};

#endif // CAMPAIGN_MENUS_SHADER_OPTIONS_PAGE_H
