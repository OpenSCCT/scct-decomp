// sbase_game_info.h -- the rules, the messages and the teams of a match
// Member names, types and offsets are those of the script packages. So are the class sizes.
#ifndef VERSUS_GAME_MISSION_SBASE_GAME_INFO_H
#define VERSUS_GAME_MISSION_SBASE_GAME_INFO_H

#include "../../actor/game_info.h"
#include "../../actor/replication_info.h"
#include "../../core/string_no_init.h"

class ASLANServerLink;
class ASLogManager;
class ASRJ45Checker;
class USMatchInfo;

// SBase.SGameInfo, 0x4d4 bytes
class ASGameInfo : public AGameInfo {
public:
    virtual ~ASGameInfo();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Events: each calls the script function of its name.
    void eventBroadcastTeamLocalizedMessage(BYTE Team, UClass *MessageClass, INT Switch,
        APlayerReplicationInfo *RelatedPRI_1, APlayerReplicationInfo *RelatedPRI_2,
        UObject *OptionalObject);

    USMatchInfo *MatchInfo;
    ASLANServerLink *IamLANServer;
    ASRJ45Checker *rj45checker;
    ASLogManager *GameLog;
    FStringNoInit InLAN;
    USound *PlayerStartSound;
    FLOAT BroadcastScoreTime;
    INT MaxTeamSize;
    BYTE WinnerTeam;
    BYTE PlayersToWait;
    BITFIELD bPlayersBalanceTeams : 1;
};

// SBase.SGameMessages, 0x548 bytes
class ASGameMessages : public ALocalMessage {
public:
    virtual ~ASGameMessages();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FStringNoInit CounterGrabLose;
    FStringNoInit CounterGrabWin;
    FStringNoInit ObjectiveTaken;
    FStringNoInit ObjectiveInterrupted;
    FStringNoInit AlarmActive;
    FStringNoInit MatchRestart;
    FStringNoInit Win;
    FStringNoInit Lose;
    FStringNoInit FlagTaken;
    FStringNoInit FlagRetaken;
    FStringNoInit FlagDropped;
    FStringNoInit FlagCaptured;
    FStringNoInit BombUnderAttack;
    FStringNoInit BombSecured;
    FStringNoInit BombNeutralized;
    FStringNoInit NeutralizeUnderAttack;
    FStringNoInit NeutralizeTaken;
    FStringNoInit EnemyLocked;
    FStringNoInit SpyOff;
    FStringNoInit SpyLockedByDef;
    FStringNoInit SpyUnLockedByDef;
    FStringNoInit Objectives;
    FStringNoInit Score;
    FStringNoInit Spies;
    FStringNoInit Sentries;
    FStringNoInit DropAttack1;
    FStringNoInit DropAttack2;
    FStringNoInit ElbowShock1;
    FStringNoInit ElbowShock2;
    FStringNoInit Grabbed1;
    FStringNoInit Grabbed2;
    FStringNoInit GrabbedTimeElapsed;
    FStringNoInit Intruder;
    FStringNoInit IntruderArea;
    FStringNoInit HackingSwitch;
    FStringNoInit GrabbedAssom;
    FStringNoInit GPOChaffed;
    FStringNoInit UnlockingAccess;
    FStringNoInit AccessUnlocked;
    FStringNoInit DoorTriggered;
    FStringNoInit SpyTrapActivated;
    FStringNoInit PresDetectorActivated;
    FStringNoInit ExtractionAtt;
    FStringNoInit ExtractionDef;
    FStringNoInit SabotageNoModem;
    FStringNoInit TeammateNoLivesLeft;
    FStringNoInit NoStickyCamAvailable;
};

// SBase.STeamInfo, 0x378 bytes
class ASTeamInfo : public ATeamInfo {
public:
    virtual ~ASTeamInfo();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    TArrayNoInit<FName> PawnList;
    TArrayNoInit<FString> NameOfMesh;
    TArrayNoInit<UMaterial *> MaterialOfMesh;
    TArrayNoInit<FString> aTipStrings;
    TArrayNoInit<UClass *> ClassInventory;
    BYTE bDisallowedInv;
    TArrayNoInit<UClass *> ClassWeapon;
    INT iNBGadgets;
    INT iNbObjectivesTaken;
};

#endif
