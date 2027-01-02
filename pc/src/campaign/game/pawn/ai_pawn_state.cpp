// ai_pawn_state.cpp -- AEAIPawn: what it is able to do, and what it passes on to its controller and its pattern
#include "../../actor/level_infos.h"
#include "../../mesh/skeletal_mesh.h"
#include "../ai/ai_controller.h"
#include "../ai/pattern.h"
#include "../ai/transition_controller.h"
#include "ai_pawn.h"

class AEAIZone;

// VIEW: part of UEAIZone, the zones of ALevelInfo::EAIZones. The name of the method is invented.
class FZoneMembers {
public:
    void RemovePawn(AEAIPawn *EPawn);  // 0x9aef0
};

// VIEW: part of UStaticMesh. The name is that of the Campaign function.
class UStaticMeshTextures {
public:
    void CollectTextures(TArray<UTexture *> &tex);  // 0xb7870
};

// VIEW: part of AEPattern, to be joined with ../ai/pattern.h. The script native of the same name runs it.
class FPatternEvents {
public:
    void SendPostAttackPatternEvent();  // 0x296e30
};

// VIEW: part of AEAIPawn, to be joined with ai_pawn.h: slot 204 returns a value. The name is invented.
class AEAIPawnSlots : public AEAIPawn {
public:
    UBOOL IsFlashlightOn();             // slot 204: 0x318620
    void SetBlockingActor(UObject *Object);  // slot 201: 0x318c90
};

// VIEW: part of AEPawn. The name is invented.
class FPawnBlocking {
public:
    void SetBlockingActor(UObject *Object);  // 0x27bb80
};

// AEAIPawn::IsReallyDisable: whether a character that is switched off needs no more work: it does not move by its
// animation, sits on nothing and has not been seen for a second. The vtable and the C++ block of the script class name it.
UBOOL AEAIPawn::IsReallyDisable()
{
    static FName NAME_Grabbed(L"s_Grabbed", FNAME_Intrinsic);
    static FName NAME_Carried(L"s_Carried", FNAME_Intrinsic);
    static FName NAME_Unconscious(L"s_Unconscious", FNAME_Intrinsic);
    static FName NAME_Dying(L"s_Dying", FNAME_Intrinsic);
    if (Physics != PHYS_RootMotion && !(AI && (AI->FurnitureStep == 1 || AI->FurnitureStep == 2))
        && (bGhost || LastRenderTime == 0.0f || Level->TimeSeconds - 1.0f > LastRenderTime
            || (AI && !AI->CurrentNavMesh)))
        return 1;
    return 0;
}

// AEAIPawn::IsBlockedBy: a character passes its own dummy, what is thrown and, while it falls, other characters. The
// vtable and the C++ block of the script class name it.
INT AEAIPawn::IsBlockedBy(const AActor *Other, DWORD TraceFlags) const
{
    if (Other == (AActor *)m_pDummy || (Physics == PHYS_Falling && Other->bIsPawn) || Other->bIsProjectile
        || (Base && Base->bIsPlayerPawn))
        return 0;
    return AActor::IsBlockedBy(Other, TraceFlags);
}

// AEAIPawn::CheckConeOfVision: asks the pattern. The vtable and the C++ block of the script class name it.
UBOOL AEAIPawn::CheckConeOfVision(FVector &Point, INT EnemyIndex)
{
    if (AI && AI->Pattern)
        return AI->Pattern->CheckConeOfVision(Point, EnemyIndex);
}

// AEAIPawnSlots::IsFlashlightOn: whether the character has its flashlight on. Slot 204 of the vtable. The name is
// invented.
UBOOL AEAIPawnSlots::IsFlashlightOn()
{
    return AI ? AI->bFlashlight : 0;
}

// AEAIPawn::RemoveMesh: a character without a mesh cannot go on with a transition. The vtable and the C++ block of the
// script class name it.
void AEAIPawn::RemoveMesh()
{
    if (AI && AI->m_pTransitionController)
        AI->m_pTransitionController->ClearTransitions(this);
    AEPawn::RemoveMesh();
}

// AEAIPawn::SetStress: makes the pattern more stressed unless the character is switched off. The vtable and the C++
// block of the script class name it.
void AEAIPawn::SetStress(UBOOL bCheckIfDisable)
{
    UBOOL bDisabled = bCheckIfDisable && bDisableAI && IsReallyDisable();
    if (AI && AI->Pattern && !bDisabled)
        AI->Pattern->RaiseStress();
}

// AEAIPawn::CollectTextures: also those of the helmet. The vtable and the C++ block of the script class name it.
UBOOL AEAIPawn::CollectTextures(TArray<UTexture *> &tex, const FZoneBits *_zonebits)
{
    if (AEPawn::CollectTextures(tex, _zonebits)) {
        if (m_HelmetMesh)
            ((UStaticMeshTextures *)m_HelmetMesh)->CollectTextures(tex);
        return 1;
    }
    return 0;
}

// AEAIPawn::SendPostAttackPatternEvent: passes it on to the pattern. The vtable and the C++ block of the script class
// name it.
void AEAIPawn::SendPostAttackPatternEvent()
{
    if (AI && AI->Pattern)
        ((FPatternEvents *)AI->Pattern)->SendPostAttackPatternEvent();
}

// AEAIPawnSlots::SetBlockingActor: what AEPawn does with an object unless a field of it is set. Slot 201 of the vtable.
// The name is invented.
void AEAIPawnSlots::SetBlockingActor(UObject *Object)
{
    if (Object && !*(INT *)((BYTE *)Object + 0x3c))
        ((FPawnBlocking *)this)->SetBlockingActor(Object);
}

// AEAIPawn::PostScriptDestroyed: takes the character out of the zones of the level. The vtable and the C++ block of the
// script class name it.
void AEAIPawn::PostScriptDestroyed()
{
    AActor::PostScriptDestroyed();
    for (INT i = 0; i < Level->EAIZones.Num(); i++)
        ((FZoneMembers *)Level->EAIZones(i))->RemovePawn(this);
}

// AEAIPawn::ResetFlashlightBone: turns the hand with the flashlight back a step. The C++ block of the script class
// declares it.
void AEAIPawn::ResetFlashlightBone()
{
    static FName NAME_LeftHand(L"B L Hand", FNAME_Intrinsic);
    USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshInstance;
    FLOAT Alpha = Max(0.0f, Instance->GetBoneDirectionAlpha(NAME_LeftHand) - 0.1f);
    if (Alpha > 0.0f)
        Instance->SetBoneDirection(NAME_LeftHand, LastFlashlightBoneRotation, GDefaultVector, Alpha, 9);
}
