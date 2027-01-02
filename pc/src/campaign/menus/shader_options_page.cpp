// shader_options_page.cpp -- the page with the options of the shaders
#include "shader_options_page.h"
#include "widget_access.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"
#include "../render/render_device.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id ShaderPageName;              // P_ShaderAdvanced
extern const magma::Id HDRButtonName;               // B_HDR_Rendering
extern const magma::Id ShadowsButtonName;           // B_High_Q_Shadows
extern const magma::Id ParallaxButtonName;          // B_Parallax_Mapping
extern const magma::Id ToneButtonName;              // B_Tone_Mapping
extern const magma::Id SkinButtonName;              // B_High_Q_Skin
extern const magma::Id HDRValueName;                // L_HDR_Rendering_Value
extern const magma::Id ShadowsValueName;            // L_High_Q_Shadows_Value
extern const magma::Id ParallaxValueName;           // L_Parallax_Mapping_Value
extern const magma::Id ToneValueName;               // L_Tone_Mapping_Value
extern const magma::Id SkinValueName;               // L_High_Q_Skin_Value
extern const magma::Id HDRLabelName;                // L_HDR_Rendering
extern const magma::Id ShadowsLabelName;            // L_High_Q_Shadows
extern const magma::Id ParallaxLabelName;           // L_Parallax_Mapping
extern const magma::Id ToneLabelName;               // L_Tone_Mapping

extern const TCHAR *GShaderTexts;                   // 0x111c23d8, L"MenuSettings"
// How much of a label and of a value shows when the option is not available, and when it is.
extern BYTE GLabelAlphas[2];                        // 0x111c23dc
extern BYTE GValueAlphas[2];                        // 0x111c23e0
// What the player has chosen on the page, -1 without a choice. The compiler has to know that no pointer reaches them.
// Each one has a section of its own, because the byte gate takes private data only at the start of one.
#pragma data_seg(".data$1")
static INT GChosenHDR = -1;                         // 0x111c23e4
#pragma data_seg(".data$2")
static INT GChosenShadows = -1;                     // 0x111c23e8
#pragma data_seg(".data$3")
static INT GChosenParallaxMapping = -1;             // 0x111c23ec
#pragma data_seg(".data$4")
static INT GChosenToneMapping = -1;                 // 0x111c23f0
#pragma data_seg()

// CShaderOptionsPage::SetTexts: the page P_ShaderAdvanced; class and method names are invented
void CShaderOptionsPage::SetTexts()
{
    SetWidgetText(Page, "L_HDR_Rendering", GShaderTexts, L"HDRRendering", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_High_Q_Shadows", GShaderTexts, L"HighQualityShadows", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_Parallax_Mapping", GShaderTexts, L"ParallaxMapping", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_Tone_Mapping", GShaderTexts, L"ToneMapping", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_High_Q_Skin", GShaderTexts, L"HighQualitySkin", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_Title", GShaderTexts, L"ShaderOptions", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_Accept", GShaderTexts, L"AcceptShaderOptions", L"Localization\\PreGame_PC", true);
}

// CShaderOptionsPage::Close: forgets the widgets; class and method names are invented
bool CShaderOptionsPage::Close()
{
    if (bOpened) {
        CMenuPage::Close();
        HDRButton = 0;
        ShadowsButton = 0;
        ParallaxButton = 0;
        ToneButton = 0;
        SkinButton = 0;
        HDRValue = 0;
        ShadowsValue = 0;
        ParallaxValue = 0;
        ToneValue = 0;
        SkinValue = 0;
        ToneLabel = 0;
        bChanged = false;
        bOpened = false;
    }
    return true;
}

// CShaderOptionsPage::~CShaderOptionsPage: closes the page; the class name is invented
CShaderOptionsPage::~CShaderOptionsPage()
{
    CShaderOptionsPage::Close();
}

// CShaderOptionsPage::FindWidgets: looks the widgets of the page up by name; class and method names are invented
bool CShaderOptionsPage::FindWidgets()
{
    Page = (magma::Page *)Package->FindArea(ShaderPageName);
    if (!Page)
        return false;
    HDRButton = (magma::CheckButton *)FindChild(Page, HDRButtonName);
    ShadowsButton = (magma::CheckButton *)FindChild(Page, ShadowsButtonName);
    ParallaxButton = (magma::CheckButton *)FindChild(Page, ParallaxButtonName);
    ToneButton = (magma::CheckButton *)FindChild(Page, ToneButtonName);
    SkinButton = (magma::CheckButton *)FindChild(Page, SkinButtonName);
    magma::Child *Child = FindChild(Page, HDRValueName);
    if (Child)
        HDRValue = (magma::Text *)Child->content;
    Child = FindChild(Page, ShadowsValueName);
    if (Child)
        ShadowsValue = (magma::Text *)Child->content;
    Child = FindChild(Page, ParallaxValueName);
    if (Child)
        ParallaxValue = (magma::Text *)Child->content;
    Child = FindChild(Page, ToneValueName);
    if (Child)
        ToneValue = (magma::Text *)Child->content;
    Child = FindChild(Page, SkinValueName);
    if (Child)
        SkinValue = (magma::Text *)Child->content;
    HDRLabel = (magma::Text *)FindContent(Page, HDRLabelName);
    ShadowsLabel = (magma::Text *)FindContent(Page, ShadowsLabelName);
    ParallaxLabel = (magma::Text *)FindContent(Page, ParallaxLabelName);
    ToneLabel = (magma::Text *)FindContent(Page, ToneLabelName);
    return true;
}

