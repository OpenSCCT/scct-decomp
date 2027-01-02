// graphics_options_page.cpp -- the page with the advanced settings of the display
#include "graphics_options_page.h"
#include "../actor/controllers.h"
#include "../core/app_text.h"
#include "../core/compiled_out_check.h"
#include "../engine/engine.h"
#include "../engine/viewport.h"
#include "../render/render_device.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id GraphicsPageName;            // P_DisplayAdvanced
extern const magma::Id ShaderModelButtonName;       // B_Shader
extern const magma::Id AntiAliasingButtonName;      // B_Antialiasing
extern const magma::Id AnisotropyButtonName;        // B_TextureFiltering
extern const magma::Id ShadowQualityButtonName;     // B_ShadowResolution
extern const magma::Id ShaderModelListName;         // Lst_Shader
extern const magma::Id AntiAliasingListName;        // Lst_Antialiasing
extern const magma::Id AnisotropyListName;          // Lst_Filtering
extern const magma::Id ShadowQualityListName;       // Lst_Shadow
extern const magma::Id SpecularButtonName;          // B_Specular
extern const magma::Id TrilinearButtonName;         // B_Trilinear
extern const magma::Id CatchAllListsButtonName;     // B_EmptyCatchAllButton
extern const magma::Id SpecularValueName;           // L_SpecularValue
extern const magma::Id TrilinearValueName;          // L_TrilinearValue
extern const magma::Id ShaderPageButtonName;        // B_option_shader
extern const magma::Id HiResValueName;              // L_TextureHighResValue
extern const magma::Id HiResButtonName;             // B_TextureHighRes
extern const magma::Id ShadowMappingLabelName;      // L_ShadowMapping
extern const magma::Id ShadowMappingValueName;      // L_ShadowMappingValue
extern const magma::Id VSyncValueName;              // L_Vertical_sync_Value1
extern const magma::Id ShadowMappingButtonName;     // B_ShadowMapping
extern const magma::Id VSyncButtonName;             // B_Vertical_sync

// A value that a setting can have and the key of its text. The last one of a list has the number -1.
struct FSettingChoice {
    INT Number;
    INT Value;
    const TCHAR *Key;
};

extern FSettingChoice GAnisotropyChoices[];         // 0x111c23f8
extern FSettingChoice GShaderModelChoices[];        // 0x111c2440
extern FSettingChoice GSwitchChoices[];             // 0x111c2470
extern FSettingChoice *GSpecularChoices;            // 0x111c2494
extern FSettingChoice *GTrilinearChoices;           // 0x111c2498
extern FSettingChoice *GHiResChoices;               // 0x111c249c
extern FSettingChoice GShadowQualityChoices[];      // 0x111c24a0
// VIEW: part of magma::Page, to be joined with ../magma/children.h, where the function is in line.
class CFocusPage {
public:
    void SetFocused(magma::Widget *Widget);         // 0x431350
};

// What the player has chosen on the page, -1 without a choice. The compiler has to know that no pointer reaches them.
// Each one has a section of its own, because the byte gate takes private data only at the start of one.
#pragma data_seg(".data$1")
static INT GChosenSpecular = -1;                    // 0x111c24d0
#pragma data_seg(".data$2")
static INT GChosenTrilinear = -1;                   // 0x111c24d4
#pragma data_seg(".data$3")
static INT GChosenAntiAliasing = -1;                // 0x111c24d8
#pragma data_seg(".data$4")
static INT GChosenAnisotropy = -1;                  // 0x111c24dc
#pragma data_seg(".data$5")
static INT GChosenShaderModel = -1;                 // 0x111c24e0
#pragma data_seg(".data$6")
static INT GChosenShadowQuality = -1;               // 0x111c24e4
#pragma data_seg(".data$7")
static INT GChosenHiResTextures = -1;               // 0x111c24e8
#pragma data_seg(".data$8")
static INT GChosenShadowMapping = -1;               // 0x111c24ec
#pragma data_seg(".data$9")
static INT GChosenVSync = -1;                       // 0x111c24f0
// The kept settings still have to go to the render device.
#pragma data_seg(".data$10")
static bool GUsesSettingsFirst = true;              // 0x111c24f8
#pragma data_seg()
extern const TCHAR *GGraphicsTexts;                 // 0x111c24f4, L"MenuSettings"

