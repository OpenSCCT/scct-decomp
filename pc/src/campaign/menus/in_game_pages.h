// in_game_pages.h -- the pages that the menus of a running game consist of, as far as their manager needs them
//
// The names are invented. Those of the lessons are the tag of their memory.
#ifndef CAMPAIGN_MENUS_IN_GAME_PAGES_H
#define CAMPAIGN_MENUS_IN_GAME_PAGES_H

#include "menu_manager.h"

class AEComputer;

// What the player sees while he plays. hud_page.cpp and hud_goggles.cpp have functions of it.
// VIEW: to be joined with the header of the class
class CHudPage {
public:
    CHudPage(CMenuManager *InManager);              // 0x2676e0
    ~CHudPage();                                    // 0x268250

    bool Open();                                    // 0x269d40
    bool Close();                                   // 0x267f50
    void Show(bool bShow);                          // 0x268130
    bool IsShown();                                 // 0x266870
    bool IsTyping();                                // 0x2666c0, a guess
    void Reset();                                   // 0x269fe0
    void Clear(bool bAll);                          // 0x267df0, a guess
    void ShowTitle(bool bShow);                     // 0x26a2e0, a guess
    void ShowNote(const TCHAR *Text);               // 0x269190
    void VirtualKey6();                             // 0x266530
    void SelectGoggles(INT Mode);                   // 0x267080
    void SetTarget(INT Target);                     // 0x269cd0
    void ShowTimer(bool bStop, bool bReset);        // 0x2671d0
    void StopTimer();                               // 0x267260
    void HideTimer();                               // 0x2672b0
    void StopCounter();                             // 0x267360
    void HideCounter();                             // 0x2673b0
    void UpdateGoggles();                           // 0x26a790
    void Tick(FLOAT Seconds);                       // 0x269740
    void TickPlayer(APlayerController *Player, FLOAT Seconds);      // 0x267670
    void TickNotes(APlayerController *Player, FLOAT Seconds);       // 0x269630

    BYTE unk_0[0x220];
};

// The computer on the arm of the player: goals, notes, map and equipment.
// VIEW: to be joined with the header of the class
class COpsatMenu {
public:
    COpsatMenu(CMenuManager *InManager);            // 0x22d830
    ~COpsatMenu();                                  // 0x22f890

    bool Open();                                    // 0x22ead0
    bool Close();                                   // 0x22f5b0
    void Show(bool bShow);                          // 0x231490
    void Hide();                                    // 0x2313c0
    bool IsShown();                                 // 0x22c6c0
    void Escape();                                  // 0x2318d0

    BYTE unk_0[0xc4];
    INT bShown;                                     // 0xc4, a guess
    BYTE unk_c8[0xdc - 0xc8];
};

// The list of what the player can do with the thing in front of him.
// VIEW: to be joined with the header of the class
class CInteractionMenu {
public:
    CInteractionMenu(CMenuManager *InManager);      // 0x26aae0
    ~CInteractionMenu();                            // 0x26ab50

    bool Open(magma::Package *Package);             // 0x26ac60
    bool Close();                                   // 0x26a9b0
    void Show(bool bShow, bool bSound, CMenuManager *Manager);      // 0x26ad20
    bool IsShown();                                 // 0x26a9e0
    bool IsOpen() { return Page && IsShown() && Page->IsPlaying(); }

    BYTE unk_0[0x1c];
    magma::Page *Page;                              // 0x1c
    BYTE unk_20[0x2c - 0x20];
};

// The picture of a camera. VIEW: to be joined with the header of the class
class CCameraHud {
public:
    CCameraHud(CMenuManager *InManager);            // 0x2705c0
    ~CCameraHud();                                  // 0x270670

    bool Open(magma::Package *Package);             // 0x270be0
    bool Close();                                   // 0x270410
    void Show(bool bShow);                          // 0x2710e0
    void Hide();                                    // 0x271030

    BYTE unk_0[0x58];
    INT Kind;                                       // 0x58
    BYTE unk_5c[0x6c - 0x5c];
};

// The picture of the cable under a door. VIEW: to be joined with the header of the class
class COpticCableHud {
public:
    COpticCableHud(CMenuManager *InManager);        // 0x26fe80
    ~COpticCableHud();                              // 0x270310

    bool Open(magma::Package *Package);             // 0x26fff0
    bool Close();                                   // 0x270290
    void Show(bool bShow);                          // 0x26fdb0
    void Hide();                                    // 0x26fd60

    BYTE unk_0[0x30];
    INT bShown;                                     // 0x30
    BYTE unk_34[0x44 - 0x34];
};

