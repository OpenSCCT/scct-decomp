// pawn_velocity.h -- pawn members of the velocity step and its script event (Versus)
#ifndef VERSUS_GAME_PAWN_PAWN_VELOCITY_H
#define VERSUS_GAME_PAWN_PAWN_VELOCITY_H

#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../core/name.h"
#include "../../object/object.h"
#include "../../math/core_math.h"

typedef unsigned __int64 QWORD;

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

#pragma pack(push, 4)
struct FStateFrame {
    BYTE unk_0[0x1c];
    QWORD ProbeMask;                        // +0x1c
};

// UObject::IsProbing
inline UBOOL UObject::IsProbing(FName ProbeName) const
{
    return ProbeName.Index < NAME_ProbeFirst || ProbeName.Index >= NAME_ProbeEnd || !StateFrame
        || (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.Index - NAME_ProbeFirst)));
}
#pragma pack(pop)

class UFunction;

class AActor : public UObject {
public:
    BYTE     unk_28[0x8c - 0x28];
    FVector  Velocity;                      // +0x8c
    FVector  Acceleration;                  // +0x98
    BYTE     unk_a4[0x2f4 - 0xa4];
    DWORD    unk_2f4_0 : 16;                // +0x2f4
    DWORD    bIsAPlayerController : 1;

    void eventModifyVelocity(FLOAT DeltaTime, FVector OldVelocity);
};

class APawn : public AActor {
public:
    BYTE     unk_2f8[0x38c - 0x2f8];
    AActor  *Controller;                    // +0x38c
    BYTE     unk_390[0x39c - 0x390];
    FLOAT    DesiredSpeed;                  // +0x39c
    BYTE     unk_3a0[0x3d8 - 0x3a0];
    FLOAT    AccelRate;                     // +0x3d8
    BYTE     unk_3dc[0x3e4 - 0x3dc];
    FLOAT    WalkingPct;                    // +0x3e4
    BYTE     unk_3e8[0x4a8 - 0x3e8];
    DWORD    unk_4a8_0 : 2;                 // +0x4a8
    DWORD    bIsWalking : 1;
    DWORD    unk_4a8_3 : 2;
    DWORD    bIsCrouched : 1;

    void calcVelocity(FVector AccelDir, FLOAT DeltaTime, FLOAT MaxSpeed, FLOAT Friction,
                      INT bFluid, INT bBrake);
};

#endif
