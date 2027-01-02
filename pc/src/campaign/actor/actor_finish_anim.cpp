// actor_finish_anim.cpp -- FinishAnim: a state function waits for the end of an animation
//
// The names of the functions are those of Versus.
#include "../mesh/skeletal_mesh.h"
#include "../object/class.h"
#include "../script/script_frame.h"
#include "actor_ticks.h"
#include "latent_actions.h"
#include "mesh_instance_slots.h"
#include "pawns.h"

// AActor::FinishAnim: lets the looping animation end and waits for it. The channel is in LatentFloat.
void AActor::VirtualSlot71()
{
    if (Mesh) {
        Mesh->MeshGetInstance(this);
        if (((UMeshInstanceSlots *)MeshInstance)->IsAnimLooping((INT)LatentFloat))
            ((UMeshInstanceSlots *)MeshInstance)->AnimStopLooping((INT)LatentFloat);
        if (IsAnimating((INT)LatentFloat)
            && !((UMeshInstanceSlots *)MeshInstance)->IsAnimPastLastFrame((INT)LatentFloat))
            StateFrame->LatentAction = LATENT_FinishAnim;
    }
}

// AController::FinishAnim: the same for the pawn of the controller
void AController::VirtualSlot71()
{
    if (Pawn && Pawn->Mesh) {
        Pawn->Mesh->MeshGetInstance(Pawn);
        if (((UMeshInstanceSlots *)Pawn->MeshInstance)->IsAnimLooping((INT)LatentFloat))
            ((UMeshInstanceSlots *)Pawn->MeshInstance)->AnimStopLooping((INT)LatentFloat);
        if (Pawn->IsAnimating((INT)LatentFloat)
            && !((UMeshInstanceSlots *)Pawn->MeshInstance)->IsAnimPastLastFrame((INT)LatentFloat))
            StateFrame->LatentAction = LATENT_FinishAnim;
    }
}