// The view through the scope. VIEW: to be joined with the header of the class
class CSniperHud {
public:
    CSniperHud(CMenuManager *InManager);            // 0x26f6e0
    ~CSniperHud();                                  // 0x26f7c0

    bool Open(magma::Package *Package);             // 0x26f9d0
    bool Close();                                   // 0x26f590
    void Show(bool bShow);                          // 0x26f0b0
    bool Hide();                                    // 0x26ee10
    bool IsShown();                                 // 0x26ee30

    BYTE unk_0[0x54];
};

// The view through the binoculars. VIEW: to be joined with the header of the class
class CEevHud {
public:
    CEevHud(CMenuManager *InManager);               // 0x26e620
    ~CEevHud();                                     // 0x26e700

    bool Open(magma::Package *Package);             // 0x26e3a0
    bool Close();                                   // 0x26e460
    void Show(bool bShow);                          // 0x26e490
    bool IsShown();                                 // 0x26dea0

    BYTE unk_0[0x98];
};

// The scale with the direction in which the player looks. Vtable at VA 0x110defb4.
class CRuler {
public:
    CRuler(CMenuManager *InManager) : Manager(InManager), bOpened(false), Scale(0), Direction(0), Image(0) {}
    virtual ~CRuler() {}

    bool Open(magma::Package *Package);             // 0x2224b0
    bool Draw(const magma::Area *Range, FLOAT Angle, INT Width);    // 0x2268c0

    CMenuManager *Manager;                          // 0x04
    bool bOpened;                                   // 0x08
    magma::Child *Scale;                            // 0x0c, A_Ruler
    magma::Child *Direction;                        // 0x10
    magma::Child *Image;                            // 0x14, I_ruler
};

// The screen of a computer. VIEW: to be joined with the header of the class
class CComputerMenu {
public:
    CComputerMenu(CMenuManager *InManager);         // 0x26c080
    ~CComputerMenu();                               // 0x26c220

    bool Open();                                    // 0x26c930
    bool Close();                                   // 0x26c140
    void Show(bool bShow);                          // 0x26db60
    void Hide();                                    // 0x26d2c0
    bool IsShown();                                 // 0x26bf40
    void Escape();                                  // 0x26dae0

    BYTE unk_0[0x4c];
    INT Computer;                                   // 0x4c, the one in front of the player
    BYTE unk_50[0x54 - 0x50];
    INT bBusy;                                      // 0x54, a guess
    BYTE unk_58[0x70 - 0x58];
};

// The line in which the player writes to his partner. VIEW: to be joined with the header of the class
class CChatEntry {
public:
    CChatEntry(CMenuManager *InManager);            // 0x23d500
    virtual ~CChatEntry();                          // 0x23d540

    bool Open(magma::Package *Package);             // 0x23d570
    bool Close();                                   // 0x23d350
    void Show(bool bShow);                          // 0x23d410

    BYTE unk_4[0x20 - 4];
};

// The pages with the settings. options_menu.cpp has functions of it.
// VIEW: to be joined with the header of the class
class COptionsMenu {
public:
    COptionsMenu(CMenuManager *InManager);          // 0x265ea0
    ~COptionsMenu();                                // 0x2660a0

    bool Open();                                    // 0x265f80
    bool Close();                                   // 0x265ff0
    void LoadSettings();                            // 0x266170
    void SaveSettings();                            // 0x2661d0
    void Show(bool bShow);                          // 0x266450
    void Reset();                                   // 0x2662d0
    void Apply();                                   // 0x266080

    BYTE unk_0[0x1c];
};

// The lessons of the first map. Vtable at VA 0x110e5ec0.
// VIEW: to be joined with the header of the class
class CTrainingUI {
public:
    CTrainingUI(CMenuManager *InManager);           // 0x26b3f0
    virtual ~CTrainingUI();

    bool Open();                                    // 0x26b5b0
    bool Close();                                   // 0x26b330
    void Hide();                                    // 0x26b3b0
    void SetText(const FString &Text);              // 0x26b730
    void AddText(const FString &Text);              // 0x26b300
    void Show(bool bShow);                          // 0x26b980
    void Skip();                                    // 0x26afc0
    void Resume();                                  // 0x26b950

    BYTE unk_4[0x15 - 4];
    bool bShown;                                    // 0x15
    BYTE unk_16[0x52 - 0x16];
    bool bWaiting;                                  // 0x52
    BYTE unk_53[0x6c - 0x53];
};

#endif // CAMPAIGN_MENUS_IN_GAME_PAGES_H
