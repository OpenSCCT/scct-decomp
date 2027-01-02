// bone_attachments.cpp -- what hangs on the bones of AEPawn and what moves it

#include "audio_views.h"
#include "../ai/ai_controller_move_views.h"
#include "echelon_pawn_views.h"
#include "../mission/inventory.h"
#include "../objects/weapon.h"
#include "mesh_step_views.h"
#include "out_of_line_views.h"
#include "pawn_helper_views.h"
#include "../../mesh/skeletal_mesh.h"
#include "../../actor/volumes.h"
#include "../../engine/engine.h"
#include "../objects/contact_event.h"
#include "../objects/flash_light.h"
#include "../../level/level.h"
#include "../../level/model.h"

// AEPawn::DropAttachedItems (0x281950) -- lets everything fall that hangs on a bone. The script names it.
void AEPawn::DropAttachedItems(UBOOL bDropCase)
{
    static FName CellBone(L"CellBone", FNAME_Intrinsic);
    static FName BugDetectorBone(L"BugDetectorBone", FNAME_Intrinsic);
    static FName FlashlightTag(L"Tag_Flashlight_NPC", FNAME_Intrinsic);
    static FName ScrewdriverTag(L"Tag_Screwdriver_NPC", FNAME_Intrinsic);
    static FName DrillTag(L"Tag_Drill_NPC", FNAME_Intrinsic);
    static FName BlowTorchTag(L"Tag_BlowTorch_NPC", FNAME_Intrinsic);
    static FName Mallette(L"Mallette", FNAME_Intrinsic);
    static FName TazerRBone(L"TazerRBone", FNAME_Intrinsic);
    static FName TazerLBone(L"TazerLBone", FNAME_Intrinsic);
    for (INT i = 0; i < Attached.Num(); i++) {
        AActor *Item = Attached(i);
        if (Item && Item->bIsGamePlayObject && Item->bAttachViaSkel) {
            if (Item->AttachmentBone == TazerLBone || Item->AttachmentBone == TazerRBone ||
                Item->AttachmentBone == CellBone || Item->AttachmentBone == BugDetectorBone ||
                Item->AttachmentBone == FlashlightTag || Item->AttachmentBone == ScrewdriverTag ||
                Item->AttachmentBone == DrillTag || Item->AttachmentBone == BlowTorchTag ||
                (Item->AttachmentBone == Mallette && bDropCase) || Item->AttachmentBone == NAME_None) {
                if (!Item->IsA(AEWeapon::StaticClass())) {
                    DetachFromBone(Item);
                    ((AEGameplayObjectTakeHit *)Item)->eventTakeHit();
                    i--;
                }
            }
        }
    }
}

// AEPawn::HasRootAnimation (0x282f50) -- whether the animation of channel 0 moves the pawn. The name is invented.
UBOOL AEPawn::HasRootAnimation()
{
    if (!bIsPlayerPawn) {
        return 1;
    }
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(Mesh->MeshGetInstance(this));
        if (Instance && !Instance->IsAnimTweening(0)) {
            FName Sequence = Instance->GetActiveAnimSequence(0);
            UMeshAnimation *AnimSet = Instance->FindAnimSet(Sequence);
            if (AnimSet) {
                FAnimSequence *Anim = AnimSet->GetAnimSequence(Sequence);
                if (Anim && (Anim->Flags & 1)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

// AEPawn::GetPelvinSpineOrigin (0x287070) -- where two bones of the trunk are. The name is that of the script.
void AEPawn::GetPelvinSpineOrigin(FVector &Pelvis, FVector &Spine)
{
    Mesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    FVector Place = Instance->GetBonePosition(((USkeletalMesh *)Mesh)->PelvisBone, 0);
    Pelvis = Place;
    FVector Upper = Instance->GetBonePosition(((USkeletalMesh *)Mesh)->AimBone2, 0);
    Spine = Upper;
}

// IsSplitOnline -- whether a level runs an online game for several players.
static inline UBOOL IsSplitOnline(const ULevel *Level) { return Level->Engine->bMultiplayer && Level->Engine->bOnline; }

// AEPawn::ShowFlashlight (0x287640) -- shows or hides the flashlight. The first time it is made.
void AEPawn::ShowFlashlight(UBOOL bShow)
{
    if (!Flashlight && bShow && !IsSplitOnline(XLevel)) {
        Flashlight = Cast<AEFlashLight>(XLevel->SpawnActor(AEFlashLightClass::StaticClass(), NAME_None, Location,
                                                           Rotation, 0, 0, 0, this, 0));
        static FName FlashLightName(L"FlashLight", FNAME_Intrinsic);
        AttachToBone(Flashlight, FlashLightName);
        if (bIsNPCPawn) {
            ((AEAIController *)Controller)->bFlashlight = 1;
        }
    }
    if (Flashlight) {
        if (bShow) {
            Flashlight->bHidden = 0;
        } else {
            Flashlight->bHidden = 1;
        }
    }
}
