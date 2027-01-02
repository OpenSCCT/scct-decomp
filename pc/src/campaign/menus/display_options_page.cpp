// display_options_page.cpp -- the page with the settings of the display
#include "display_options_page.h"
#include "widget_access.h"
#include "../core/app_strings.h"
#include "../core/app_text.h"
#include "../core/compiled_out_check.h"
#include "../core/config_cache.h"
#include "../core/fstring_inline.h"
#include "../core/fstring_split.h"
#include "../core/fstring_split_into.h"
#include "../engine/engine.h"
#include "../engine/pc_game_options.h"
#include "../engine/viewport.h"
#include "../render/render_device.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id DisplayPageName;             // P_DisplaySettings
extern const magma::Id BrightnessSliderName;        // S_brightness
extern const magma::Id ContrastSliderName;          // S_contrast
extern const magma::Id BrightnessValueName;         // L_BrightValue
extern const magma::Id ContrastValueName;           // L_ContrastValue
extern const magma::Id SizeButtonName;              // B_Resolution
extern const magma::Id SizeListName;                // Lst_Resolutions
extern const magma::Id CatchAllButtonName;          // B_EmptyCatchAllButton
extern const magma::Id SizeSliderName;              // Slider_resolution

// CDisplaySettingsPage::FindCurrentSize: the index of the size in use, or 0; class and method names are invented
INT CDisplaySettingsPage::FindCurrentSize()
{
    UViewport *Viewport = Manager->GetInteraction()->GetViewport();
    INT Found = -1;
    for (INT i = 0; i < Sizes.Num(); i++) {
        if (Viewport->SizeX == Sizes(i).Width && Viewport->SizeY == Sizes(i).Height) {
            if (i < 0)
                i = 0;
            return i;
        }
    }
    return 0;
}

