// ground_under_foot.cpp -- what AEPawn stands on

#include "audio_views.h"
#include "../ai/ai_controller_move_views.h"
#include "echelon_pawn_views.h"
#include "ai_pawn.h"
#include "../../actor/info_points.h"
#include "../../actor/level_infos.h"
#include "../../actor/volumes.h"
#include "../../engine/engine.h"
#include "../../engine/editor_globals.h"
#include "../../engine/game_info_class.h"
#include "../../level/level.h"
#include "../../level/model.h"
#include "../../level/primitive.h"
#include "../../materials/material.h"
#include "../../math/app_math.h"
#include "../../mesh/skeletal_mesh.h"
#include "../../object/class.h"
#include "../../particles/emitter.h"
#include "../../script/script_params.h"
#include "../../sound/audio_subsystem.h"
#include "../../sound/sound.h"
#include "../mission/echelon_game_info.h"
#include "../mission/echelon_level_info.h"
#include "../objects/flash_light.h"
#include "../objects/gameplay_object.h"
#include "../objects/weapon.h"
#include "../player/echelon_player_controller.h"
#include "../ai/ai_manager.h"
#include "../ai/goal.h"
#include "../ai/pattern.h"
#include "mesh_step_views.h"
#include "pawn_helper_views.h"
#include "../ai/emotion.h"
#include "../mission/inventory.h"

// AEPawn::TraceUnderFoot (0x280ad0) -- looks for the ground below a foot, or for the wall beside it. Invented name.
AActor *AEPawn::TraceUnderFoot(const INT &Foot, FVector &HitLocation, FVector &HitNormal, UMaterial **Material,
                               UPrimitive **Primitive)
{
    if (!Mesh || !Mesh->IsA(USkeletalMesh::StaticClass())) {
        return 0;
    }
    Mesh->MeshGetInstance(this);
    FVector Place = ((USkeletalMeshInstance *)MeshInstance)->GetBonePosition(
        Foot == 2 ? ((FSkeletalMeshFeet *)Mesh)->RightFoot : ((FSkeletalMeshFeet *)Mesh)->LeftFoot, 0);
    static FName Pipe(L"s_Pipe", FNAME_Intrinsic);
    static FName Rappelling(L"s_Rappelling", FNAME_Intrinsic);
    static FName DualRappelling(L"s_DualRappelling", FNAME_Intrinsic);
    AController *Mind;
    UBOOL bWall = bIsPlayerPawn && (Mind = Controller) != 0 && (Mind->IsInState(Pipe) || Mind->IsInState(Rappelling) || Mind->IsInState(DualRappelling));
    return TraceCheck(HitLocation, HitNormal, Place - (bWall ? FVector(100, 0, 0) : FVector(0, 0, 100)), Place + (bWall ? FVector(10, 0, 0) : FVector(0, 0, 25)), GDefaultVector, Material, 3, 0, Primitive, 0);

}

// AEPawn::GetSurfaceUnderFoot (0x280d30) -- what the foot stands on. Named after the script's function.
INT AEPawn::GetSurfaceUnderFoot(UMaterial **Material, AActor **Actor, FVector *Location, FVector *Normal)
{
    UMaterial *HitMaterial = 0;
    UPrimitive *HitPrimitive = 0;
    FVector HitNormal;
    FVector HitLocation;
    AActor *Hit = TraceUnderFoot(CurrentFoot ? 2 : 1, HitLocation, HitNormal, &HitMaterial, &HitPrimitive);
    if (HitMaterial && HitPrimitive) {
        LastMaterial = HitMaterial->SurfaceType;
    } else if (Hit && (Hit->bIsVolume || Hit->bIsCollisionMesh)) {
        LastMaterial = Hit->SurfaceType;
    } else {
        LastMaterial = 0;
    }
    if (Material) {
        *Material = HitMaterial;
    }
    if (Actor) {
        *Actor = (AActor *)HitPrimitive;
    }
    if (Normal) {
        *Normal = HitNormal;
    }
    if (Location) {
        *Location = HitLocation;
    }
    return LastMaterial;
}
