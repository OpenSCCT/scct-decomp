// Work item 0052: Versus RVA 0x130ba0-0x130cbb
// ULevel::ServerTickClients (0x130ba0) and ULevel::IsPaused (0x130c80).

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/containers.h"
#include "../actor/info.h"
#include "../net/channels.h"
#include "../net/net_driver.h"

class APlayerController;

// Inferred struct name: 4-slot inline connection/channel cache on AActor.
struct FActorChannelEntry
{
    UNetConnection *Connection;     // +0x00
    UActorChannel *Channel;         // +0x04
};

inline UActorChannel *AActor::FindChannel(UNetConnection *Conn)
{
    if (bMustInitNetChannels)
        return 0;
    for (INT i = 0; i < 4; i++)
    {
        if (ActorNetChannels[i].ActorConnection == Conn)
            return ActorNetChannels[i].NetChannel;
    }
    return 0;
}

class UEngine
{
public:
    BYTE unk_00[0x94];
    UBOOL bPaused_94;               // +0x94 (neutral name: forces IsPaused true when non-zero)
};

class ULevel;

// RVA 0x130730: ULevel::ServerTickClient; link-time convention takes Level on the stack.
// FAKEMATCH: the original is an ordinary member function; the link passes its
// object on the stack, which __stdcall imitates here.
void __stdcall ULevel_ServerTickClient(ULevel *Level, UNetConnection *Connection, FLOAT DeltaSeconds);

class ULevel
{
public:
    BYTE unk_00[0x2c];
    TArray<AActor *> Actors;        // +0x2c
    BYTE unk_38[0xdc - 0x38];
    TArray<AActor *> NetActors;     // +0xdc (inferred name: actors checked for bNetDirty)
    BYTE unk_e8[0xec - 0xe8];
    UNetDriver *NetDriver;          // +0xec
    UEngine *Engine;                // +0xf0
    BYTE unk_f4[0x190 - 0xf4];
    DOUBLE TimeSeconds;             // +0x190

    inline ALevelInfo *GetLevelInfo()
    {
        return (ALevelInfo *)Actors(0);
    }

    void ServerTickClients(FLOAT DeltaSeconds);
    UBOOL IsPaused();
};

// RVA 0x130ba0: ULevel::ServerTickClients
void ULevel::ServerTickClients(FLOAT DeltaSeconds)
{
    INT NumClients = NetDriver->ClientConnections.Num();
    UNetConnection **Connections = &NetDriver->ClientConnections(0);
    INT NumActors = NetActors.Num();
    AActor **ActorPtr = &NetActors(0);

    for (INT i = 0; i < NumActors; i++, ActorPtr++)
    {
        AActor *Actor = *ActorPtr;
        if (Actor && Actor->bNetDirty)
        {
            UNetConnection **ConnPtr = Connections;
            for (INT j = 0; j < NumClients; j++, ConnPtr++)
            {
                UNetConnection *Conn = *ConnPtr;
                if (Conn->Actor && Conn->State == USOCK_Open)
                {
                    UActorChannel *Ch = Actor->FindChannel(Conn);
                    if (Ch)
                        Ch->bActorDirty = 1;
                }
            }
            Actor->bNetDirty = 0;
        }
    }

    UNetConnection **ConnPtr = Connections;
    for (INT j = 0; j < NumClients; j++, ConnPtr++)
        ULevel_ServerTickClient(this, *ConnPtr, DeltaSeconds);
}

// RVA 0x130c80: ULevel::IsPaused
UBOOL ULevel::IsPaused()
{
    return Engine->bPaused_94 || (GetLevelInfo()->Pauser && TimeSeconds >= GetLevelInfo()->PauseDelay);
}

// Scaffolding for LTCG link, not part of the unit.
void Driver_130ba0(ULevel *Level, FLOAT DeltaSeconds)
{
    Level->ServerTickClients(DeltaSeconds);
}
