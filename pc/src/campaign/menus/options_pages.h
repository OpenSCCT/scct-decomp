// options_pages.h -- the five pages with the settings, which the menus open and close together
//
// The names are invented, except those of the widgets, which the program looks up by their text.
#ifndef CAMPAIGN_MENUS_OPTIONS_PAGES_H
#define CAMPAIGN_MENUS_OPTIONS_PAGES_H

#include "display_options_page.h"
#include "graphics_options_page.h"
#include "keyboard_options_page.h"
#include "sound_options_page.h"
#include "../engine/pc_game_options.h"

// P_Controls_Joystick: 0xa0 bytes. VIEW: to be joined with the header of the class
class CJoystickPage : public CSettingsPage {
public:
    CJoystickPage(CMenuManager *InManager);             // 0x259920
    virtual bool FindWidgets();
    virtual void Save();
    virtual void Refresh();
    virtual void ShowDefaults();

    BYTE unk_44[0xa0 - 0x44];
};

// The pages with the settings: 0x1c bytes. in_game_pages.h has a view of the class.
class COptionsMenu {
public:
    COptionsMenu(CMenuManager *InManager);              // 0x265ea0

    bool Close();                                       // 0x265ff0
    void LoadSettings();                                // 0x266170
    void SaveSettings();                                // 0x2661d0
    void Show(bool bShow);                              // 0x266450
    UBOOL AreSettingsChanged();                         // 0x2662d0
    void Apply();                                       // 0x266080

private:
    // Two players cannot change the settings of the display during a game.
    bool IsCoopGame() const
    {
        UGameEngine *Engine = Manager->GetEngine();
        return Engine->bMultiplayer && Engine->bOnline;
    }
    bool IsShown();                                     // 0x266030
    void ShowFirstPage();                               // 0x266370
    void DisableDisplayButton(magma::Page *Page);       // 0x266130

    CMenuManager *Manager;                              // 0x00
    CDisplaySettingsPage *DisplayPage;                  // 0x04
    CSoundSettingsPage *SoundPage;                      // 0x08
    CKeyboardPage *KeyboardPage;                        // 0x0c
    CGraphicsOptionsPage *GraphicsPage;                 // 0x10
    CJoystickPage *JoystickPage;                        // 0x14
    bool bOpened;                                       // 0x18
};

#endif // CAMPAIGN_MENUS_OPTIONS_PAGES_H
