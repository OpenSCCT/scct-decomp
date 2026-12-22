// versus_uniaudio_start_types.h -- the pawn, mesh and level data a starting sound reads
#ifndef VERSUS_UNIAUDIO_START_TYPES_H
#define VERSUS_UNIAUDIO_START_TYPES_H

#include "versus_uniaudio_scene.h"

class USkeletalMesh {
public:
    static UClass PrivateStaticClass;
};

class USkeletalMeshInstance : public UObject {
public:
    FCoords GetBoneCoords(DWORD Bone, UBOOL bRelative);         // RVA 0xb7b50, names invented
};

class APawn : public AActor {
public:
    static UClass PrivateStaticClass;                           // RVA 0x3c1568

    UBOOL IsLocallyControlled();                                // RVA 0xafe10, invented name

    BYTE    unk_2ec[0xa0];
    AActor *Controller;                                         // +0x38c, guess
};

// Cast<APawn>, RVA 0xc20f0
APawn *CastPawn(UObject *Object);

class UModel {
public:
    FPointRegion PointRegion(AZoneInfo *Zone, const FVector &Location) const;   // RVA 0x143370
};

class ULevel {
public:
    // How much of a sound gets from one zone to another. RVA 0xf82a0, invented name.
    FLOAT GetZoneAttenuation(INT From, INT To, FLOAT Base);

    UBOOL SingleLineCheck(struct FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                          const FVector &Start, DWORD TraceFlags, const FVector &Extent);

    BYTE    unk_0[0x13c];
    UModel *Model;                          // +0x13c
    BYTE    unk_140[0x3928];
    BYTE    ZoneDistance[64][64];           // +0x3a68, guess: the zones between two zones
};

#endif
