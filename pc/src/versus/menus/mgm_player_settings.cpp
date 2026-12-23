// mgm_player_settings.cpp -- The game screen copies lobby equipment availability to and from the
// replicated match settings.
#include "../build.h"
#include "../game/pawn/pawn_action_events.h"
#include "../engine/viewport_types.h"
#include "mgm_hud_pages.h"
#include "mgm_hud_context.h"
#include "../actor/game_replication_info.h"
#include "../object/native_class_init.h"
#include "../core/global_context.h"
#include "../object/stock_class_objects.h"

// GetMgmPlayerController
APlayerController *GetMgmPlayerController()
{
    return GetMgmViewport()->Actor;
}

// GetMgmGameReplicationInfo
AGameReplicationInfo *GetMgmGameReplicationInfo()
{
    return GetMgmPlayerController()->GameReplicationInfo;
}

class ASTeamInfo : public ATeamInfo {
public:
    TArray<FName> PawnList;
    TArray<FString> NameOfMesh;
    TArray<class UMaterial *> MaterialOfMesh;
    TArray<FString> aTipStrings;
    TArray<UClass *> ClassInventory;
    BYTE bDisallowedInv;
    TArray<UClass *> ClassWeapon;
    INT iNBGadgets;
    INT iNbObjectivesTaken;
};

struct MgmMatchSettings {
    BYTE unk_00[0x58];
    BITFIELD unk_58_0 : 4;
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
    BYTE DisallowedInventory[2];
    BYTE NumGadgets[2];
};

// GetMatchSettings
static inline MgmMatchSettings *GetMatchSettings()
{
    return static_cast<MgmMatchSettings *>(GGlobalContext->unk_184);
}

// GetTeamSettings
static inline ASTeamInfo *GetTeamSettings(INT TeamIndex)
{
    ATeamInfo *Team = GetMgmGameReplicationInfo()->Teams[TeamIndex];
    return Team && Team->IsA(&ASTeamInfo_PrivateStaticClass) ? static_cast<ASTeamInfo *>(Team) : 0;
}

// MgmGameScreen::ApplyPlayerSettings
void MgmGameScreen::ApplyPlayerSettings()
{
    GetMgmGameReplicationInfo()->bAvlb_SPY_ThermalVision = GetMatchSettings()->bAvlb_SPY_ThermalVision;
    GetMgmGameReplicationInfo()->bAvlb_SPY_NightVision = GetMatchSettings()->bAvlb_SPY_NightVision;
    GetMgmGameReplicationInfo()->bAvlb_SPY_Grab = GetMatchSettings()->bAvlb_SPY_Grab;
    GetMgmGameReplicationInfo()->bAvlb_SPY_Elbow = GetMatchSettings()->bAvlb_SPY_Elbow;
    GetMgmGameReplicationInfo()->bAvlb_SPY_LeathalDropTech = GetMatchSettings()->bAvlb_SPY_LeathalDropTech;
    GetMgmGameReplicationInfo()->bAvlb_MERC_Elbow = GetMatchSettings()->bAvlb_MERC_Elbow;
    GetMgmGameReplicationInfo()->bAvlb_MERC_LeathalDropTech = GetMatchSettings()->bAvlb_MERC_LeathalDropTech;
    GetMgmGameReplicationInfo()->bAvlb_MERC_EMFVision = GetMatchSettings()->bAvlb_MERC_EMFVision;
    GetMgmGameReplicationInfo()->bAvlb_MERC_MotiontrackingVision = GetMatchSettings()->bAvlb_MERC_MotiontrackingVision;
    GetMgmGameReplicationInfo()->bAvlb_MERC_Torche = GetMatchSettings()->bAvlb_MERC_Torche;
    GetMgmGameReplicationInfo()->bAvlb_MERC_Laser = GetMatchSettings()->bAvlb_MERC_Laser;
    GetMgmGameReplicationInfo()->bAvlb_MERC_Berserk = GetMatchSettings()->bAvlb_MERC_Berserk;
    GetMgmGameReplicationInfo()->bAvlb_MERC_Charge = GetMatchSettings()->bAvlb_MERC_Charge;
    GetTeamSettings(0)->bDisallowedInv = GetMatchSettings()->DisallowedInventory[0];
    GetTeamSettings(0)->iNBGadgets = GetMatchSettings()->NumGadgets[0];
    GetTeamSettings(1)->bDisallowedInv = GetMatchSettings()->DisallowedInventory[1];
    GetTeamSettings(1)->iNBGadgets = GetMatchSettings()->NumGadgets[1];
}

// MgmGameScreen::ReadPlayerSettings
void MgmGameScreen::ReadPlayerSettings()
{
    GetMatchSettings()->bAvlb_SPY_ThermalVision = GetMgmGameReplicationInfo()->bAvlb_SPY_ThermalVision;
    GetMatchSettings()->bAvlb_SPY_NightVision = GetMgmGameReplicationInfo()->bAvlb_SPY_NightVision;
    GetMatchSettings()->bAvlb_SPY_Grab = GetMgmGameReplicationInfo()->bAvlb_SPY_Grab;
    GetMatchSettings()->bAvlb_SPY_Elbow = GetMgmGameReplicationInfo()->bAvlb_SPY_Elbow;
    GetMatchSettings()->bAvlb_SPY_LeathalDropTech = GetMgmGameReplicationInfo()->bAvlb_SPY_LeathalDropTech;
    GetMatchSettings()->bAvlb_MERC_Elbow = GetMgmGameReplicationInfo()->bAvlb_MERC_Elbow;
    GetMatchSettings()->bAvlb_MERC_LeathalDropTech = GetMgmGameReplicationInfo()->bAvlb_MERC_LeathalDropTech;
    GetMatchSettings()->bAvlb_MERC_EMFVision = GetMgmGameReplicationInfo()->bAvlb_MERC_EMFVision;
    GetMatchSettings()->bAvlb_MERC_MotiontrackingVision = GetMgmGameReplicationInfo()->bAvlb_MERC_MotiontrackingVision;
    GetMatchSettings()->bAvlb_MERC_Torche = GetMgmGameReplicationInfo()->bAvlb_MERC_Torche;
    GetMatchSettings()->bAvlb_MERC_Laser = GetMgmGameReplicationInfo()->bAvlb_MERC_Laser;
    GetMatchSettings()->bAvlb_MERC_Berserk = GetMgmGameReplicationInfo()->bAvlb_MERC_Berserk;
    GetMatchSettings()->bAvlb_MERC_Charge = GetMgmGameReplicationInfo()->bAvlb_MERC_Charge;
    GetMatchSettings()->DisallowedInventory[0] = GetTeamSettings(0)->bDisallowedInv;
    GetMatchSettings()->NumGadgets[0] = static_cast<BYTE>(GetTeamSettings(0)->iNBGadgets);
    GetMatchSettings()->DisallowedInventory[1] = GetTeamSettings(1)->bDisallowedInv;
    GetMatchSettings()->NumGadgets[1] = static_cast<BYTE>(GetTeamSettings(1)->iNBGadgets);
}
