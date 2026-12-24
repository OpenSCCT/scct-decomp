// ai_pawn_methods.cpp -- methods of AEAIPawn: its mesh, its helmet, its inventory and what it sees
// Names without a script native of the same name are invented.

#include <math.h>
#include "../../actor/level_infos.h"
#include "../../engine/editor_globals.h"
#include "../../level/camera_zones.h"
#include "../../level/level.h"
#include "../../math/app_math.h"
#include "../../mesh/skeletal_mesh.h"
#include "../../object/class.h"
#include "../ai/ai_controller.h"
#include "../ai/ai_manager.h"
#include "../ai/pattern.h"
#include "../objects/accessory.h"
#include "../objects/weapon.h"
#include "ai_pawn.h"

// AEAIPawn::DisableAIToggled (0x31a050) -- gives up what the character holds in the manager, or wakes it.
void AEAIPawn::DisableAIToggled(UBOOL bDisable)
{
    if (bDisable) {
        if (AI && AI->AIManager && AI->AIManager->FindCornerLocked == this) {
            AI->AIManager->FindCornerLocked = 0;
            AI->Pattern->VirtualSlot174();
        }
        if (AI && AI->AIManager && AI->AIManager->FindCoverLocked == this) {
            AI->AIManager->FindCoverLocked = 0;
            AI->Pattern->VirtualSlot176();
        }
    } else {
        if (AI && AI->Pattern)
            AI->Pattern->VirtualSlot167();
        if (GRemoveUnusedMeshes && !GIsEditor && !MeshInstance && BackupMesh && bIsNPCPawn)
            RestoreMesh();
    }
    RefreshCameraZones();
}

// AEAIPawn::Spawned (0x31a160) -- the editor shows a character without a mesh as a common one.
void AEAIPawn::Spawned()
{
    if (GIsEditor && !Mesh)
        Mesh = (USkeletalMesh *)StaticLoadObject(USkeletalMesh::StaticClass(), 0, L"NPC.NPCA", 0, 0, 0);
}

// AEAIPawn::GetStartFrame (0x31b8f0) -- the frame at which an animation goes on where the walk is.
FLOAT AEAIPawn::GetStartFrame(const FName &Anim, FLOAT Speed1, FLOAT Speed2, FLOAT Speed3, FLOAT &Rate)
{
    Rate = (Speed3 + Speed3) / (Speed1 + Speed2);
    USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshInstance;
    FLOAT Ratio = GetAnimTime(AWalk) / GetAnimTime(AJogg) * MovementRatio + (1.0f - MovementRatio);
    FLOAT Average = (GetAnimTime(AWalk) / GetAnimTime(Anim) + Ratio) * 0.5f;
    FLOAT ChannelRate = Instance->GetChannelRate(0);
    FLOAT Current = Instance->GetActiveAnimFrame(0);
    Current = Instance->GetChannelFrames(0) * Current;
    FLOAT Frame = (ChannelRate * Rate * Average + Current) / Instance->GetChannelFrames(0);
    return Frame - floor(Frame);
}

// AEAIPawn::RestoreMesh (0x31c320) -- the character gets its mesh back, with its weapon and an animation.
void AEAIPawn::RestoreMesh()
{
    AEPawn::RestoreMesh();
    if (Mesh && DrawType == DT_Mesh) {
        eventSetupSkelMesh();
        if (!bInitMesh) {
            bInitMesh = 1;
            if (WeaponHandedness == 1)
                eventAttachWeaponToHand(1);
            else
                eventAttachWeaponToHand(0);
        }
        if (!bIgnoreInitialPlayAnim) {
            if (AWait != NAME_None)
                PlayAnimOnly(AWait, 1.0f, 0, 0, 0, 0, 0);
            else
                PlayAnimOnly(AWalk, 1.0f, 0, 0, 0, 0, 0);
        }
    }
}

// AEAIPawn::CollectPoints (0x31d2d0) -- adds the points of the character to a list.
void AEAIPawn::CollectPoints(TArray<FVector> &Points)
{
    Points.AddItem(Location);
    if (Mesh && MeshInstance)
        AEPawn::CollectPoints(Points);
}

// AEAIPawn::PostLoad (0x31dc30) -- drops the empty places of the inventory.
void AEAIPawn::PostLoad()
{
    AEPawn::PostLoad();
    for (INT i = 0; i < DynInitialInventory.Num(); i++) {
        if (!DynInitialInventory(i))
            DynInitialInventory.Remove(i--);
    }
}

// AEAIPawn::DelInventory (0x31dd00)
void AEAIPawn::DelInventory(INT Index)
{
    DynInitialInventory.Remove(Index);
}

// AEAIPawn::PutHelmet (0x31dda0) -- the character takes its helmet in place of its hat.
void AEAIPawn::PutHelmet()
{
    if (!m_bHelmetOn && m_Helmet && Health > 0 && !bIsInert) {
        m_Helmet->bHidden = 0;
        m_Helmet->SetCollision(1);
        m_bHelmetOn = 1;
        UClass *HatClass = StaticLoadClass(AEAccessory::StaticClass(), 0, L"EchelonIngredient.EHat", 0, 1, 0);
        for (INT i = 0; i < Accessories.Num(); i++) {
            if (Accessories(i).AccClass == HatClass && Accessories(i).AccGo) {
                XLevel->DestroyActor(Accessories(i).AccGo);
                Accessories.Remove(i);
                break;
            }
        }
    }
}

// AEAIPawn::CanSwitchBrain (0x318640)
UBOOL AEAIPawn::CanSwitchBrain(AEAIPawn *pOther)
{
    static FName s_Groggy(L"s_Groggy", FNAME_Intrinsic);

    if (AI && AI->Pattern && (AI->Pattern->bInSearch || AI->Pattern->bInAttack)
        && pOther && pOther->AI && pOther->AI->Pattern
        && (pOther->AI->Pattern->bInSearch || pOther->AI->Pattern->bInAttack)
        && !pOther->AI->bNotResponsive && !AI->bNotResponsive
        && pOther->AI->Pattern->bIsSoldier && AI->Pattern->bIsSoldier
        && !pOther->AI->bLadderMode && !AI->bLadderMode
        && pOther->AI->GetStateName() != s_Groggy && AI->GetStateName() != s_Groggy
        && !pOther->AI->bInTransition && !AI->bInTransition)
        return 1;
    return 0;
}
