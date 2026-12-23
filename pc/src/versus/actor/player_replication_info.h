// player_replication_info.h -- Engine.PlayerReplicationInfo and its replication list helpers.
//
// actor/game_replication_info.h declares a shorter APlayerReplicationInfo without the
// GetOptimizedRepList override. This header declares the complete class for the unit that
// defines the override, so a unit includes one of the two headers, never both.
#ifndef VERSUS_ACTOR_PLAYER_REPLICATION_INFO_H
#define VERSUS_ACTOR_PLAYER_REPLICATION_INFO_H

#include "../game/pawn/pawn_action_events.h"
#include "info.h"
#include "../object/property_core.h"
#include "../net/net_channel.h"

struct FPropertyRetirement;

enum ENetRole { ROLE_None, ROLE_DumbProxy, ROLE_SimulatedProxy, ROLE_AutonomousProxy, ROLE_Authority };

// Engine.ReplicationInfo: 0x2f8 bytes, 78 virtual functions
class AReplicationInfo : public AInfo {
public:
    virtual ~AReplicationInfo();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel);
};

class ATeamInfo;

// Engine.PlayerReplicationInfo: 0x450 bytes, 78 virtual functions. Member names are the
// hardcoded property names GetOptimizedRepList passes to the property lookup; offsets and
// widths are the ones it compares. The script types of the object references are not checked.
class APlayerReplicationInfo : public AReplicationInfo {
public:
    virtual ~APlayerReplicationInfo();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FString   unk_2f8;
    FString   unk_304;
    FString   PlayerName;
    FString   CharacterName;
    FString   unk_328;
    FString   unk_334;
    FString   unk_340;
    FString   unk_34c;
    FString   unk_358;
    FString   unk_364;
    FString   unk_370;
    FString   unk_37c;
    FString   unk_388;
    FString   unk_394;
    FString   unk_3a0;
    FString   unk_3ac;
    FString   unk_3b8;
    UObject   *VoiceType;
    UObject   *Team;
    BYTE      unk_3cc[4];
    UObject   *PlayerVolume;
    UObject   *PlayerZone;
    INT       Score;
    INT       Deaths;
    BYTE      unk_3e0[4];
    INT       iNbObjectivesTaken;
    INT       Ping;
    INT       NumLives;
    INT       iTipNumber;
    INT       PlayerID;
    INT       OnlineIDLow;
    INT       OnlineIDHigh;
    BYTE      unk_400[8];
    INT       OnlineFlags;
    INT       TeamID;
    BYTE      unk_410[4];
    INT       Kills;
    INT       MyMeshNum;
    INT       StartTime;
    INT       GlobalScore;
    INT       GlobalLevel;
    INT       GlobalFinishedGamesRatio;
    INT       GlobalSpyScore;
    INT       GlobalSenScore;
    INT       selGadgets;
    INT       MinimapX;
    INT       MinimapY;
    INT       MinimapZ;
    INT       MinimapYaw;
    BITFIELD  IsChatting : 1, bAdmin : 1, bIsSpectator : 1, bOnlySpectator : 1;
    BITFIELD  bWaitingPlayer : 1, bReadyToPlay : 1, bOutOfLives : 1, bWelcomed : 1;
    BITFIELD  bReceivedPing : 1, bHasFlag : 1, bOnlineVoiceMuted : 1, bOnLiveVoiceHasMutedMe : 1;
    BITFIELD  bVoiceBanned : 1, bReadyToPlayAgain : 1, bIAmServer : 1, bIAmClient : 1;
    BITFIELD  unk_448_b16 : 1, allowVoiceChat : 1;
    BYTE      voiceChatQuality;
};

template<class T> inline T *FindObjectFast(UObject *Outer, FName Package, FName Group, FName Name, UBOOL ExactClass)
{
    return (T *)UObject::StaticFindObject(T::StaticClass(), Outer, Package, Group, Name, ExactClass);
}

template<class T> inline UBOOL NEQ(T A, T B, UPackageMap *, UActorChannel *)
{
    return A != B;
}

inline UBOOL NEQ(UObject *A, UObject *B, UPackageMap *Map, UActorChannel *Channel)
{
    if (Map->CanSerializeObject(A))
        return A != B;
    Channel->bActorMustStayDirty = 1;
    return B != 0;
}
UBOOL NEQ(FString A, FString B, UPackageMap *Map, UActorChannel *Channel);

#define DOREP(Class, Field) \
    if (NEQ(Field, ((Class *)Recent)->Field, Map, Channel)) { \
        static UProperty *Property_##Field = FindObjectFast<UProperty>(Class::StaticClass(), NAME_None, NAME_None, NAME_##Field, 0); \
        *Ptr++ = Property_##Field->RepIndex; \
    }

#endif
