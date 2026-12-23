#include "../build.h"
#include "mesh_animation.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

UMeshAnimation::~UMeshAnimation()
{
    ConditionalDestroy();
}
