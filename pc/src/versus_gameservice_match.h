// versus_gameservice_match.h -- the replicated state of a match that UGameServiceSubsystem reads
//
// Member names are the script variables of Engine.GameReplicationInfo and
// Engine.PlayerReplicationInfo.
#ifndef VERSUS_GAMESERVICE_MATCH_H
#define VERSUS_GAMESERVICE_MATCH_H

#include "versus_gameservice.h"

// SBase.STeamInfo
class ASTeamInfo : public UObject {
public:
    BYTE             unk_28[0x2e4];
    INT              TeamIndex;                 // 0x30c
    BYTE             unk_310[0x44];
    TArray<UClass *> ClassInventory;            // 0x354
    BYTE             bDisallowedInv;            // 0x360
    BYTE             unk_361[0x3];
    TArray<UClass *> ClassWeapon;               // 0x364
    INT              iNBGadgets;                // 0x370
};

class APlayerReplicationInfo : public UObject {
public:
    BYTE       unk_28[0x2e8];
    FString    PlayerName;                      // 0x310
    BYTE       unk_31c[0xac];
    ASTeamInfo *Team;                           // 0x3c8
    BYTE       unk_3cc[0xc];
    FLOAT      Score;                           // 0x3d8
    INT        Deaths;                          // 0x3dc
    FLOAT      ChattingTime;
    INT        iNbObjectivesTaken;              // 0x3e4
    BYTE       unk_3e8[0x2c];
    INT        Kills;                           // 0x414
    BYTE       unk_418[0x8];
    INT        GlobalScore;                     // 0x420
    INT        GlobalLevel;                     // 0x424
    BYTE       unk_428[0xc];
    INT        selGadgets;                      // 0x434
    BYTE       unk_438[0x10];
    DWORD      IsChatting : 1;                  // 0x448
    DWORD      bAdmin : 1;
    DWORD      bIsSpectator : 1;
    DWORD      bOnlySpectator : 1;
};

class AGameReplicationInfo : public UObject {
public:
    BYTE                             unk_28[0x2e8];
    DWORD                            bTeamGame : 1;     // 0x310
    DWORD                            bStopCountDown : 1;
    DWORD                            bMatchHasBegun : 1;
    DWORD                            bMatchLaunching : 1;
    DWORD                            bMatchLaunchingNow : 1;
    DWORD                            bTeamSymbolsUpdated : 1;
    DWORD                            ServerOnly : 1;
    DWORD                            Revenge : 1;
    DWORD                            GameWithRanking : 1;
    DWORD                            allowVoiceChat : 1;
    DWORD                            allowVoiceChatInLobby : 1;
    DWORD                            bAlternateMode : 1;
    DWORD                            bTutorMode : 1;
    DWORD                            bRandomMap : 1;
    INT                              RemainingTime;     // 0x314
    BYTE                             unk_318[0xc];
    INT                              TimeLimit;         // 0x324
    BYTE                             unk_328[0x8];
    INT                              TimesRespawn;      // 0x330
    INT                              TeamLivesATT;      // 0x334
    INT                              TeamLivesDEF;      // 0x338
    BYTE                             unk_33c[0x18];
    INT                              NumDisks;          // 0x354
    INT                              NumDisksToWin;     // 0x358
    BYTE                             unk_35c[0x4];
    INT                              sessionId;         // 0x360
    INT                              GamesInARow;       // 0x364
    BYTE                             unk_368[0x8];
    ASTeamInfo                      *Teams[2];          // 0x370
    BYTE                             unk_378[0x34];
    TArray<APlayerReplicationInfo *> PRIArray;          // 0x3ac
    DWORD                            Gadgets;           // 0x3b8: a bit for each bAvlb_ variable
    BYTE                             WinningTeam;       // 0x3bc: 0xff if nobody won
    BYTE                             WinningReason;     // 0x3bd
    BYTE                             GameMode;          // 0x3be: a GM_ number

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
};

enum { UBI_LADDER_MATCH = 4 };                   // FGameServiceClient::unk_157c

// A time no match reaches.
extern const FLOAT GNever;                       // 0x10bff190: 1e30

// How long the results of a match are kept, in seconds.
extern const FLOAT GResultsDelay;                // 0x10bff194: 30
extern const FLOAT GDisconnectionDelay;          // 0x10bff19c: 1

