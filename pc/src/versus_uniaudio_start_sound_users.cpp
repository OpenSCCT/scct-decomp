// versus_uniaudio_start_sound_users.cpp -- callers of the functions StartSound is linked with
//
// Scaffolding for the link, not part of a unit: an object compiled without /GL calls these
// functions, as others do in the executable, so the link keeps their declared conventions.
#define VERSUS_VECTOR_SIZE_CALLED   // retail calls the copy out of line
#include "versus_uniaudio_start_scene.h"

UBOOL CallIsA(UObject *Object, UClass *Class) { return Object->IsA(Class); }

FLOAT CallSize(FVector *V) { return V->Size(); }

void TransformPlane(const FMatrix *Matrix, FPlane *Plane)
{
    *Plane = Matrix->TransformFPlane(*Plane);
}

void CopyBoneCoords(USkeletalMeshInstance *Instance, FCoords *Coords)
{
    *Coords = Instance->GetBoneCoords(0, 0);
}
