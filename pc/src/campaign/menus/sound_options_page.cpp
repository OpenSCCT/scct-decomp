// sound_options_page.cpp -- the page with the settings of the sound
#include "sound_options_page.h"
#include "widget_access.h"
#include "../core/app_text.h"
#include "../core/config_cache.h"
#include "../core/fstring_inline.h"
#include "../engine/engine.h"
#include "../engine/pc_game_options.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id SoundPageName;               // P_SoundSettings
extern const magma::Id VoiceSliderName;             // S_Voice
extern const magma::Id MusicSliderName;             // S_Music
extern const magma::Id AmbientSliderName;           // S_Ambient
extern const magma::Id SFXSliderName;               // S_SFX
extern const magma::Id VoiceVolumeName;             // L_VoiceValue
extern const magma::Id MusicVolumeName;             // L_MusicValue
extern const magma::Id AmbientVolumeName;           // L_AmbientValue
extern const magma::Id SFXVolumeName;               // L_SFXValue
extern const magma::Id VoiceButtonName;             // B_Voice
extern const magma::Id VoiceValueName;              // L_VoiceChatEnableValue
extern const magma::Id OriginalButtonName;          // B_OriginalVoices

// CSoundSettingsPage::Open: opens the page once; class and method names are invented
bool CSoundSettingsPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    bool bResult = false;
    if (CSettingsPage::Open(InPackage))
        bResult = true;
    bOpened = bResult;
    return bResult;
}

// CSoundSettingsPage::Close: forgets the widgets; class and method names are invented
bool CSoundSettingsPage::Close()
{
    if (bOpened) {
        for (INT i = 0; i < SOUND_Count; i++) {
            Sliders[i] = 0;
            Values[i] = 0;
        }
        VoiceValue = 0;
        OriginalButton = 0;
        CSettingsPage::Close();
        bOpened = false;
    }
    return true;
}