// CGraphicsOptionsPage::Close: forgets the widgets; class and method names are invented
bool CGraphicsOptionsPage::Close()
{
    if (bOpened) {
        CSettingsPage::Close();
        ShaderPage->Close();
        SpecularButton = 0;
        TrilinearButton = 0;
        TrilinearValue = 0;
        SpecularValue = 0;
        HiResValue = 0;
        CatchAllButton = 0;
        ShaderPageButton = 0;
        OpenButton = 0;
        ShadowMappingValueWidget = 0;
        ShadowMappingLabel = 0;
        ShadowMappingValue = 0;
        bOpened = false;
    }
    return true;
}

// CGraphicsOptionsPage::UseShadowMapping: gives the setting to the render device; class and method names are invented
void CGraphicsOptionsPage::UseShadowMapping(bool bOn)
{
    GetRenderDevice()->SetHWShadowMapping(bOn);
    bNeedsRestart = 1;
}

// CGraphicsOptionsPage::UseVSync: gives the setting to the render device; class and method names are invented
void CGraphicsOptionsPage::UseVSync(bool bOn)
{
    GetRenderDevice()->SetVSync(bOn);
    bNeedsRestart = 1;
}

// CGraphicsOptionsPage::Restart: starts the render device again in the same size; class and method names are invented
void CGraphicsOptionsPage::Restart()
{
    URenderDevice *RenDev = GetRenderDevice();
    UViewport *Viewport = Manager->GetInteraction()->GetViewport();
    INT SizeX = Manager->GetInteraction()->GetViewport()->SizeX;
    INT SizeY = Manager->GetInteraction()->GetViewport()->SizeY;
    UBOOL bFullscreen = Manager->GetInteraction()->GetViewport()->IsFullscreen();
    RenDev->SetRes(Viewport, SizeX, SizeY, bFullscreen, 0);
    bNeedsRestart = 0;
    ShaderPage->SetNeedsRestart(0);
}

// CGraphicsOptionsPage::Check: turns a button on or off as a click would; class and method names are invented
void CGraphicsOptionsPage::Check(magma::CheckButton *CheckButton, bool bOn)
{
    bool bChecked = bOn && CheckButton->enabled;
    if (bChecked != CheckButton->checked) {
        CheckButton->SetChecked(bChecked);
        OnActivate(*CheckButton);
    }
}

// CGraphicsOptionsPage::ShowDefaults: takes the plain settings; class and method names are invented
void CGraphicsOptionsPage::ShowDefaults()
{
    UClient *Client = GetClient();
    if ((GChosenShaderModel == -1 ? Client->ShaderModel : GChosenShaderModel) != 1)
        ShaderModelList.Select(0, this);
    if ((GChosenAntiAliasing == -1 ? Client->AntiAliasing : GChosenAntiAliasing) != 0)
        AntiAliasingList.Select(0, this);
    if ((GChosenAnisotropy == -1 ? Client->Anisotropy : GChosenAnisotropy) != 1)
        AnisotropyList.Select(0, this);
    if ((GChosenShadowQuality == -1 ? Client->ShadowQuality : GChosenShadowQuality) != 1)
        ShadowQualityList.Select(1, this);
    Check(SpecularButton, true);
    Check(TrilinearButton, true);
    Check(HiResButton, false);
    Check(ShadowMappingButton, false);
    Check(VSyncButton, false);
    ShaderPage->UpdateButtons();
}

// CGraphicsOptionsPage::SaveConfig: keeps the settings in the files; class and method names are invented
void CGraphicsOptionsPage::SaveConfig()
{
    GetClient()->SaveConfig();
    GetRenderDevice()->SaveSettings();
}

// CGraphicsOptionsPage::UseShaderModel: gives the setting to the render device, or 1 when the card cannot do it;
// class and method names are invented
void CGraphicsOptionsPage::UseShaderModel(INT Value)
{
    CRenderDeviceQuestions *Questions = GetQuestions();
    UClient *Client = GetClient();
    if (Value >= 1 && Value <= 3) {
        if ((Value == 3 && !Questions->SupportsShaderModel3())
            || (Value == 2 && !Questions->SupportsShaderModel2())) {
            ((URenderDevice *)Questions)->SetShaderLevel(1);
            Client->ShaderModel = 1;
            bNeedsRestart = 1;
        } else {
            bNeedsRestart = 1;
            ((URenderDevice *)Questions)->SetShaderLevel(Value);
        }
    } else {
        ((URenderDevice *)Questions)->SetShaderLevel(1);
        Client->ShaderModel = 1;
        bNeedsRestart = 1;
    }
}

// CGraphicsOptionsPage::UseAntiAliasing: gives the setting to the render device; class and method names are invented
void CGraphicsOptionsPage::UseAntiAliasing(INT Value)
{
    UClient *Client = GetClient();
    Client->AntiAliasing = Clamp(Value, 0, AntiAliasingNames.Num() - 1);
    GetRenderDevice()->SetMultiSampleMode(Client->AntiAliasing);
    bNeedsRestart = 1;
}

