// mesh_animation.cpp -- the destructor of UMeshAnimation and of the arrays it holds
#include "../build.h"
#include "mesh_animation.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

FMeshAnimSeq::~FMeshAnimSeq() {}

UMeshAnimation::~UMeshAnimation()
{
    ConditionalDestroy();
}
