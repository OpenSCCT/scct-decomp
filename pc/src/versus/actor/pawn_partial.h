// pawn_partial.h -- AController, APawn and APlayerController
#ifndef VERSUS_ACTOR_PAWN_PARTIAL_H
#define VERSUS_ACTOR_PAWN_PARTIAL_H

#include "actor_partial.h"
#include "../core/containers.h"

#include "../core/array_no_init.h"
class APawn;

// Engine.Controller: 0x3c4 bytes, 83 virtual functions
class AController : public AActor {
public:
    virtual ~AController();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();

    BYTE    unk_2f8[0x4];
    APawn  *Pawn;                 // +0x2fc; registered Engine.Controller hierarchy
    BYTE    unk_300[0x74];
    FString unk_374;
    BYTE    unk_380[8];
    class APlayerReplicationInfo *PlayerReplicationInfo;
    BYTE    unk_38c[0x3c4 - 0x38c];
};

// Engine.PlayerController: 0x604 bytes, 84 virtual functions
class APlayerController : public AController {
public:
    virtual ~APlayerController();
    virtual void VirtualSlot83();

    BYTE unk_3c4[0x598 - 0x3c4];
    class AGameReplicationInfo *GameReplicationInfo;
    BYTE unk_59c[0x5d0 - 0x59c];
    FLOAT fDateLastShootedPawn;
    BYTE unk_5d4[0x604 - 0x5d4];
};

// Engine.Pawn: 0x4b0 bytes, 84 virtual functions
class APawn : public AActor {
public:
    virtual ~APawn();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();

    BYTE              unk_2f8[0x150];
    TArrayNoInit<INT> BoneMirrors;
    FString           unk_454;
    BYTE              unk_460[0x30];
    FString           unk_490;
    BYTE              unk_49c[0x14];
};

#endif // VERSUS_UNREAL_PAWN_H
