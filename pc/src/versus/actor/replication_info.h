// replication_info.h -- what clients know about the match, teams and players
// Member names, types and offsets are those of the script packages. So are the class sizes.
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// GetEndReason, IsLocalPlayerPRI.
#ifndef VERSUS_ACTOR_REPLICATION_INFO_H
#define VERSUS_ACTOR_REPLICATION_INFO_H

#include "info.h"
#include "../core/string_no_init.h"

class ACarriedObject;
class ATeamInfo;

// Engine.ReplicationInfo, 0x2f8 bytes
class AReplicationInfo : public AInfo {
public:
    virtual ~AReplicationInfo();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// Engine.GameReplicationInfo, 0x3c0 bytes
class AGameReplicationInfo : public AReplicationInfo {
public:
    virtual ~AGameReplicationInfo();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // The service's number for the way the match ended.
    INT GetEndReason()
    {
        if (WinningReason == 0)
            return 3;
        else if (WinningReason == 1)
            return 4;
        else
            return WinningReason == 2 ? 2 : 0;
    }
    INT GetEndReason(INT bFinished)
    {
        return WinningTeam == 0xff ? bFinished : GetEndReason();
    }

    FStringNoInit GameName;
    FStringNoInit m_ActualMapName;
    BITFIELD bTeamGame : 1;
    BITFIELD bStopCountDown : 1;
    BITFIELD bMatchHasBegun : 1;
    BITFIELD bMatchLaunching : 1;
    BITFIELD bMatchLaunchingNow : 1;
    BITFIELD bTeamSymbolsUpdated : 1;
    BITFIELD ServerOnly : 1;
    BITFIELD Revenge : 1;
    BITFIELD GameWithRanking : 1;
    BITFIELD allowVoiceChat : 1;
    BITFIELD allowVoiceChatInLobby : 1;
    BITFIELD bAlternateMode : 1;
    BITFIELD bTutorMode : 1;
    BITFIELD bRandomMap : 1;
    INT RemainingTime;
    INT ElapsedTime;
    INT RemainingMinute;
    FLOAT SecondCount;
    INT TimeLimit;
    INT TotalTeamLives[2];
    INT TimesRespawn;
    INT TeamLivesATT;
    INT TeamLivesDEF;
    INT NumObjectives;
    INT NumDogTagsTaken;
    INT NbPublicSlots;
    INT iGamesInARow;
    INT iScoresInARow[2];
    INT NumDisks;
    INT NumDisksToWin;
    INT NumDisksMax;
    INT sessionId;
    INT GamesInARow;
    INT LastTimeObjectif;
    BYTE voiceChatQuality;
    ATeamInfo *Teams[2];
    FStringNoInit ServerName;
    FStringNoInit ShortName;
    FStringNoInit AdminName;
    FStringNoInit AdminEmail;
    INT ServerRegion;
    TArrayNoInit<APlayerReplicationInfo *> PRIArray;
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
    BYTE WinningTeam;
    BYTE WinningReason;
    BYTE GameMode;
};

// Engine.PlayerReplicationInfo, 0x450 bytes
class APlayerReplicationInfo : public AReplicationInfo {
public:
    virtual ~APlayerReplicationInfo();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual void PostNetReceive(FActorStateRecord *Old);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    int IsLocalPlayerPRI();

    FStringNoInit StringSpectating;
    FStringNoInit StringUnknown;
    FStringNoInit PlayerName;
    FStringNoInit CharacterName;
    FStringNoInit OldCharacterName;
    FStringNoInit OldName;
    FStringNoInit PreviousName;
    FStringNoInit sSpectatorMode;
    FStringNoInit sRespawnTime;
    FStringNoInit sFollowPlayer;
    FStringNoInit sScore;
    FStringNoInit sDeath;
    FStringNoInit sObjectives;
    FStringNoInit sSpawnLeft;
    FStringNoInit sNoRespawnLeft;
    FStringNoInit sRemainingTime;
    FStringNoInit sPressStart;
    UClass *VoiceType;
    ATeamInfo *Team;
    ACarriedObject *HasFlag;
    AVolume *PlayerVolume;
    AZoneInfo *PlayerZone;
    FLOAT Score;
    INT Deaths;
    FLOAT ChattingTime;
    INT iNbObjectivesTaken;
    INT Ping;
    INT NumLives;
    INT iTipNumber;
    INT PlayerID;
    INT OnlineIDLow;
    INT OnlineIDHigh;
    INT OnlineTeamIDLow;
    INT OnlineTeamIDHigh;
    INT OnlineFlags;
    INT TeamID;
    INT GoalsScored;
    INT Kills;
    INT MyMeshNum;
    INT StartTime;
    INT GlobalScore;
    INT GlobalLevel;
    INT GlobalFinishedGamesRatio;
    INT GlobalSpyScore;
    INT GlobalSenScore;
    INT selGadgets;
    INT MinimapX;
    INT MinimapY;
    INT MinimapZ;
    INT MinimapYaw;
    BITFIELD IsChatting : 1;
    BITFIELD bAdmin : 1;
    BITFIELD bIsSpectator : 1;
    BITFIELD bOnlySpectator : 1;
    BITFIELD bWaitingPlayer : 1;
    BITFIELD bReadyToPlay : 1;
    BITFIELD bOutOfLives : 1;
    BITFIELD bWelcomed : 1;
    BITFIELD bReceivedPing : 1;
    BITFIELD bHasFlag : 1;
    BITFIELD bOnlineVoiceMuted : 1;
    BITFIELD bOnLiveVoiceHasMutedMe : 1;
    BITFIELD bVoiceBanned : 1;
    BITFIELD bReadyToPlayAgain : 1;
    BITFIELD bIAmServer : 1;
    BITFIELD bIAmClient : 1;
    BITFIELD bQuittedMatch : 1;
    BITFIELD allowVoiceChat : 1;
    BITFIELD bVisibleFromDedicatedServer : 1;
    BYTE voiceChatQuality;
};

// Engine.TeamInfo, 0x324 bytes
class ATeamInfo : public AReplicationInfo {
public:
    virtual ~ATeamInfo();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FStringNoInit TeamName;
    INT Size;
    FLOAT Score;
    INT TeamIndex;
    FColor TeamColor;
    FColor AltTeamColor;
    AActor *HomeBase;
    UClass *DefaultPlayerClass;
    UMaterial *TeamIcon;
};

#endif
