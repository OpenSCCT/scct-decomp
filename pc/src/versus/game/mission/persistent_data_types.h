// persistent_data_types.h -- Engine.PersistentData, the object that outlives a level
//
// Only a declaration: the file that includes this has read headers with UObject, FString and
// TArray before. Member names and offsets are the ones the retail script packages reflect.
#ifndef VERSUS_GAME_MISSION_PERSISTENT_DATA_TYPES_H
#define VERSUS_GAME_MISSION_PERSISTENT_DATA_TYPES_H

#include "../../build.h"
#include "../../../unreal_types.h"

class UClass;
class USound;

// Engine.PersistentData: 0x7c bytes, 22 virtual functions
class UPersistentData : public UObject {
public:
    UPersistentData();
    virtual ~UPersistentData();
    static UClass PrivateStaticClass;

    void eventInit();
    void eventInitSounds();

    TArray<FString> Maps;                                   // 0x28
    FString LevelName;                                      // 0x34
    INT iLevelNumber;                                       // 0x40
    INT iAvailableMaps1;
    INT iAvailableMaps2;
    TArray<FString> BannedIPs;                              // 0x4c
    BITFIELD bDedicatedServer : 1;                          // 0x58
    BITFIELD bTutorMode : 1;
    BITFIELD bGamesInARowPlaying : 1;
    BITFIELD allowVoiceChatInLobby : 1;
    BITFIELD bAvlb_SPY_ThermalVision : 1;
    BITFIELD bAvlb_SPY_NightVision : 1;
    BITFIELD bAvlb_SPY_Grab : 1;
    BITFIELD bAvlb_SPY_Elbow : 1;
    BITFIELD bAvlb_SPY_LeathalDropTech : 1;
    BITFIELD bAvlb_MERC_Elbow : 1;
    BITFIELD bAvlb_MERC_LeathalDropTech : 1;
    BITFIELD bAvlb_MERC_EMFVision : 1;
    BITFIELD bAvlb_MERC_MotiontrackingVision : 1;
    BITFIELD bAvlb_MERC_Torche : 1;
    BITFIELD bAvlb_MERC_Laser : 1;
    BITFIELD bAvlb_MERC_Berserk : 1;
    BITFIELD bAvlb_MERC_Charge : 1;
    BITFIELD friendMustBlink : 1;
    BYTE b_SPY_GadgetRestriction;                           // 0x5c
    BYTE b_MERC_GadgetRestriction;
    BYTE b_SPY_NBGadget;
    BYTE b_MERC_NBGadget;
    USound *SND_Navigation;                                 // 0x60
    USound *SND_Validation;
    USound *SND_DisplayCharacter;
    USound *SND_OpenPage;
    USound *SND_Flash;                                      // 0x70
    USound *SND_Bip;
    USound *SND_Scan;
};

#endif