// CDisplaySettingsPage::FindWidgets: looks the widgets of the page up by name; class and method names are invented
bool CDisplaySettingsPage::FindWidgets()
{
    magma::Child *Child;
    magma::Content *Content;
    Page = (magma::Page *)Package->FindArea(DisplayPageName);
    if (!Page)
        return false;
    if ((Child = FindChild(Page, BrightnessSliderName)) != 0 && (Content = Child->content) != 0) {
        BrightnessSlider = (magma::Slider *)Content;
        if ((Child = FindChild(Page, ContrastSliderName)) != 0 && (Content = Child->content) != 0) {
            ContrastSlider = (magma::Slider *)Content;
            if ((Child = FindChild(Page, BrightnessValueName)) != 0 && (Content = Child->content) != 0) {
                BrightnessValue = (magma::Text *)Content;
                if ((Child = FindChild(Page, ContrastValueName)) != 0 && (Content = Child->content) != 0) {
                    ContrastValue = (magma::Text *)Content;
                    SizeListWidget = (magma::Widget *)FindChild(Page, SizeListName);
                    if (SizeListWidget && (Content = SizeListWidget->content) != 0) {
                        SizeList = (magma::List *)Content;
                        SizeButton = (magma::Widget *)FindChild(Page, SizeButtonName);
                        if (SizeButton) {
                            SizeButtonFace = (magma::AreaInst *)SizeButton->content;
                            CatchAllButton = (magma::Widget *)FindChild(Page, CatchAllButtonName);
                            if (CatchAllButton) {
                                SizeSlider = (magma::Widget *)FindChild(Page, SizeSliderName);
                                return SizeSlider ? true : false;
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

// CDisplaySettingsPage::Save: uses and keeps what the page shows; class and method names are invented
void CDisplaySettingsPage::Save()
{
    USCMagmaInteraction *Interaction = Manager->GetInteraction();
    if (GPCGameOptions->Brightness != BrightnessSlider->GetNearestValue()) {
        GPCGameOptions->Brightness = BrightnessSlider->GetNearestValue();
        Interaction->ConsoleCommand(*FString::Printf(L"BRIGHTNESS %f", GPCGameOptions->Brightness * 0.01f));
    }
    if (GPCGameOptions->Contrast != ContrastSlider->GetNearestValue()) {
        GPCGameOptions->Contrast = ContrastSlider->GetNearestValue();
        Interaction->ConsoleCommand(*FString::Printf(L"CONTRAST %f", GPCGameOptions->Contrast * 0.01f));
    }
    UViewport *Viewport = Manager->GetInteraction()->GetViewport();
    if (Viewport->SizeX != Width || Viewport->SizeY != Height)
        Interaction->ConsoleCommand(*FString::Printf(L"SETRES %ix%i", Width, Height));
    bChanged = false;
}

// CDisplaySettingsPage::Close: forgets the widgets and the sizes; class and method names are invented
bool CDisplaySettingsPage::Close()
{
    if (bOpened) {
        CSettingsPage::Close();
        Width = 0;
        Height = 0;
        BrightnessSlider = 0;
        ContrastSlider = 0;
        BrightnessValue = 0;
        ContrastValue = 0;
        SizeListWidget = 0;
        SizeList = 0;
        SizeButton = 0;
        SizeButtonFace = 0;
        CatchAllButton = 0;
        SizeSlider = 0;
        Sizes.Empty();
        bOpened = false;
    }
    return true;
}

// CDisplaySettingsPage::~CDisplaySettingsPage: closes the page; the class name is invented
CDisplaySettingsPage::~CDisplaySettingsPage()
{
    CDisplaySettingsPage::Close();
}

// CDisplaySettingsPage::ListSizes: false when the card has none of the sizes; class and method names are invented
bool CDisplaySettingsPage::ListSizes()
{
    TArray<FString> Names;
    Manager->GetEngine()->GRenDev->GetDisplayModes(Names);
    AddSizes(Names);
    if (Sizes.Num() <= 0)
        return false;
    for (INT i = 0; i < Sizes.Num(); i++) {
        FString Text = FString::Printf(L"%i X %i", Sizes(i).Width, Sizes(i).Height);
        SizeList->AddLine(*Text, 0);
    }
    return true;
}

// CDisplaySettingsPage::ChooseSize: shows a size on the button and keeps it; class and method names are invented
void CDisplaySettingsPage::ChooseSize(INT Index)
{
    SizeButtonFace->SetDefaultText(SizeList->GetLineText(Index));
    UViewport *Viewport = Manager->GetInteraction()->GetViewport();
    Width = Sizes(Index).Width;
    if (Viewport->SizeX != Width)
        bChanged = true;
    Height = Sizes(Index).Height;
    if (Viewport->SizeY != Height)
        bChanged = true;
}

// CDisplaySettingsPage::OnActivate: takes the slider, the button or the size; class and method names are invented
bool CDisplaySettingsPage::OnActivate(magma::Widget &Widget)
{
    if (CSettingsPage::OnActivate(Widget))
        return true;
    bool bResult = false;
    if (Widget.GetId() == BrightnessSliderName) {
        ShowBrightness(BrightnessSlider->GetNearestValue());
        bResult = true;
    } else if (Widget.GetId() == ContrastSliderName) {
        ShowContrast(ContrastSlider->GetNearestValue());
        bResult = true;
    } else if (Widget.GetId() == SizeButtonName) {
        SizeSlider->SetVisible(!SizeSlider->visible);
        SizeListWidget->SetVisible(!SizeListWidget->visible);
        CatchAllButton->SetVisible(!CatchAllButton->visible);
        Page->SetFocused(SizeListWidget);
    } else if (Widget.GetId() == SizeListName) {
        SizeSlider->SetVisible(false);
        SizeListWidget->SetVisible(false);
        CatchAllButton->SetVisible(false);
        Page->SetFocused(SizeButton);
        ChooseSize(SizeList->selected);
    } else if (Widget.GetId() == CatchAllButtonName) {
        SizeSlider->SetVisible(false);
        CatchAllButton->SetVisible(false);
        SizeListWidget->SetVisible(false);
    }
    Manager->bKeyHandled = bResult;
    return bResult;
}

// CDisplaySettingsPage::Refresh: shows the settings in use; class and method names are invented
void CDisplaySettingsPage::Refresh()
{
    ShowBrightness(GPCGameOptions->Brightness);
    ShowContrast(GPCGameOptions->Contrast);
    INT Index = FindCurrentSize();
    SizeList->Select(Index, false, false);
    ChooseSize(Index);
    bChanged = false;
}

// CDisplaySettingsPage::ShowDefaults: shows the settings of the user file that the game came with, and 1024 by 768;
// class and method names are invented
void CDisplaySettingsPage::ShowDefaults()
{
    INT Value;
    if (GConfig->GetInt(L"Engine.EPCGameOptions", L"Brightness", Value, L"SplinterCell3DefaultUser"))
        ShowBrightness(Value);
    if (GConfig->GetInt(L"Engine.EPCGameOptions", L"Contrast", Value, L"SplinterCell3DefaultUser"))
        ShowContrast(Value);
    INT Index = 0;
    for (INT i = 0; i < Sizes.Num(); i++) {
        if (Sizes(i).Width == 1024 && Sizes(i).Height == 768) {
            Index = i;
            break;
        }
    }
    ChooseSize(Index);
    bChanged = true;
}
