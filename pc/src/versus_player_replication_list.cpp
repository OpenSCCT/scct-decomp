// versus_player_replication_list.cpp -- APlayerReplicationInfo::GetOptimizedRepList
#include "versus_build.h"
#include "versus_player_replication_info.h"

// AReplicationInfo::GetOptimizedRepList
inline INT *AReplicationInfo::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr, UPackageMap *Map, UActorChannel *Channel)
{
    if (!bSkipActorPropertyReplication)
        Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    return Ptr;
}

// APlayerReplicationInfo::GetOptimizedRepList
INT *APlayerReplicationInfo::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr, UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AReplicationInfo::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(APlayerReplicationInfo, MinimapX);
        DOREP(APlayerReplicationInfo, MinimapY);
        DOREP(APlayerReplicationInfo, MinimapZ);
        DOREP(APlayerReplicationInfo, MinimapYaw);
        // guess: bit 2 of the actor flags at 0x2ec is bNetDirty
        if (unk_2ec_b0 & 4) {
            DOREP(APlayerReplicationInfo, Score);
            DOREP(APlayerReplicationInfo, Deaths);
            DOREP(APlayerReplicationInfo, iNbObjectivesTaken);
            DOREP(APlayerReplicationInfo, Kills);
            DOREP(APlayerReplicationInfo, bHasFlag);
            DOREP(APlayerReplicationInfo, OnlineIDLow);
            DOREP(APlayerReplicationInfo, OnlineIDHigh);
            DOREP(APlayerReplicationInfo, OnlineFlags);
            DOREP(APlayerReplicationInfo, NumLives);
            DOREP(APlayerReplicationInfo, IsChatting);
            DOREP(APlayerReplicationInfo, allowVoiceChat);
            DOREP(APlayerReplicationInfo, voiceChatQuality);
            DOREP(APlayerReplicationInfo, GlobalScore);
            DOREP(APlayerReplicationInfo, GlobalLevel);
            DOREP(APlayerReplicationInfo, GlobalFinishedGamesRatio);
            DOREP(APlayerReplicationInfo, GlobalSpyScore);
            DOREP(APlayerReplicationInfo, GlobalSenScore);
            DOREP(APlayerReplicationInfo, selGadgets);
            DOREP(APlayerReplicationInfo, bReadyToPlayAgain);
            DOREP(APlayerReplicationInfo, bIAmServer);
            DOREP(APlayerReplicationInfo, bIAmClient);
            DOREP(APlayerReplicationInfo, bVoiceBanned);
            // guess: bit 0 of the actor flags at 0x2f4 is bNetOwner
            if (!(unk_2f4[0] & 1)) {
                DOREP(APlayerReplicationInfo, Ping);
            }
            DOREP(APlayerReplicationInfo, PlayerVolume);
            DOREP(APlayerReplicationInfo, PlayerZone);
            DOREP(APlayerReplicationInfo, PlayerName);
            DOREP(APlayerReplicationInfo, PlayerID);
            DOREP(APlayerReplicationInfo, Team);
            DOREP(APlayerReplicationInfo, TeamID);
            DOREP(APlayerReplicationInfo, VoiceType);
            DOREP(APlayerReplicationInfo, bAdmin);
            DOREP(APlayerReplicationInfo, bIsSpectator);
            DOREP(APlayerReplicationInfo, bOnlySpectator);
            DOREP(APlayerReplicationInfo, bWaitingPlayer);
            DOREP(APlayerReplicationInfo, bReadyToPlay);
            DOREP(APlayerReplicationInfo, bOutOfLives);
            DOREP(APlayerReplicationInfo, CharacterName);
            DOREP(APlayerReplicationInfo, MyMeshNum);
            DOREP(APlayerReplicationInfo, bWelcomed);
            if (bNetInitial) {
                DOREP(APlayerReplicationInfo, StartTime);
            }
        }
    }
    return Ptr;
}
