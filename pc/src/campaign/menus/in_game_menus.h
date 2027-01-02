// in_game_menus.h -- the menus of a running game
//
// The names are invented, except that of the manager, which is the tag of its memory.
#ifndef CAMPAIGN_MENUS_IN_GAME_MENUS_H
#define CAMPAIGN_MENUS_IN_GAME_MENUS_H

#include "in_game_chat.h"
#include "in_game_pages.h"
#include "inventory_page.h"
#include "keypad_menu.h"
#include "match_settings.h"
#include "menu_manager_views.h"
#include "message_popup.h"
#include "online_pause_page.h"
#include "pause_page.h"
#include "player_profile.h"


// What the player sees while a map is loaded: 0x60 bytes. loading_screen.cpp has functions of it.
// VIEW: to be joined with the header of the class
class CLoadingScreen {
public:
    CLoadingScreen(CMenuManager *InManager);        // 0x264ec0
    virtual ~CLoadingScreen();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void Show(bool bShow, const TCHAR *Map);

    BYTE unk_4[0x60 - 4];
};

// VIEW: part of UGameEngine, to be joined with engine/engine.h
class CGameEngineView : public UGameEngine {
public:
    UBOOL IsSplitScreen() const { return bMultiplayer && !bOnline; }    // 0xccf40
    void Disconnect(UBOOL bStop, UBOOL bWait);      // 0x13c840, a guess
};

// VIEW: part of USCMagmaInteraction, to be joined with magma_interaction.h
class CMagmaInteractionView : public USCMagmaInteraction {
public:
    INT GetNumber();                                // 0x10e240, which of the two of a split screen it is
};

// The virtual functions of a menu manager with the parameters that retail passes.
// VIEW: part of CMenuManager, to be joined with menu_manager.h
class CMenuManagerSlots {
public:
    virtual ~CMenuManagerSlots();
    virtual bool Initialize();
    virtual void Shutdown();
    virtual bool Save();
    virtual bool Reload();
    virtual bool VirtualSlot5();
    virtual bool VirtualSlot6(INT Option);
    virtual bool OnEvent(INT Event, INT Option, INT Option2);
    virtual void Tick(FLOAT Seconds);
    virtual bool CloseAll(INT Option);
    virtual bool Travel(const FMatchSettings *Next);
    virtual bool LeaveSession();
    virtual void EndSession(INT Reason);
    virtual magma::Package *FindPackage(const char *Name);
    virtual UBOOL LoadProfile(const FString &Name);
    virtual void VirtualSlot15();
    virtual void SaveProfile();
};

// VIEW: part of CMenuManager, to be joined with menu_manager.h
class __declspec(novtable) CMenuManagerParts : public CMenuManager {
public:
    CMenuManagerParts(USCMagmaInteraction *InInteraction, INT InPlayer) : CMenuManager(InInteraction, InPlayer) {}

    bool OpenMovies();                              // 0x1d6e10
    bool CloseMovies();                             // 0x1d8500
    bool CloseTopPage();                            // 0x1d59b0
    void RestoreGamma();                            // 0x1d63e0, a guess
    UBOOL HasMessage(INT Message);                  // 0x1d5b10
    void ShowProgress(bool bShow, const TCHAR *Text, INT Option);       // 0x1d9d80

    void ShowWait(bool bShow, const FString &Text, INT Option);         // 0x1d9840, a guess

    // Whether these are the menus of the player at the other end of the network.
    UBOOL IsPartner();                              // 0x227c40
    bool IsRemotePlayer() { return GetController()->bRemote; }
    CGameEngineView *GetEngine() { return (CGameEngineView *)CMenuManager::GetEngine(); }
    CMenuManagerSlots *GetSlots() { return (CMenuManagerSlots *)this; }
    CMessagePopup &GetMessages() { return *(CMessagePopup *)(unk_1c + 8); }             // 0x24
    FLOAT &GetCountdown() { return *(FLOAT *)(unk_1c + 4); }                            // 0x20
    CLoadingScreen *&GetLoadingScreen() { return *(CLoadingScreen **)(unk_d0 + 0x50); }     // 0x120
};

// Hears what the session of a cooperative game tells. Vtable at VA 0x110defc4.
class CSessionListener {
public:
    CSessionListener() {}
    virtual void OnSessionEvent(INT Event) {}
    virtual void OnPlayerAdded(INT Player) {}
    virtual void OnPlayerRemoved(INT Player) {}
    virtual void OnPlayersChanged() {}
    virtual void OnSessionEnded() {}
};
void SetSessionListener(CSessionListener *Listener);            // 0x61f00
void RemoveSessionListener(CSessionListener *Listener);         // 0x61f90

