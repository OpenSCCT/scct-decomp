// game_engine_start_views.h -- parts of classes that UGameEngine::Init uses and the shared headers
// do not have yet
//
// The names of the methods are invented unless a comment says where they come from.
#ifndef CAMPAIGN_ENGINE_GAME_ENGINE_START_VIEWS_H
#define CAMPAIGN_ENGINE_GAME_ENGINE_START_VIEWS_H

#include "../input/input_properties.h"
#include "../input/interactions.h"
#include "load_map_views.h"
#include "pc_game_options.h"

// VIEW: part of UInteractionMaster, to be joined with input/interactions.h: the class object is
// created on first use.
class UStartMaster : public UInteractionMaster {
public:
    void Init();                                        // 0x10b4b0, empty in this build

    DECLARE_LAZY_CLASS_IN(UStartMaster, L"Engine")
};

// VIEW: part of UGameEngine, to be joined with engine.h
class UStartEngine : public UMapEngine {
public:
    UBOOL InitMultiplayerSession();                 // 0x13d2b0, as in menus/lobby_page_views.h
    void LocalInitAudio(FURL URL);                      // 0x143230, an export
    void InitAudio(UViewport *Viewport);                // 0x13a610, makes the sound system
};

// VIEW: part of CMapList, to be joined with menus/map_list.h
class CStartMapList : public CMapList {
public:
    UBOOL Init();                                       // 0x1e9130, reads the maps and their films
};

// VIEW: part of ActorInputSelector, to be joined with viewport.h
class FStartPlayers : public FMapPlayers {
public:
    void MarkPlayer(BYTE Index, BYTE Value);            // 0x145aa0
};

// The player of this program among the objects that carry the keys of a player over the network
class FStartPlayerInput : public Quazal::PlayerInput {
public:
    bool IsADuplicationMaster();                        // 0x4844e0, of Quazal::DuplicatedObject
};

UBOOL IsCoopSessionRunning();                           // 0x5d1c0
// Makes the object of the next player. Both names are those of netz. 0x623e0
Quazal::PlayerInput *AddPlayerInput();
UBOOL EndCoopStreams();                                 // 0x610f0
void CreateMagmaManager();                              // 0x1db350
void appCleanFileCache();                               // 0x3d3330
INT appAtoi(const TCHAR *Str);                          // 0x3caea0

#endif // CAMPAIGN_ENGINE_GAME_ENGINE_START_VIEWS_H
