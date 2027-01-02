// mesh_animation_load.cpp -- UMeshAnimation: what is left to do after loading
#include "skeletal_views.h"

// UMeshAnimation::PostLoad
void UMeshAnimation::PostLoad()
{
    UObject::PostLoad();
    for (INT i = 0; i < Sequences.Num(); i++)
        Sequences(i).PostLoad(Outer);
}