// CGraphicsOptionsPage::UseAnisotropy: gives the setting to the render device, or 1 when the card cannot do it;
// class and method names are invented
void CGraphicsOptionsPage::UseAnisotropy(INT Value)
{
    URenderDevice *RenDev = GetRenderDevice();
    UClient *Client = GetClient();
    if (Value > (INT)RenDev->GetMaxAnisotropy()) {
        RenDev->SetAnisotropy(1);
        Client->Anisotropy = 1;
    } else if (Value != 1 && Value != 2 && Value != 4 && Value != 8 && Value != 16) {
        Client->Anisotropy = 1;
        RenDev->SetAnisotropy(1);
    } else {
        RenDev->SetAnisotropy(Value);
    }
}

// CGraphicsOptionsPage::UseTrilinear: gives the setting to the render device; class and method names are invented
void CGraphicsOptionsPage::UseTrilinear(INT Value)
{
    URenderDevice *RenDev = GetRenderDevice();
    UClient *Client = GetClient();
    Client->Trilinear = Value != 0;
    if (Value == 0)
        RenDev->VirtualSlot78(false);
    else
        RenDev->VirtualSlot78(true);
}

// CGraphicsOptionsPage::UseShadowQuality: sets the size of the shadow textures; class and method names are invented
void CGraphicsOptionsPage::UseShadowQuality(INT Value)
{
    URenderDevice *RenDev = GetRenderDevice();
    UClient *Client = GetClient();
    if (RenDev->GetVideoMemory() < 0 && Value == 2) {
        RenDev->VirtualSlot81(1024, 1024);
        bNeedsRestart = 1;
        Client->ShadowQuality = 1;
        return;
    }
    if (Value == 0) {
        RenDev->VirtualSlot81(512, 512);
    } else if (Value == 1) {
        RenDev->VirtualSlot81(1024, 1024);
    } else if (Value == 2) {
        RenDev->VirtualSlot81(2048, 2048);
    } else {
        Client->ShadowQuality = 1;
        RenDev->VirtualSlot81(1024, 1024);
    }
    bNeedsRestart = 1;
}

// CGraphicsOptionsPage::UseSpecular: gives the setting to the player; class and method names are invented
void CGraphicsOptionsPage::UseSpecular(INT Value)
{
    GetClient()->Specular = Value != 0;
    Manager->GetInteraction()->GetViewport()->Actor->bEnableSpecular = Value;
}

// CGraphicsOptionsPage::UseHiResTextures: gives the setting to the render device; class and method names are invented
void CGraphicsOptionsPage::UseHiResTextures(INT Value)
{
    URenderDevice *RenDev = GetRenderDevice();
    UClient *Client = GetClient();
    Client->HiResTextures = Value != 0;
    if (Value == 0) {
        RenDev->VirtualSlot89(false);
        bNeedsRestart = 1;
    } else {
        RenDev->VirtualSlot89(true);
        bNeedsRestart = 1;
    }
}

// CGraphicsOptionsPage::FindWidgets: looks the widgets of the page up by name; class and method names are invented
bool CGraphicsOptionsPage::FindWidgets()
{
    Page = (magma::Page *)Package->FindArea(GraphicsPageName);
    if (!Page)
        return false;
    ShaderModelList.FindWidgets(Page, ShaderModelListName, this, ShaderModelButtonName);
    AntiAliasingList.FindWidgets(Page, AntiAliasingListName, this, AntiAliasingButtonName);
    AnisotropyList.FindWidgets(Page, AnisotropyListName, this, AnisotropyButtonName);
    ShadowQualityList.FindWidgets(Page, ShadowQualityListName, this, ShadowQualityButtonName);
    SpecularButton = (magma::CheckButton *)FindChild(Page, SpecularButtonName);
    HiResButton = (magma::CheckButton *)FindChild(Page, HiResButtonName);
    TrilinearButton = (magma::CheckButton *)FindChild(Page, TrilinearButtonName);
    magma::Child *Child = FindChild(Page, SpecularValueName);
    if (Child)
        SpecularValue = (magma::Text *)Child->content;
    Child = FindChild(Page, TrilinearValueName);
    if (Child)
        TrilinearValue = (magma::Text *)Child->content;
    Child = FindChild(Page, HiResValueName);
    if (Child)
        HiResValue = (magma::Text *)Child->content;
    ShadowMappingLabel = FindChild(Page, ShadowMappingLabelName);
    ShadowMappingButton = (magma::CheckButton *)FindChild(Page, ShadowMappingButtonName);
    ShadowMappingValueWidget = FindChild(Page, ShadowMappingValueName);
    if (ShadowMappingValueWidget)
        ShadowMappingValue = (magma::Text *)ShadowMappingValueWidget->content;
    VSyncButton = (magma::CheckButton *)FindChild(Page, VSyncButtonName);
    Child = FindChild(Page, VSyncValueName);
    if (Child)
        VSyncValue = (magma::Text *)Child->content;
    CatchAllButton = (magma::Widget *)FindChild(Page, CatchAllListsButtonName);
    ShaderPageButton = (magma::Widget *)FindChild(Page, ShaderPageButtonName);
    return true;
}

