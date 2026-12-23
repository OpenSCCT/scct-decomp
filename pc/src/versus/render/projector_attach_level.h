// projector_attach_level.h -- how a projector finds what it falls on: the level's surfaces,
// its collision tree and the clipper of static meshes
#ifndef VERSUS_RENDER_PROJECTOR_ATTACH_LEVEL_H
#define VERSUS_RENDER_PROJECTOR_ATTACH_LEVEL_H

#include "projector_level_types.h"
#include "../core/mem_mark.h"

DWORD appCycles();                                          // 0x4000

// An array that frees its storage; the one of render/projector_level_types.h leaves that out.
class FIndexList : public TArray<INT> {
public:
    FIndexList()
    {
        Data = NULL;
        ArrayNum = 0;
        ArrayMax = 0;
    }
    ~FIndexList();                                          // 0x1ef20
};

class UModel {
public:
    INT ConvexVolumeMultiCheck(FBox &Box, FPlane *Planes, INT NumPlanes, const FVector &SplitNormal,
                               TArray<INT> &Result);        // 0x143590
};

// Name invented: puts the projector on one node of the level's surface tree (0x108640).
// FAKEMATCH: the original is a member function of UModel; the link gave it this convention.
void __stdcall AttachProjectorToNode(UModel *Model, INT NodeIndex, FProjectorRenderInfo *RenderInfo,
                                     FPlane *FrustumPlanes);

struct FCheckResult {
    FCheckResult *Next;
    AActor *Actor;
};

class FCollisionOctree {
public:
    FCheckResult *ActorEncroachmentCheck(FMemStack &Mem, AActor *Actor, FVector Location,
                                         FRotator Rotation, DWORD ExtraNodeFlags, DWORD unk_6);
};

// Cuts an actor's static mesh to the projector's frustum; the constructor does all the work.
class FStaticMeshProjectorClipper {
public:
    FStaticMeshProjectorClipper(AActor *InPrimitive, FProjectorRenderInfo *InRenderInfo);   // 0xc8700
    ~FStaticMeshProjectorClipper();                         // 0xc97b0

    BYTE unk_0[0x8];
    FIndexList Vertices;
    FIndexList ClippedVertices;
    FIndexList Indices;
    BYTE unk_2c[0x38 - 0x2c];
};

#endif // VERSUS_PROJECTOR_ATTACH_LEVEL_H
