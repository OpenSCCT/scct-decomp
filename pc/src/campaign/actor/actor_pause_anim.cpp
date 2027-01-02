// actor_pause_anim.cpp -- AActor: holds an animation
#include "../mesh/skeletal_mesh.h"
#include "../object/class.h"
#include "actor_anim_views.h"

// AActor::PauseAnim: holds the animation of a channel or lets it go on. The name is that of the native.
void AActorPauseAnim::PauseAnim(INT Channel, UBOOL bPause)
{
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)Mesh->MeshGetInstance(this);
        if (Instance)
            Instance->PauseAnim(Channel, bPause);
    }
}
