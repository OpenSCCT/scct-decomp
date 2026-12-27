// Work item 0102: AMover virtual methods (vtable 0x308cc0 slots 8, 30, 16, 32, 78).
// Names follow UE2 AMover (PostLoad, PostEditMove, PostEditChange,
// PostRaytrace, SetWorldRaytraceKey); field offsets from the disassembly.

#include "../build.h"
#include "../../unreal_types.h"
#include "../math/core_math.h"
#include "mover.h"

template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

class ULevel
{
public:
    BYTE  unk_0[0x3a48];
    void *Hash;         // 0x3a48
};

// Collision hash helpers (neutral names; RVA 0x119a20 and 0x1198a0).
// FAKEMATCH: the original is an ordinary member function; the link passes its
// object on the stack, which __stdcall imitates here.
void __stdcall FUN_10a19a20(void *Hash, AActor *Actor);
// FAKEMATCH: the original is an ordinary member function; the link passes its
// object on the stack, which __stdcall imitates here.
void __stdcall FUN_10a198a0(void *Hash);

// Zero vector reached through a reference (0x10ccacc0).

// RVA 0xaf670, slot 8.
void AMover::PostLoad()
{
    AActor::PostLoad();
    SavedPos = FVector(-12345.f, -12345.f, -12345.f);
    SavedRot = FRotator(123, 456, 789);
}

// RVA 0xaf6d0, slot 30.
void AMover::PostEditMove()
{
    if (KeyNum == 0)
    {
        BasePos = Location - OldPos;
        BaseRot = Rotation - OldRot;
    }
    else
    {
        KeyPos[KeyNum] = Location - (BasePos + KeyPos[0]);
        KeyRot[KeyNum] = Rotation - (BaseRot + KeyRot[0]);
        OldPos = KeyPos[KeyNum];
        OldRot = KeyRot[KeyNum];
    }
    Location = BasePos + KeyPos[KeyNum];
}

// RVA 0xaf8c0, slot 16.
void AMover::PostEditChange()
{
    AActor::PostEditChange();
    KeyNum = Clamp((INT)KeyNum, 0, 7);
    BasePos = Location - OldPos;
    BaseRot = Rotation - OldRot;
    OldPos = KeyPos[KeyNum];
    OldRot = KeyRot[KeyNum];
    Location = BasePos + OldPos;
    Rotation = BaseRot + OldRot;
    PostEditMove();
}

// RVA 0xafa40, slot 32.
void AMover::PreRaytrace()
{
    SavedPos = GMath_Zero;
    SavedRot = FRotator(0, 0, 0);
    SetWorldRaytraceKey();
}

// RVA 0xafa80, slot 78.
void AMover::SetWorldRaytraceKey()
{
    if (WorldRaytraceKey != 255)
    {
        WorldRaytraceKey = Clamp((INT)WorldRaytraceKey, 0, 7);
        if (bCollideActors && XLevel->Hash)
            FUN_10a19a20(XLevel->Hash, this);
        Location = KeyPos[WorldRaytraceKey] + BasePos;
        Rotation = BaseRot + KeyRot[WorldRaytraceKey];
        if (bCollideActors && XLevel->Hash)
            FUN_10a198a0(XLevel->Hash);
    }
}