// CGraphicsOptionsPage::Save: uses and keeps what the player has chosen; class and method names are invented
void CGraphicsOptionsPage::Save()
{
    UClient *Client = GetClient();
    bNeedsRestart = 0;
    if (GChosenShaderModel != -1) {
        Client->ShaderModel = GChosenShaderModel;
        UseShaderModel(GChosenShaderModel);
    }
    if (GChosenTrilinear != -1) {
        Client->Trilinear = GChosenTrilinear;
        UseTrilinear(GChosenTrilinear);
    }
    if (GChosenSpecular != -1) {
        Client->Specular = GChosenSpecular;
        UseSpecular(GChosenSpecular);
    }
    if (GChosenAntiAliasing != -1 && Client->AntiAliasing != GChosenAntiAliasing) {
        Client->AntiAliasing = GChosenAntiAliasing;
        UseAntiAliasing(GChosenAntiAliasing);
    }
    if (GChosenShadowQuality != -1) {
        Client->ShadowQuality = GChosenShadowQuality;
        UseShadowQuality(GChosenShadowQuality);
    }
    if (GChosenAnisotropy != -1) {
        Client->Anisotropy = GChosenAnisotropy;
        UseAnisotropy(GChosenAnisotropy);
    }
    if (GChosenHiResTextures != -1) {
        Client->HiResTextures = GChosenHiResTextures;
        UseHiResTextures(GChosenHiResTextures);
    }
    if (GChosenShadowMapping != -1)
        UseShadowMapping(GChosenShadowMapping != 0);
    if (GChosenVSync != -1)
        UseVSync(GChosenVSync != 0);
    GChosenSpecular = -1;
    GChosenTrilinear = -1;
    GChosenAntiAliasing = -1;
    GChosenAnisotropy = -1;
    GChosenShaderModel = -1;
    GChosenShadowQuality = -1;
    GChosenHiResTextures = -1;
    GChosenShadowMapping = -1;
    GChosenVSync = -1;
    Refresh();
    SaveConfig();
    ShaderPage->Apply();
    if (bNeedsRestart || ShaderPage->NeedsRestart())
        Restart();
    bChanged = false;
}

// CGraphicsOptionsPage::CGraphicsOptionsPage: makes the page of the shaders as well; the class name is invented
CGraphicsOptionsPage::CGraphicsOptionsPage(CMenuManager *InManager)
    : CSettingsPage(InManager), ShaderPage(new CShaderOptionsPage(InManager)), TrilinearButton(0), SpecularButton(0),
      HiResButton(0), TrilinearValue(0), SpecularValue(0), CatchAllButton(0), ShaderPageButton(0), OpenButton(0),
      ShadowMappingLabel(0), ShadowMappingButton(0), ShadowMappingValueWidget(0), ShadowMappingValue(0),
      VSyncButton(0), VSyncValue(0)
{
    bNeedsRestart = 0;
}

// CGraphicsOptionsPage::~CGraphicsOptionsPage: closes the page; the class name is invented
CGraphicsOptionsPage::~CGraphicsOptionsPage()
{
    CGraphicsOptionsPage::Close();
    delete ShaderPage;
    ShaderPage = 0;
}

