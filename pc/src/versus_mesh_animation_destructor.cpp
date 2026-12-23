#include "versus_build.h"
#include "versus_mesh_animation.h"
#include "versus_memory_operators.h"

UMeshAnimation::~UMeshAnimation()
{
    ConditionalDestroy();
}