// How a menu interaction answers the questions of the engine. The names are those of the C++ block of the class.
// VIEW: part of USCMagmaInteraction, to be joined with magma_interaction.h
class CMenuInteractionSlots : public USCMagmaInteraction {
public:
    virtual UBOOL Load(UEngine *Engine);
    virtual UBOOL UnLoad();
    virtual UBOOL Save();
    virtual UBOOL Reload();
    virtual UBOOL Travel();
    virtual UBOOL Fullscreen(bool bFullscreen);
    virtual UBOOL IsFullScreen();
    virtual void BlurView(bool bBlur);
    virtual UBOOL IsPendingOperation(APlayerController *Player);
    virtual UBOOL CanPause();
    virtual UBOOL CanSave();
    virtual UBOOL CanLoad();
};

// The record of a player of the session: his name and how he looks.
// VIEW: to be joined with the structure in render/level_info_zones.cpp
struct FSessionPlayer {
    FSessionPlayer();                               // 0x5c930

    TCHAR Name[20];
    BYTE unk_28;
    BYTE bHasVoice;                                 // 0x29
    BYTE unk_2a[6];
    BYTE Number;                                    // 0x30
    BYTE unk_31[0xb0 - 0x31];
};

// 0x1000 bytes. Vtables at VA 0x110df088, 0x110df07c and 0x110df068. ingame_menus_manager.cpp has more functions.
class CInGameMenusManager : public CMenuManagerParts, public CMessageListener, public CSessionListener {
public:
    CInGameMenusManager(USCMagmaInteraction *InInteraction, INT InPlayer);
    virtual ~CInGameMenusManager();
    virtual bool Initialize();
    virtual void VirtualSlot8();
    virtual void ShowSettings(bool bShow);
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void OnMessageAccepted(INT Message);
    virtual void OnMessageCanceled(INT Message);
    virtual void OnPlayerRemoved(INT Player);
    virtual void OnPlayersChanged();

    bool Shutdown();                                // slot 2
    bool Save();                                    // slot 3
    bool Reload();                                  // slot 4
    bool OnEvent(INT Event, INT Option, INT Option2);       // slot 7
    void Tick(FLOAT Seconds);                       // slot 8
    bool CloseAll(INT Option);                      // slot 9
    bool Travel(const FMatchSettings *Next);        // slot 10
    bool LeaveSession();                            // slot 11
    void SendInput();                               // slot 17

    void QuitCoopGame();
    void QuitGame();                                // 0x223740
    void RestartMap(UBOOL bFromSave);               // 0x223870
    void RestartCurrentMap();                       // 0x2234e0
    void ResetInput(INT Option);
    void ShowPause(INT bShow);
    void OnEscape(INT Option, INT Option2);
    void OnCoopMessage(INT Message, void *Data);    // 0x224380
    void OnControllerLost(INT Option, UBOOL bLost, UBOOL bPartner);     // 0x223cc0
    void EndCoopGame(bool bPartnerLeft);            // 0x223f80
    void LeaveOnlineSession();                      // 0x222530
    void HostNextMap();                             // 0x222720
    void LoadPlayerProfile(const TCHAR *Name);      // 0x224f10
    void ApplyProfile();                            // 0x224c00
    void GiveEquipment();                           // 0x224d40
    FString GetMapName();                           // 0x224bc0
    void StartMap(INT MapId);                       // 0x225050
    bool IsPlayerBusy();                            // 0x2225e0
    bool CanOpenInventory();                        // 0x222690
    bool DrawRuler(const magma::Region *Limits);      // 0x226a90
    void DressPlayer(APlayerController *Player, FSessionPlayer *Look);                  // 0x221c80, a guess

    CMenuInteractionSlots *GetSlotsOfInteraction() { return (CMenuInteractionSlots *)Interaction; }
    const FMatchSettings &GetSettings() const { return Settings; }
    CPlayerProfile *GetProfile() const { return Profile; }
    AEPlayerController *GetPlayer() { return (AEPlayerController *)GetController(); }

    INT State;                                      // 0x150
    FMatchSettings Settings;                        // 0x154
    INT unk_a20;
    INT unk_a24;
    INT unk_a28;
    CHudPage Hud;                                   // 0xa2c
    CQuickInventoryPage *Inventory;                 // 0xc4c
    CPausePage *PausePage;                          // 0xc50
    COnlinePausePage *OnlinePausePage;              // 0xc54
    COptionsMenu *Options;                          // 0xc58
    COpsatMenu Opsat;                               // 0xc5c
    CInteractionMenu InteractionMenu;               // 0xd38
    CCameraHud Camera;                              // 0xd64
    COpticCableHud OpticCable;                      // 0xdd0
    CSniperHud Sniper;                              // 0xe14
    CEevHud Eev;                                    // 0xe68
    CRuler Ruler;                                   // 0xf00
    CKeypadMenu Keypad;                             // 0xf18
    CComputerMenu Computer;                         // 0xf34
    CChatEntry ChatEntry;                           // 0xfa4
    CInGameChat Chat;                               // 0xfc4
    INT unk_fe0;
    INT bCoopPages;                                 // 0xfe4
    INT bSaving;                                    // 0xfe8
    bool bSaved;                                    // 0xfec
    FString LoadedName;                             // 0xff0
    CTrainingUI *Training;                          // 0xffc
};

#endif // CAMPAIGN_MENUS_IN_GAME_MENUS_H
