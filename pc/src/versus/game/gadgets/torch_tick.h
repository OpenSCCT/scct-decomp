// torch_tick.h -- the mesh classes the torch of SBase asks for its holder's bones
#ifndef VERSUS_GAME_GADGETS_TORCH_TICK_H
#define VERSUS_GAME_GADGETS_TORCH_TICK_H

#include "../objects/devices_layout.h"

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
