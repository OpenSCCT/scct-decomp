#ifndef VERSUS_ACTOR_GAME_REPLICATION_INFO_H
#define VERSUS_ACTOR_GAME_REPLICATION_INFO_H

#if !defined(VERSUS_ACTOR_ACTOR_H) && !defined(VERSUS_GAME_PAWN_PAWN_ACTION_EVENTS_H)
#include "actor_partial.h"
#endif
class APlayerReplicationInfo;
struct FPropertyRetirement;
class UPackageMap;
class UActorChannel;

// Core.Object.EGameMode is serialized as a byte on Engine.GameReplicationInfo.
enum EGameMode {
    GM_Undefined, GM_Extraction, GM_Sabotage, GM_Neutralization,
    GM_DiskHunt, GM_Multi, GM_DeathMatch
};

#include "info_partial.h"

// Engine.ReplicationInfo: 0x2f8 bytes, 78 virtual functions
class AReplicationInfo : public AInfo {
public:
    virtual ~AReplicationInfo();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel);
};

// Engine.TeamInfo: 0x324 bytes, 78 virtual functions
class ATeamInfo : public AReplicationInfo {
public:
    virtual ~ATeamInfo();

    FString unk_2f8;
    BYTE    unk_304[8];
    INT     TeamIndex;
    BYTE    unk_310[0x324 - 0x310];
};

// Engine.GameReplicationInfo: 0x3c0 bytes, 78 virtual functions
class AGameReplicationInfo : public AReplicationInfo {
public:
    virtual ~AGameReplicationInfo();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FString               GameName;
    FString               m_ActualMapName;
    BITFIELD              bTeamGame : 1;
    BITFIELD              bStopCountDown : 1;
    BITFIELD              bMatchHasBegun : 1;
    BITFIELD              bMatchLaunching : 1;
    BITFIELD              bMatchLaunchingNow : 1;
    BITFIELD              bTeamSymbolsUpdated : 1;
    BITFIELD              ServerOnly : 1;
    BITFIELD              Revenge : 1;
    BITFIELD              GameWithRanking : 1;
    BITFIELD              allowVoiceChat : 1;
    BITFIELD              allowVoiceChatInLobby : 1;
    BITFIELD              bAlternateMode : 1;
    BITFIELD              bTutorMode : 1;
    BITFIELD              bRandomMap : 1;
    INT                   RemainingTime, ElapsedTime, RemainingMinute;
    FLOAT                 SecondCount;
    INT                   TimeLimit;
    INT                   TotalTeamLives[2], TimesRespawn, TeamLivesATT, TeamLivesDEF;
    INT                   NumObjectives, NumDogTagsTaken, NbPublicSlots, iGamesInARow;
    INT                   iScoresInARow[2], NumDisks, NumDisksToWin, NumDisksMax;
    INT                   sessionId, GamesInARow, LastTimeObjectif;
    BYTE                  voiceChatQuality;
    class ATeamInfo      *Teams[2];
    FString               ServerName;
    FString               ShortName;
    FString               AdminName;
    FString               AdminEmail;
    INT                   ServerRegion;
#ifdef VERSUS_LTCG_H
    // The legacy destructor receipt models the private stack-this calling convention.
    TArrayNoInit<class APlayerReplicationInfo *> PRIArray;
#else
    TArray<APlayerReplicationInfo *> PRIArray;
#endif
    BITFIELD              bAvlb_SPY_ThermalVision : 1;
    BITFIELD              bAvlb_SPY_NightVision : 1;
    BITFIELD              bAvlb_SPY_Grab : 1;
    BITFIELD              bAvlb_SPY_Elbow : 1;
    BITFIELD              bAvlb_SPY_LeathalDropTech : 1;
    BITFIELD              bAvlb_MERC_Elbow : 1;
    BITFIELD              bAvlb_MERC_LeathalDropTech : 1;
    BITFIELD              bAvlb_MERC_EMFVision : 1;
    BITFIELD              bAvlb_MERC_MotiontrackingVision : 1;
    BITFIELD              bAvlb_MERC_Torche : 1;
    BITFIELD              bAvlb_MERC_Laser : 1;
    BITFIELD              bAvlb_MERC_Berserk : 1;
    BITFIELD              bAvlb_MERC_Charge : 1;
    BYTE                  WinningTeam, WinningReason, GameMode;
};

// Engine.PlayerReplicationInfo: 0x450 bytes, 78 virtual functions
class APlayerReplicationInfo : public AReplicationInfo {
public:
    virtual ~APlayerReplicationInfo();

    FString unk_2f8;
    FString unk_304;
    FString PlayerName;
    FString unk_31c;
    FString unk_328;
    FString unk_334;
    FString unk_340;
    FString unk_34c;
    FString unk_358;
    FString unk_364;
    FString unk_370;
    FString unk_37c;
    FString unk_388;
    FString unk_394;
    FString unk_3a0;
    FString unk_3ac;
    FString unk_3b8;
    BYTE    unk_3c4[4];
    ATeamInfo *Team;
    BYTE    unk_3cc[0x3e4 - 0x3cc];
    INT     iNbObjectivesTaken;
    BYTE    unk_3e8[4];
    INT     NumLives;
    INT     iTipNumber;
    BYTE    unk_3f4[0x414 - 0x3f4];
    INT     Kills;
    BYTE    unk_418[0x448 - 0x418];
    BITFIELD IsChatting : 1, bAdmin : 1, bIsSpectator : 1, bOnlySpectator : 1;
    BITFIELD bWaitingPlayer : 1, bReadyToPlay : 1, bOutOfLives : 1, bWelcomed : 1;
    BITFIELD bReceivedPing : 1, bHasFlag : 1, bOnlineVoiceMuted : 1, bOnLiveVoiceHasMutedMe : 1;
    BITFIELD bVoiceBanned : 1, bReadyToPlayAgain : 1, bIAmServer : 1;
    BYTE    unk_44c[4];
};

#endif
