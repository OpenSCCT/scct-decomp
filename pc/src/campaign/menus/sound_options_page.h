// sound_options_page.h -- the page with the settings of the sound
//
// The names are invented, except those of the page and its widgets, which the program looks up by their text.
#ifndef CAMPAIGN_MENUS_SOUND_OPTIONS_PAGE_H
#define CAMPAIGN_MENUS_SOUND_OPTIONS_PAGE_H

#include "settings_base_page.h"
#include "../magma/slider_content.h"
#include "../sound/audio_subsystem.h"

// VIEW: part of UAudioSubsystem, to be joined with sound/audio_subsystem.h
class UVoiceAudio : public UAudioSubsystem {
public:
    virtual void UseOriginalVoices(UBOOL bUse, INT Option2);
};

// The sliders of the page.
enum ESoundSlider {
    SOUND_Voice,
    SOUND_Music,
    SOUND_Ambient,
    SOUND_SFX,
    SOUND_Count
};

// P_SoundSettings: 0x7c bytes. Vtable at VA 0x110e4c48.
class CSoundSettingsPage : public CSettingsPage {
public:
    CSoundSettingsPage(CMenuManager *InManager);        // 0x25c0c0
    virtual ~CSoundSettingsPage();                      // 0x25c430
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual bool FindWidgets();
    virtual void SetTexts();                            // 0x25c150
    virtual void Save();
    virtual void Refresh();
    virtual void ShowDefaults();

private:
    enum { MESSAGE_NoVoiceChat = 0x102e };

    void SetVolume(INT Slider, INT Value);
    void ShowOriginalVoices(UBOOL bUse);                // 0x25c280

    magma::Slider *Sliders[SOUND_Count];                // 0x44
    magma::Text *Values[SOUND_Count];                   // 0x54
    magma::CheckButton *VoiceButton;                    // 0x64
    magma::Text *VoiceValue;                            // 0x68
    magma::CheckButton *OriginalButton;                 // 0x6c
    UBOOL bVoiceChat;                                   // 0x70
    INT unk_74;
    bool bVoiceChatAvailable;                           // 0x78
};

#endif // CAMPAIGN_MENUS_SOUND_OPTIONS_PAGE_H