// CSoundSettingsPage::FindWidgets: looks the widgets of the page up by name; class and method names are invented
bool CSoundSettingsPage::FindWidgets()
{
    magma::Child *Child;
    magma::Content *Content;
    Page = (magma::Page *)Package->FindArea(SoundPageName);
    if (!Page)
        return false;
    if ((Child = FindChild(Page, VoiceSliderName)) != 0 && (Content = Child->content) != 0) {
        Sliders[SOUND_Voice] = (magma::Slider *)Content;
        if ((Child = FindChild(Page, MusicSliderName)) != 0 && (Content = Child->content) != 0) {
            Sliders[SOUND_Music] = (magma::Slider *)Content;
            if ((Child = FindChild(Page, AmbientSliderName)) != 0 && (Content = Child->content) != 0) {
                Sliders[SOUND_Ambient] = (magma::Slider *)Content;
                if ((Child = FindChild(Page, SFXSliderName)) != 0 && (Content = Child->content) != 0) {
                    Sliders[SOUND_SFX] = (magma::Slider *)Content;
                    if ((Child = FindChild(Page, VoiceVolumeName)) != 0 && (Content = Child->content) != 0) {
                        Values[SOUND_Voice] = (magma::Text *)Content;
                        if ((Child = FindChild(Page, MusicVolumeName)) != 0 && (Content = Child->content) != 0) {
                            Values[SOUND_Music] = (magma::Text *)Content;
                            if ((Child = FindChild(Page, AmbientVolumeName)) != 0 && (Content = Child->content) != 0) {
                                Values[SOUND_Ambient] = (magma::Text *)Content;
                                if ((Child = FindChild(Page, SFXVolumeName)) != 0 && (Content = Child->content) != 0) {
                                    Values[SOUND_SFX] = (magma::Text *)Content;
                                    VoiceButton = (magma::CheckButton *)FindChild(Page, VoiceButtonName);
                                    VoiceValue = (magma::Text *)FindChild(Page, VoiceValueName)->content;
                                    OriginalButton = (magma::CheckButton *)FindChild(Page, OriginalButtonName);
                                    return true;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

// CSoundSettingsPage::SetVolume: shows a volume on its slider and as a number; class and method names are invented
void CSoundSettingsPage::SetVolume(INT Slider, INT Value)
{
    switch (Slider) {
    case SOUND_Voice:
        if (GPCGameOptions->VoiceSensibility != Value)
            bChanged = true;
        break;
    case SOUND_Music:
        if (GPCGameOptions->MusicVolume != Value)
            bChanged = true;
        break;
    case SOUND_Ambient:
        if (GPCGameOptions->AmbientVolume != Value)
            bChanged = true;
        break;
    case SOUND_SFX:
        if (GPCGameOptions->SFXVolume != Value)
            bChanged = true;
        break;
    }
    Sliders[Slider]->SetWholeValue(Value);
    FString Text = FString::Printf(L"%i", Value);
    Values[Slider]->SetText(*Text);
}

// CSoundSettingsPage::Refresh: shows the settings in use; class and method names are invented
void CSoundSettingsPage::Refresh()
{
    SetVolume(SOUND_Voice, GPCGameOptions->VoiceSensibility);
    SetVolume(SOUND_Music, GPCGameOptions->MusicVolume);
    SetVolume(SOUND_Ambient, GPCGameOptions->AmbientVolume);
    SetVolume(SOUND_SFX, GPCGameOptions->SFXVolume);
    ShowOriginalVoices(GPCGameOptions->UseOriginalVoices);
    if (Manager->GetEngine()->VirtualSlot70(0))
        bVoiceChatAvailable = true;
    else
        bVoiceChatAvailable = false;
    if (!bVoiceChatAvailable) {
        bVoiceChat = false;
        VoiceButton->SetChecked(false);
        if (GPCGameOptions->UseVoiceChat) {
            GPCGameOptions->UseVoiceChat = false;
            bChanged = true;
        }
        SetWidgetText(Page, "L_VoiceChatEnable", L"MenuSettings", L"VoiceChatEnableUnAvail",
                      L"Localization\\PreGame_PC", true);
        SetWidgetText(Page, "L_VoiceChatEnableValue", L"MenuSettings", L"NO", L"Localization\\PreGame_PC", true);
    }
    bVoiceChat = GPCGameOptions->UseVoiceChat;
    VoiceButton->SetChecked(bVoiceChat != 0);
    if (bVoiceChat)
        SetWidgetText(Page, "L_VoiceChatEnableValue", L"MenuSettings", L"YES", L"Localization\\PreGame_PC", true);
    else
        SetWidgetText(Page, "L_VoiceChatEnableValue", L"MenuSettings", L"NO", L"Localization\\PreGame_PC", true);
    bChanged = false;
}

// CSoundSettingsPage::ShowDefaults: shows the settings of the user file that the game came with; class and method
// names are invented
void CSoundSettingsPage::ShowDefaults()
{
    INT Volume;
    UBOOL bUse;
    if (GConfig->GetInt(L"Engine.EPCGameOptions", L"VoiceSensibility", Volume, L"SplinterCell3DefaultUser"))
        SetVolume(SOUND_Voice, Volume);
    if (GConfig->GetInt(L"Engine.EPCGameOptions", L"MusicVolume", Volume, L"SplinterCell3DefaultUser"))
        SetVolume(SOUND_Music, Volume);
    if (GConfig->GetInt(L"Engine.EPCGameOptions", L"AmbientVolume", Volume, L"SplinterCell3DefaultUser"))
        SetVolume(SOUND_Ambient, Volume);
    if (GConfig->GetInt(L"Engine.EPCGameOptions", L"SFXVolume", Volume, L"SplinterCell3DefaultUser"))
        SetVolume(SOUND_SFX, Volume);
    if (GConfig->GetBool(L"Engine.EPCGameOptions", L"UseVoiceChat", bUse, L"SplinterCell3DefaultUser")) {
        if (!bVoiceChatAvailable)
            bUse = false;
        VoiceButton->SetChecked(bUse != 0);
        if (bUse)
            SetWidgetText(Page, "L_VoiceChatEnableValue", L"MenuSettings", L"YES", L"Localization\\PreGame_PC", true);
        else
            SetWidgetText(Page, "L_VoiceChatEnableValue", L"MenuSettings", L"NO", L"Localization\\PreGame_PC", true);
    }
    if (GConfig->GetBool(L"Engine.EPCGameOptions", L"UseOriginalVoices", bUse, L"SplinterCell3DefaultUser"))
        ShowOriginalVoices(bUse);
    bChanged = true;
}

// CSoundSettingsPage::OnActivate: takes the slider or the button that was moved over; class and method names are invented
bool CSoundSettingsPage::OnActivate(magma::Widget &Widget)
{
    if (CSettingsPage::OnActivate(Widget))
        return true;
    if (Widget.GetId() == VoiceSliderName)
        SetVolume(SOUND_Voice, Sliders[SOUND_Voice]->GetNearestValue());
    if (Widget.GetId() == MusicSliderName) {
        SetVolume(SOUND_Music, Sliders[SOUND_Music]->GetNearestValue());
    } else if (Widget.GetId() == AmbientSliderName) {
        SetVolume(SOUND_Ambient, Sliders[SOUND_Ambient]->GetNearestValue());
    } else if (Widget.GetId() == SFXSliderName) {
        SetVolume(SOUND_SFX, Sliders[SOUND_SFX]->GetNearestValue());
    } else if (Widget.GetId() == VoiceButtonName) {
        if (bVoiceChatAvailable) {
            bVoiceChat = VoiceButton->checked;
            if (bVoiceChat)
                SetWidgetText(Page, "L_VoiceChatEnableValue", L"MenuSettings", L"YES", L"Localization\\PreGame_PC",
                              true);
            else
                SetWidgetText(Page, "L_VoiceChatEnableValue", L"MenuSettings", L"NO", L"Localization\\PreGame_PC",
                              true);
            bChanged = true;
        } else {
            VoiceButton->SetChecked(false);
            Manager->ShowMessage(MESSAGE_NoVoiceChat,
                                 Localize(L"MenuSettings", L"VoiceChatErrorTitle", L"Localization\\PreGame_PC", 0, 0, 1),
                                 Localize(L"MenuSettings", L"VoiceChatMsg", L"Localization\\PreGame_PC", 0, 0, 1), 2, 0,
                                 0, L"", L"", 0, 0, 0);
        }
    } else if (Widget.GetId() == OriginalButtonName) {
        ShowOriginalVoices(OriginalButton->checked);
        bChanged = true;
    }
    Manager->bKeyHandled = false;
    return false;
}
