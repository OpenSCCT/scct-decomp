// mesh_placement.cpp -- where a mesh without bones lies in the world
#include "skeletal_views.h"

// UMeshInstance::MeshToWorld: slot 75. Only instances that know their actor give a real place.
FMatrix UMeshInstance::MeshToWorld(UBOOL bIgnorePivot)
{
    return FMatrix::Identity;
}