// CShaderOptionsPage::Check: turns a button on or off as a click would; class and method names are invented
void CShaderOptionsPage::Check(magma::CheckButton *Button, bool bOn)
{
    bool bChecked = bOn && Button->enabled;
    if (bChecked != Button->checked) {
        Button->SetChecked(bChecked);
        OnActivate(*Button);
    }
}

// CShaderOptionsPage::UseHDR: gives the setting to the render device; class and method names are invented
void CShaderOptionsPage::UseHDR(INT Value)
{
    URenderDevice *RenDev = GetRenderDevice();
    UClient *Client = GetClient();
    bool bOn;
    if (Value != 0 && Value != 1) {
        bOn = false;
        Client->HDR = 0;
    } else {
        bOn = Value != 0;
    }
    RenDev->VirtualSlot87(bOn);
    bNeedsRestart = 1;
}

// CShaderOptionsPage::GetHDR: the choice for HDR rendering; class and method names are invented
INT CShaderOptionsPage::GetHDR()
{
    return GChosenHDR == -1 ? GetClient()->HDR : GChosenHDR;
}

// CShaderOptionsPage::GetShadows: the choice for the soft shadows; class and method names are invented
INT CShaderOptionsPage::GetShadows()
{
    return GChosenShadows == -1 ? GetClient()->HQSoftShadows : GChosenShadows;
}

// CShaderOptionsPage::UseParallaxMapping: gives the setting to the render device; class and method names are invented
void CShaderOptionsPage::UseParallaxMapping(INT Value)
{
    URenderDevice *RenDev = GetRenderDevice();
    UClient *Client = GetClient();
    bool bOn;
    if (Value != 0 && Value != 1) {
        Client->ParallaxMapping = 0;
        bOn = false;
    } else {
        bOn = Value != 0;
    }
    RenDev->VirtualSlot88(bOn);
}

// CShaderOptionsPage::UseShadows: gives the setting to the render device; class and method names are invented
void CShaderOptionsPage::UseShadows(INT Value)
{
    URenderDevice *RenDev = GetRenderDevice();
    UClient *Client = GetClient();
    bool bOn;
    if (Value != 0 && Value != 1) {
        bOn = false;
        Client->HQSoftShadows = 0;
    } else {
        bOn = Value != 0;
    }
    RenDev->VirtualSlot82(bOn);
    bNeedsRestart = 1;
}

// CShaderOptionsPage::UseToneMapping: gives the setting to the render device; class and method names are invented
void CShaderOptionsPage::UseToneMapping(INT Value)
{
    URenderDevice *RenDev = GetRenderDevice();
    UClient *Client = GetClient();
    bool bOn;
    if (Value != 0 && Value != 1) {
        Client->ToneMapping = 0;
        bOn = false;
    } else {
        bOn = Value != 0;
    }
    RenDev->VirtualSlot90(bOn);
}

// CShaderOptionsPage::SetAlpha: how much of a widget shows, false without a keyframe; names are invented
bool CShaderOptionsPage::SetAlpha(magma::Content *Content, BYTE Alpha)
{
    magma::Keyframe *Key = Content->keyframe;
    if (Key) {
        magma::Color Color = Key->stateColor;
        Color.alpha = Alpha;
        Key->SetStateColor(Color);
    }
    return Key != 0;
}

// CShaderOptionsPage::Open: opens the page and uses the saved settings; class and method names are invented
bool CShaderOptionsPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    bool bResult = false;
    if (CMenuPage::Open(InPackage))
        bResult = true;
    bOpened = bResult;
    UClient *Client = GetClient();
    UseHDR(Client->HDR);
    UseShadows(Client->HQSoftShadows);
    UseParallaxMapping(Client->ParallaxMapping);
    UseToneMapping(Client->ToneMapping);
    Client->SaveConfig();
    return bOpened;
}

