// versus_sbase_torch_tick.h -- the mesh classes the torch of SBase asks for its holder's bones
#ifndef VERSUS_SBASE_TORCH_TICK_H
#define VERSUS_SBASE_TORCH_TICK_H

#include "versus_sbase_devices_layout.h"

class UMesh : public UObject {
public:
    UMeshInstance *MeshGetInstance(const AActor *InOwner);
};

class UMeshInstance : public UObject {
};

class USkeletalMeshInstance : public UMeshInstance {
public:
    INT FindBone(FName BoneName);       // name invented
    FCoords GetBoneCoords(DWORD Bone, UBOOL bRequireMesh);
};

#endif
