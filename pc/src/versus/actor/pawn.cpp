// Work item 0103 (w3): AMover key-position updates (RVA 0xafb90, 0xafc90)
// and small ASPawnAttaque controller queries (RVA 0xafda0..0xafe10).
// LTCG unit: FCollisionHash::AddActor takes the actor in EBX, and the two
// helpers at 0xafdf0 / 0xafe10 take their object in EAX.
// Field names follow UE2 movers (KeyNum, BasePos, BaseRot, KeyPos, KeyRot,
// Location, Rotation, XLevel) where the layout supports it; other fields
// use neutral offset names.

#include "../build.h"
#include "../../unreal_types.h"
#include "../math/core_math.h"
#include "mover.h"
#include "../game/pawn/spawns.h"
#include "controller.h"

template <class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

class FCollisionHash
{
public:
    void AddActor(AActor *Actor);       // retail 0x10a198a0 (LTCG: Actor in EBX)
};

// retail 0x10a19a20, FCollisionHash::RemoveActor (LTCG: hash and actor on the stack)
// FAKEMATCH: the original is an ordinary member function; the link passes its
// object on the stack, which __stdcall imitates here.
void __stdcall FCollisionHash_RemoveActor(FCollisionHash *Hash, AActor *Actor);

class ULevel
{
public:
    BYTE unk_0[0x3a48];
    FCollisionHash *Hash;               // 0x3a48
};

// Global pointer read by the mover reset (retail 0x10ccacc0).

// RVA 0xafb90 (AMover vtable[79]); near: 15 bytes, x87 operand order of Location.Y/Z and rotation load order differ
void AMover::SetBrushRaytraceKey()
{
    BrushRaytraceKey = Clamp((INT)BrushRaytraceKey, 0, 7);
    if (bCollideActors && XLevel->Hash)
        FCollisionHash_RemoveActor(XLevel->Hash, this);
    Location = BasePos + KeyPos[BrushRaytraceKey];
    Rotation = BaseRot + KeyRot[BrushRaytraceKey];
    if (bCollideActors && XLevel->Hash)
        XLevel->Hash->AddActor(this);
}

// RVA 0xafc90 (AMover vtable[33]); near: 15 bytes, x87 operand order of Location.Y/Z differs
void AMover::PostRaytrace()
{
    if (bCollideActors && XLevel->Hash)
        FCollisionHash_RemoveActor(XLevel->Hash, this);
    Location = KeyPos[KeyNum] + BasePos;
    Rotation = BaseRot + KeyRot[KeyNum];
    if (bCollideActors && XLevel->Hash)
        XLevel->Hash->AddActor(this);
    SavedPos = GMath_Zero;
    SavedRot = FRotator(0, 0, 0);
}

// RVA 0xafda0 (ASPawnAttaque vtable[24])
APawn *APawn::GetPlayerPawn() const
{
    if (Controller && (Controller->bIsAPlayerController))
        return ((APlayerController *)Controller)->Player ? (APawn *)this : 0;
    return 0;
}

// RVA 0xafdd0 (ASPawnAttaque vtable[25])
UBOOL APawn::IsPlayerPawn()
{
    if (Controller && (Controller->bIsPlayer))
        return 1;
    return 0;
}

// RVA 0xafdf0 (LTCG: this in EAX)
__declspec(noinline) UBOOL APawn::IsHumanControlled()
{
    if (Controller && (Controller->bIsAPlayerController))
        return 1;
    return 0;
}

// RVA 0xafe10 (LTCG: this in EAX)
__declspec(noinline) UBOOL APawn::IsLocallyControlled()
{
    if (Controller && Controller->IsLocalPlayerController())
        return 1;
    return 0;
}

// ---------------------------------------------------------------------------
// Scaffolding for the link, not part of the unit: a stand-in body for the
// retail AddActor so the linker gives it retail's register convention, and
// drivers calling the functions the way retail callers do.

FBox *UnnamedBox(AActor *Actor, FBox *Out);
FBox *UnnamedExpand(FBox *In, FBox *Out, FLOAT By);
void UnnamedInsert(FCollisionHash *Hash, AActor *Actor, INT X);

__declspec(noinline) void FCollisionHash::AddActor(AActor *Actor)
{
    FBox Tmp, Tmp2;
    if (!Actor || Actor->bPendingDelete)
        return;
    if (Actor->RenderRevision > 0)
        FCollisionHash_RemoveActor(this, Actor);
    Actor->OctreeBox = *UnnamedBox(Actor, &Tmp);
    Actor->OctreeBox = *UnnamedExpand(&Actor->OctreeBox, &Tmp2, 4.2f);
    for (INT i = 0; i < Actor->Leaves.Num(); i++)
        UnnamedInsert(this, Actor, Actor->Leaves(i));
}

void Escape(void *);
void Driver_afb90(AMover *A, AMover *B) { A->AMover::SetBrushRaytraceKey(); B->AMover::SetBrushRaytraceKey(); }
void Driver_afc90(AMover *A, AMover *B) { Escape(&GMath_Zero); A->AMover::PostRaytrace(); B->AMover::PostRaytrace(); }
void Driver_afda0(ASPawnAttaque *A) { Escape(A->APawn::GetPlayerPawn()); Escape((void *)A->APawn::IsPlayerPawn()); }
void Driver_afdf0(ASPawnAttaque *A, ASPawnAttaque *B) { Escape((void *)A->IsHumanControlled()); Escape((void *)B->IsHumanControlled()); }
void Driver_afe10(ASPawnAttaque *A, ASPawnAttaque *B) { Escape((void *)A->IsLocallyControlled()); Escape((void *)B->IsLocallyControlled()); }