// CShaderOptionsPage::OnActivate: one of the five buttons was clicked; class and method names are invented
bool CShaderOptionsPage::OnActivate(magma::Widget &Widget)
{
    if (CMenuPage::OnActivate(Widget))
        return true;
    bool bHandled = false;
    if (Widget.id == HDRButtonName) {
        HDRValue->SetText(HDRButton->checked ? Localize(GShaderTexts, L"ON", L"Localization\\PreGame_PC", 0, 0, 1)
                                             : Localize(GShaderTexts, L"OFF", L"Localization\\PreGame_PC", 0, 0, 1));
        if (HDRButton->checked) {
            GChosenHDR = 1;
            ToneButton->SetEnabled(true);
        } else {
            GChosenHDR = 0;
            ToneButton->SetEnabled(false);
        }
        SetAlpha(ToneLabel, GChosenHDR ? 0x80 : 0x19);
        SetAlpha(ToneValue, GChosenHDR ? 0xc8 : 0x19);
        bHandled = true;
        bChanged = true;
    } else if (Widget.id == ShadowsButtonName) {
        ShadowsValue->SetText(ShadowsButton->checked
                                  ? Localize(GShaderTexts, L"ON", L"Localization\\PreGame_PC", 0, 0, 1)
                                  : Localize(GShaderTexts, L"OFF", L"Localization\\PreGame_PC", 0, 0, 1));
        GChosenShadows = ShadowsButton->checked ? 1 : 0;
        bChanged = true;
        bHandled = true;
    } else if (Widget.id == ParallaxButtonName) {
        ParallaxValue->SetText(ParallaxButton->checked
                                   ? Localize(GShaderTexts, L"ON", L"Localization\\PreGame_PC", 0, 0, 1)
                                   : Localize(GShaderTexts, L"OFF", L"Localization\\PreGame_PC", 0, 0, 1));
        GChosenParallaxMapping = ParallaxButton->checked ? 1 : 0;
        bChanged = true;
        bHandled = true;
    } else if (Widget.id == ToneButtonName) {
        ToneValue->SetText(ToneButton->checked ? Localize(GShaderTexts, L"ON", L"Localization\\PreGame_PC", 0, 0, 1)
                                               : Localize(GShaderTexts, L"OFF", L"Localization\\PreGame_PC", 0, 0, 1));
        GChosenToneMapping = ToneButton->checked ? 1 : 0;
        bChanged = true;
        bHandled = true;
    } else if (Widget.id == SkinButtonName) {
        SkinValue->SetText(SkinButton->checked ? Localize(GShaderTexts, L"ON", L"Localization\\PreGame_PC", 0, 0, 1)
                                               : Localize(GShaderTexts, L"OFF", L"Localization\\PreGame_PC", 0, 0, 1));
        bHandled = true;
        bChanged = true;
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// CShaderOptionsPage::ShowOption: the state of one option on the page; class and method names are invented
void CShaderOptionsPage::ShowOption(UBOOL bOn, bool bAvailable, magma::CheckButton *Button, magma::Text *Label,
                                    magma::Text *Value)
{
    bool bChecked = bOn && bAvailable;
    Button->SetChecked(bChecked);
    FString Text = Localize(GShaderTexts, bChecked ? L"ON" : L"OFF", L"Localization\\PreGame_PC", 0, 0, 1);
    Value->SetText(*Text);
    Button->SetEnabled(bAvailable);
    SetAlpha(Label, GLabelAlphas[bAvailable]);
    SetAlpha(Value, GValueAlphas[bAvailable]);
}

// CShaderOptionsPage::Refresh: shows what is in use and what the card can do; class and method names are invented
void CShaderOptionsPage::Refresh()
{
    URenderDevice *RenDev = GetRenderDevice();
    UClient *Client = GetClient();
    bool bHDR = ShaderModel == 2 && RenDev->VirtualSlot36() || ShaderModel == 3 && RenDev->VirtualSlot38();
    ShowOption(Client->HDR, bHDR, HDRButton, HDRLabel, HDRValue);
    ShowOption(Client->ToneMapping, Client->HDR && bHDR, ToneButton, ToneLabel, ToneValue);
    ShowOption(Client->ParallaxMapping, true, ParallaxButton, ParallaxLabel, ParallaxValue);
    ShowOption(Client->HQSoftShadows, RenDev->VirtualSlot39(), ShadowsButton, ShadowsLabel, ShadowsValue);
}

// CShaderOptionsPage::Apply: uses and saves what the player has chosen; class and method names are invented
void CShaderOptionsPage::Apply()
{
    URenderDevice *RenDev = GetRenderDevice();
    UClient *Client = GetClient();
    bNeedsRestart = 0;
    bool bHDR = ShaderModel == 2 && RenDev->VirtualSlot36() || ShaderModel == 3 && RenDev->VirtualSlot38();
    if (GChosenHDR != -1 && bHDR) {
        INT Value = GChosenHDR;
        Client->HDR = Value;
        UseHDR(Value);
    }
    if (GChosenShadows != -1 && RenDev->VirtualSlot39()) {
        INT Value = GChosenShadows;
        Client->HQSoftShadows = Value;
        UseShadows(Value);
    }
    if (GChosenParallaxMapping != -1) {
        INT Value = GChosenParallaxMapping;
        Client->ParallaxMapping = Value;
        UseParallaxMapping(Value);
    }
    if (HDRButton->enabled && HDRButton->checked && GChosenToneMapping != -1) {
        INT Value = GChosenToneMapping;
        Client->ToneMapping = Value;
        UseToneMapping(Value);
    }
    GChosenHDR = -1;
    GChosenShadows = -1;
    GChosenParallaxMapping = -1;
    GChosenToneMapping = -1;
    Refresh();
    Client->SaveConfig();
    bChanged = false;
}