// CGraphicsOptionsPage::Open: fills the lists and uses the kept settings once; class and method names are invented
bool CGraphicsOptionsPage::Open(magma::Package *InPackage)
{
    check(InPackage);
    if (bOpened)
        return true;
    bool bResult = false;
    if (CSettingsPage::Open(InPackage)) {
        ShaderPage->Open(InPackage);
        CatchAllButton->SetVisible(false);
        ShaderModelList.Show(false);
        AntiAliasingList.Show(false);
        AnisotropyList.Show(false);
        ShadowQualityList.Show(false);
        URenderDevice *RenDev = GetRenderDevice();
        RenDev->GetMultiSampleNames(AntiAliasingNames);
        for (INT i = 0; i < AntiAliasingNames.Num(); i++)
            AntiAliasingNames(i) = Localize(GGraphicsTexts, *AntiAliasingNames(i), L"Localization\\PreGame_PC", 0, 0, 1);
        AntiAliasingList.Fill(AntiAliasingNames);
        INT MaxAnisotropy = RenDev->GetMaxAnisotropy();
        TArray<FString> AnisotropyNames;
        for (INT j = 0; j < MaxAnisotropy; j++) {
            if (GAnisotropyChoices[j].Number == -1)
                break;
            new(AnisotropyNames) FString(Localize(GGraphicsTexts, GAnisotropyChoices[j].Key, L"Localization\\PreGame_PC", 0, 0, 1));
        }
        AnisotropyList.Fill(AnisotropyNames);
        TArray<FString> ShadowQualityNames;
        new(ShadowQualityNames) FString(Localize(GGraphicsTexts, GShadowQualityChoices[0].Key, L"Localization\\PreGame_PC", 0, 0, 1));
        new(ShadowQualityNames) FString(Localize(GGraphicsTexts, GShadowQualityChoices[1].Key, L"Localization\\PreGame_PC", 0, 0, 1));
        if (RenDev->GetVideoMemory() >= 0)
            new(ShadowQualityNames) FString(Localize(GGraphicsTexts, GShadowQualityChoices[2].Key, L"Localization\\PreGame_PC", 0, 0, 1));
        ShadowQualityList.Fill(ShadowQualityNames);
        TArray<FString> ShaderModelNames;
        new(ShaderModelNames) FString(Localize(GGraphicsTexts, GShaderModelChoices[0].Key, L"Localization\\PreGame_PC", 0, 0, 1));
        if (((CRenderDeviceQuestions *)RenDev)->SupportsShaderModel2()) {
            new(ShaderModelNames) FString(Localize(GGraphicsTexts, GShaderModelChoices[1].Key, L"Localization\\PreGame_PC", 0, 0, 1));
        } else {
            GShaderModelChoices[1].Value = GShaderModelChoices[2].Value;
            GShaderModelChoices[1].Key = GShaderModelChoices[2].Key;
        }
        if (((CRenderDeviceQuestions *)RenDev)->SupportsShaderModel3())
            new(ShaderModelNames) FString(Localize(GGraphicsTexts, GShaderModelChoices[2].Key, L"Localization\\PreGame_PC", 0, 0, 1));
        ShaderModelList.Fill(ShaderModelNames);
        bResult = true;
    }
    bOpened = bResult;
    if (GUsesSettingsFirst) {
        bNeedsRestart = 0;
        UClient *Client = GetClient();
        check(Client);
        UseSpecular(Client->Specular);
        UseAnisotropy(Client->Anisotropy);
        UseAntiAliasing(Client->AntiAliasing);
        UseShaderModel(Client->ShaderModel);
        UseShadowQuality(Client->ShadowQuality);
        UseTrilinear(Client->Trilinear);
        UseHiResTextures(Client->HiResTextures);
        UseShadowMapping(GetQuestions()->GetHWShadowMapping());
        UseVSync(GetQuestions()->GetVSync());
        Restart();
        SaveConfig();
        GUsesSettingsFirst = false;
    }
    return bOpened;
}

// CGraphicsOptionsPage::UpdateWidgets: what HDR rendering and the shaders leave to choose; class and method names are
// invented
void CGraphicsOptionsPage::UpdateWidgets()
{
    UClient *Client = GetClient();
    INT ShaderModel = GChosenShaderModel != -1 ? GChosenShaderModel : Client->ShaderModel;
    if ((ShaderModel == 2 || ShaderModel == 3) && ShaderPage->GetHDR()) {
        AntiAliasingNames(0) = Localize(GGraphicsTexts, L"DISABLED", L"Localization\\PreGame_PC", 0, 0, 1);
        AntiAliasingList.Fill(AntiAliasingNames);
        AntiAliasingList.SetText(AntiAliasingNames(0));
        if ((GChosenAntiAliasing == -1 ? Client->AntiAliasing : GChosenAntiAliasing) != 0)
            AntiAliasingList.Select(0, this);
        AntiAliasingList.Button->SetEnabled(false);
    } else {
        AntiAliasingNames(0) = Localize(GGraphicsTexts, L"NONE", L"Localization\\PreGame_PC", 0, 0, 1);
        AntiAliasingList.Fill(AntiAliasingNames);
        if ((GChosenAntiAliasing == -1 ? Client->AntiAliasing : GChosenAntiAliasing) == 0)
            AntiAliasingList.SetText(AntiAliasingNames(0));
    }
    CRenderDeviceQuestions *Questions = GetQuestions();
    bool bAvailable;
    if ((ShaderModel == 2 || ShaderModel == 3) && ShaderPage->GetShadows())
        bAvailable = Questions->VirtualSlot41();
    else
        bAvailable = Questions->VirtualSlot40();
    if (!bAvailable)
        Check(ShadowMappingButton, false);
    ShadowMappingButton->SetEnabled(bAvailable);
    for (INT i = 1; i < ShadowMappingLabel->GetKeyCount(); i++) {
        magma::TimedKey *Key = ShadowMappingLabel->GetKey(i);
        magma::Color Color = Key->value->stateColor;
        Color.alpha = bAvailable ? 100 : 25;
        Key->value->SetStateColor(Color);
    }
    for (INT j = 0; j < ShadowMappingValueWidget->GetKeyCount(); j++) {
        magma::TimedKey *Key = ShadowMappingValueWidget->GetKey(j);
        magma::Color Color = Key->value->stateColor;
        Color.alpha = bAvailable ? 200 : 25;
        Key->value->SetStateColor(Color);
    }
}

