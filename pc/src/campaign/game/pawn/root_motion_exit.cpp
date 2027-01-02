// root_motion_exit.cpp -- how AEPawn leaves an animation that moves its root

#include "audio_views.h"
#include "../ai/ai_controller_move_views.h"
#include "echelon_pawn_views.h"
#include "../mission/inventory.h"
#include "../objects/weapon.h"
#include "mesh_step_views.h"
#include "out_of_line_views.h"
#include "../../math/app_math.h"
#include "pawn_helper_views.h"
#include "../../mesh/skeletal_mesh.h"
#include "../../actor/volumes.h"
#include "../../engine/engine.h"
#include "../objects/contact_event.h"
#include "../objects/flash_light.h"
#include "../../level/level.h"
#include "../../level/model.h"
#include "../../math/app_math.h"
#include "../../math/coords_rotator_inline.h"
#include "../ai/emotion.h"
#include "../ai/pattern.h"
#include "../../script/script_params.h"
#include "../player/echelon_player_controller.h"

// AEPawn::ExitRootMotion (0x283370) -- moves the pawn to where an animation starts that moves the root, then plays it.
// Named after its native.
void AEPawn::ExitRootMotion(FName Sequence)
{
    FVector Move = GDefaultVector;
    if (Mesh && Sequence != NAME_None && Physics == PHYS_RootMotion) {
        USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(Mesh->MeshGetInstance(this));
        if (Instance) {
            UMeshAnimation *Set = Instance->FindAnimSet(Sequence);
            if (Set) {
                FMotionChunk *Movement = Set->GetMovement(Sequence);
                ((FMotionChunkUse *)Movement)->SetUser(this);
                FVector Bone = Instance->GetBonePosition(0, 0);
                FVector Offset = Location - Bone;
                FVector Root = Offset.TransformVectorBy(GMath.UnitCoords / Rotation);
                FAnalogTrackSmall &Track = Movement->AnimTracks(0);
                BYTE *Keys = Track.Data + Track.TimeBytes + Track.QuatBytes;
                FVector Start = (Movement->Flags & MOTION_FloatPositions) ? *(FVector *)Keys
                                                                          : ((FCompressedPosition *)Keys)->Unpack();                FLOAT X = Start.X;
                Start.X = Start.Y * -1.0f;
                Start.Y = X;
                Start.Z = Start.Z * -1.0f;
                Move = Start - Root;
                Move = Move.TransformVectorBy(GMath.UnitCoords * Rotation);
                PlayAnim(0, Sequence, 1.0f, 0, 1, 0, 0, 0);
                XLevel->FarMoveActor(this, Move + Location, 0, 0, 0);
                SetPhysics(BasicPhysics, 0, FVector(0, 0, 1), 0);
            }
        }
    }
}