// The numbers at 0x50 of the object a level holds at 0x10: they identify the map.
struct FMapGuid {
    INT A;
    INT B;
    INT C;
    INT D;
};
struct UMapFile {
    BYTE     unk_0[0x50];
    FMapGuid Guid;                               // 0x50
};

// A name of the engine's name table
struct FNameEntry {
    BYTE  unk_0[0xc];
    TCHAR Name[1];                               // 0xc: as long as the name
};
extern TArray<FNameEntry *> FName_Names;

// UClass with the number that says which classes it is made from; see versus_class_primes.h.
class UPrimeClass : public UStruct {
public:
    BYTE  unk_2c[0xe0];
    DWORD Prime;                                 // 0x10c
    DWORD PrimeProduct;                          // 0x110
};

class AActor : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual INT VirtualSlot79();
    // Whether the actor is of a class or of one made from it: a class's product is divisible by
    // the prime of each of its super classes.
    UBOOL IsA(const UPrimeClass *Base) const
    {
        const UPrimeClass *Test = (const UPrimeClass *)Class;
        return (!Base || Test == Base) ? 1 : Test->PrimeProduct % Base->Prime == 0;
    }
};

// Engine.LevelInfo
class ALevelInfo : public AActor {
public:
    BYTE unk_28[0x480];
    BYTE NetMode;                                // 0x4a8: an ENetMode number
};
enum { NM_DedicatedServer = 1 };

// SBase.SPlayerController
class ASPlayerController : public AActor {
public:
    BYTE                    unk_28[0x360];
    APlayerReplicationInfo *PlayerReplicationInfo;  // 0x388
    BYTE                    unk_38c[0x8bc];
    UClass                 *SpyGadgets[4];          // 0xc48
    UClass                 *MercGadgets[4];         // 0xc58
    BYTE                    unk_c68[0x4];
    UClass                 *MercWeapon;             // 0xc6c

    static UPrimeClass PrivateStaticClass;          // 0x10c9cf58
};

// SBase.SObjectiveTrigger
class ASObjectiveTrigger : public AActor {
public:
    BYTE  unk_28[0x3b8];
    INT   takenTime;                             // 0x3e0
    DWORD bUntriggerEvent : 1;                   // 0x3e4
    DWORD bActive : 1;
    DWORD bTriggering : 1;
    DWORD bLocked : 1;
    DWORD complete : 1;
};

// SBase.SFlag
class ASFlag : public ASObjectiveTrigger {
public:
    BYTE     unk_3e8[0x34];
    UObject *FlagCarrier;                        // 0x41c
    BYTE     unk_420[0x8];
    INT      finalDropZone;                      // 0x428

    static UPrimeClass PrivateStaticClass;
};

// SBase.SObjective
class ASObjective : public AActor {
public:
    BYTE                         unk_28[0x2d0];
    TArray<ASObjectiveTrigger *> Triggers;       // 0x2f8
    BYTE                         unk_304[0x50];
    DWORD                        bScore : 1;     // 0x354
    DWORD                        bUntriggerEvent : 1;
    DWORD                        bShowStatusOnHud : 1;
    DWORD                        ObjectiveTaken : 1;
    DWORD                        activated : 1;
};

// SBase.SMission, an objective made of others
class ASMission : public ASObjective {
public:
    static UPrimeClass PrivateStaticClass;
};

// Core.Object.EGameMode
enum {
    GM_DiskHunt = 4,
    GM_Multi    = 5
};

// Engine.Level, as far as the game service reads it.
class ULevel {
public:
    BYTE             unk_0[0x10];
    UMapFile        *unk_10;                     // 0x10
    BYTE             unk_14[0x18];
    TArray<AActor *> Actors;                     // 0x2c
    BYTE             unk_38[0x34];
    TArray<AActor *> unk_6c;                     // 0x6c
    BYTE             unk_78[0x54];
    TArray<AActor *> unk_cc;                     // 0xcc: the objectives
    BYTE             unk_d8[0x14];
    UObject         *unk_ec;                     // 0xec

    ALevelInfo *GetLevelInfo() { return (ALevelInfo *)Actors(0); }
};

#endif // VERSUS_GAMESERVICE_MATCH_H