// CGraphicsOptionsPage::OnActivate: opens a list, takes a choice or a switch; class and method names are invented
bool CGraphicsOptionsPage::OnActivate(magma::Widget &Widget)
{
    if (CSettingsPage::OnActivate(Widget))
        return true;
    bool bResult = false;
    if (Widget.GetId() == ShaderModelButtonName) {
        if (ShaderModelList.GetLineCount() > 1) {
            ((CFocusPage *)Page)->SetFocused(ShaderModelList.ListWidget);
            ShaderModelList.Show(true);
            CatchAllButton->SetVisible(true);
            OpenButton = ShaderModelList.Button;
        }
        bResult = true;
    } else if (Widget.GetId() == AntiAliasingButtonName) {
        if (AntiAliasingList.GetLineCount() > 1) {
            ((CFocusPage *)Page)->SetFocused(AntiAliasingList.ListWidget);
            AntiAliasingList.Show(true);
            CatchAllButton->SetVisible(true);
            OpenButton = AntiAliasingList.Button;
        }
        bResult = true;
    } else if (Widget.GetId() == AnisotropyButtonName) {
        if (AnisotropyList.GetLineCount() > 1) {
            ((CFocusPage *)Page)->SetFocused(AnisotropyList.ListWidget);
            AnisotropyList.Show(true);
            CatchAllButton->SetVisible(true);
            OpenButton = AnisotropyList.Button;
        }
        bResult = true;
    } else if (Widget.GetId() == ShadowQualityButtonName) {
        if (ShadowQualityList.GetLineCount() > 1) {
            ((CFocusPage *)Page)->SetFocused(ShadowQualityList.ListWidget);
            ShadowQualityList.Show(true);
            CatchAllButton->SetVisible(true);
            OpenButton = ShadowQualityList.Button;
        }
        bResult = true;
    } else if (Widget.GetId() == ShaderModelList.ListWidget->GetId()) {
        ShaderModelList.Show(false);
        CatchAllButton->SetVisible(false);
        if (OpenButton) {
            ((CFocusPage *)Page)->SetFocused(OpenButton);
            OpenButton = 0;
        }
        INT Index = ShaderModelList.List->selected;
        INT Value = GShaderModelChoices[Index].Value;
        ShaderPageButton->SetVisible(Value == GShaderModelChoices[1].Value || Value == GShaderModelChoices[2].Value);
        ShaderPage->SetShaderModel(Value);
        ShaderPage->Refresh();
        FString Text(Localize(GGraphicsTexts, GShaderModelChoices[Index].Key, L"Localization\\PreGame_PC", 0, 0, 1));
        ShaderModelList.SetText(Text);
        GChosenShaderModel = Value;
        bChanged = true;
        UpdateWidgets();
        bResult = true;
    } else if (Widget.GetId() == AntiAliasingList.ListWidget->GetId()) {
        AntiAliasingList.Show(false);
        CatchAllButton->SetVisible(false);
        if (OpenButton) {
            ((CFocusPage *)Page)->SetFocused(OpenButton);
            OpenButton = 0;
        }
        INT Index = AntiAliasingList.List->selected;
        AntiAliasingList.SetText(AntiAliasingNames(Index));
        GChosenAntiAliasing = Index;
        bChanged = true;
        bResult = true;
    } else if (Widget.GetId() == AnisotropyList.ListWidget->GetId()) {
        AnisotropyList.Show(false);
        CatchAllButton->SetVisible(false);
        if (OpenButton) {
            ((CFocusPage *)Page)->SetFocused(OpenButton);
            OpenButton = 0;
        }
        INT Index = AnisotropyList.List->selected;
        INT Value = GAnisotropyChoices[Index].Value;
        FString Text(Localize(GGraphicsTexts, GAnisotropyChoices[Index].Key, L"Localization\\PreGame_PC", 0, 0, 1));
        AnisotropyList.SetText(Text);
        GChosenAnisotropy = Value;
        bChanged = true;
        bResult = true;
    } else if (Widget.GetId() == ShadowQualityList.ListWidget->GetId()) {
        ShadowQualityList.Show(false);
        CatchAllButton->SetVisible(false);
        if (OpenButton) {
            ((CFocusPage *)Page)->SetFocused(OpenButton);
            OpenButton = 0;
        }
        INT Index = ShadowQualityList.List->selected;
        INT Value = GShadowQualityChoices[Index].Value;
        FString Text(Localize(GGraphicsTexts, GShadowQualityChoices[Index].Key, L"Localization\\PreGame_PC", 0, 0, 1));
        ShadowQualityList.SetText(Text);
        GChosenShadowQuality = Value;
        bChanged = true;
        bResult = true;
    } else if (Widget.GetId() == CatchAllListsButtonName) {
        CatchAllButton->SetVisible(false);
        ShaderModelList.Show(false);
        AntiAliasingList.Show(false);
        AnisotropyList.Show(false);
        ShadowQualityList.Show(false);
        if (OpenButton) {
            ((CFocusPage *)Page)->SetFocused(OpenButton);
            OpenButton = 0;
        }
        bResult = true;
    } else if (Widget.GetId() == SpecularButtonName) {
        GChosenSpecular = SpecularButton->checked ? 1 : 0;
        SpecularValue->SetText(Localize(GGraphicsTexts, GSpecularChoices[GChosenSpecular].Key, L"Localization\\PreGame_PC", 0, 0, 1));
        bChanged = true;
        bResult = true;
    } else if (Widget.GetId() == TrilinearButtonName) {
        GChosenTrilinear = TrilinearButton->checked ? 1 : 0;
        TrilinearValue->SetText(Localize(GGraphicsTexts, GTrilinearChoices[GChosenTrilinear].Key, L"Localization\\PreGame_PC", 0, 0, 1));
        bChanged = true;
        bResult = true;
    } else if (Widget.GetId() == HiResButtonName) {
        GChosenHiResTextures = HiResButton->checked ? 1 : 0;
        HiResValue->SetText(Localize(GGraphicsTexts, GHiResChoices[GChosenHiResTextures].Key, L"Localization\\PreGame_PC", 0, 0, 1));
        bChanged = true;
        bResult = true;
    } else if (Widget.GetId() == ShadowMappingButtonName) {
        GChosenShadowMapping = ShadowMappingButton->checked;
        ShadowMappingValue->SetText(Localize(GGraphicsTexts, GSwitchChoices[GChosenShadowMapping].Key, L"Localization\\PreGame_PC", 0, 0, 1));
        bChanged = true;
        bResult = true;
    } else if (Widget.GetId() == VSyncButtonName) {
        GChosenVSync = VSyncButton->checked;
        VSyncValue->SetText(Localize(GGraphicsTexts, GSwitchChoices[GChosenVSync].Key, L"Localization\\PreGame_PC", 0, 0, 1));
        bChanged = true;
        bResult = true;
    }
    Manager->bKeyHandled = bResult;
    return bResult;
}

// CGraphicsOptionsPage::Refresh: shows the settings in use; class and method names are invented
void CGraphicsOptionsPage::Refresh()
{
    UClient *Client = GetClient();
    check(Client);
    check(Page);
    check(ShaderPage);
    INT i;
    bool bFound = false;
    INT ShaderModel = Client->ShaderModel;
    for (i = 0; GShaderModelChoices[i].Number != -1; i++) {
        if (GShaderModelChoices[i].Value == ShaderModel) {
            FString Text = Localize(GGraphicsTexts, GShaderModelChoices[i].Key, L"Localization\\PreGame_PC", 0, 0, 1);
            ShaderModelList.SetText(Text);
            bFound = true;
            break;
        }
    }
    if (!bFound) {
        FString Text = Localize(GGraphicsTexts, GShaderModelChoices[0].Key, L"Localization\\PreGame_PC", 0, 0, 1);
        ShaderModelList.SetText(Text);
        ShaderModel = GShaderModelChoices[0].Value;
    }
    ShaderPageButton->SetVisible(ShaderModel == GShaderModelChoices[1].Value
                                 || ShaderModel == GShaderModelChoices[2].Value);
    ShaderPage->SetShaderModel(Client->ShaderModel);
    Client->AntiAliasing = Clamp(Client->AntiAliasing, 0, AntiAliasingNames.Num() - 1);
    AntiAliasingList.SetText(AntiAliasingNames(Client->AntiAliasing));
    bFound = false;
    check(Client);
    check(Page);
    check(ShaderPage);
    INT Anisotropy = Client->Anisotropy;
    for (i = 0; GAnisotropyChoices[i].Number != -1; i++) {
        if (GAnisotropyChoices[i].Value == Anisotropy) {
            FString Text = Localize(GGraphicsTexts, GAnisotropyChoices[i].Key, L"Localization\\PreGame_PC", 0, 0, 1);
            AnisotropyList.SetText(Text);
            bFound = true;
            break;
        }
    }
    if (!bFound) {
        FString Text = Localize(GGraphicsTexts, GAnisotropyChoices[0].Key, L"Localization\\PreGame_PC", 0, 0, 1);
        AnisotropyList.SetText(Text);
    }
    bFound = false;
    check(Client);
    check(Page);
    check(ShaderPage);
    INT ShadowQuality = Client->ShadowQuality;
    for (i = 0; GShadowQualityChoices[i].Number != -1; i++) {
        if (GShadowQualityChoices[i].Value == ShadowQuality) {
            FString Text = Localize(GGraphicsTexts, GShadowQualityChoices[i].Key, L"Localization\\PreGame_PC", 0, 0, 1);
            ShadowQualityList.SetText(Text);
            bFound = true;
            break;
        }
    }
    if (!bFound) {
        FString Text = Localize(GGraphicsTexts, GShadowQualityChoices[0].Key, L"Localization\\PreGame_PC", 0, 0, 1);
        ShadowQualityList.SetText(Text);
    }
    check(Client);
    check(Page);
    check(ShaderPage);
    INT Specular = Client->Specular;
    for (i = 0; GSpecularChoices[i].Number != -1; i++) {
        if (GSpecularChoices[i].Value == Specular) {
            if (Specular == 0)
                SpecularButton->SetChecked(false);
            else
                SpecularButton->SetChecked(true);
            FString Text = Localize(GGraphicsTexts, GSpecularChoices[i].Key, L"Localization\\PreGame_PC", 0, 0, 1);
            SpecularValue->SetText(*Text);
            break;
        }
    }
    check(Client);
    check(Page);
    check(ShaderPage);
    INT Trilinear = Client->Trilinear;
    for (i = 0; GTrilinearChoices[i].Number != -1; i++) {
        if (GTrilinearChoices[i].Value == Trilinear) {
            if (Trilinear == 0)
                TrilinearButton->SetChecked(false);
            else
                TrilinearButton->SetChecked(true);
            FString Text = Localize(GGraphicsTexts, GTrilinearChoices[i].Key, L"Localization\\PreGame_PC", 0, 0, 1);
            TrilinearValue->SetText(*Text);
            break;
        }
    }
    check(Client);
    check(Page);
    check(ShaderPage);
    INT HiResTextures = Client->HiResTextures;
    for (i = 0; GHiResChoices[i].Number != -1; i++) {
        if (GHiResChoices[i].Value == HiResTextures) {
            if (HiResTextures == 0)
                HiResButton->SetChecked(false);
            else
                HiResButton->SetChecked(true);
            FString Text = Localize(GGraphicsTexts, GHiResChoices[i].Key, L"Localization\\PreGame_PC", 0, 0, 1);
            HiResValue->SetText(*Text);
            break;
        }
    }
    bool bOn = GetQuestions()->GetHWShadowMapping();
    ShadowMappingButton->SetChecked(bOn);
    ShadowMappingValue->SetText(Localize(GGraphicsTexts, GSwitchChoices[bOn].Key, L"Localization\\PreGame_PC", 0, 0, 1));
    bOn = GetQuestions()->GetVSync();
    VSyncButton->SetChecked(bOn);
    VSyncValue->SetText(Localize(GGraphicsTexts, GSwitchChoices[bOn].Key, L"Localization\\PreGame_PC", 0, 0, 1));
    UpdateWidgets();
    ShaderPage->Refresh();
}

// CGraphicsOptionsPage::OnPagePopped: the page of the shaders changes what this one offers; class and method names are
// invented
bool CGraphicsOptionsPage::OnPagePopped(magma::Page *InPage, magma::Page *Popped)
{
    if (InPage->GetId() == Page->GetId() && Popped->GetId() == ShaderPage->Page->GetId()) {
        UpdateWidgets();
        return true;
    }
    return CMenuPage::OnPagePopped(InPage, Popped);
}
