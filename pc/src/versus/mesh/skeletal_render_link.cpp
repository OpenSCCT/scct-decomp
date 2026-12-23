// skeletal_render_link.cpp -- helpers of the skeletal mesh renderer, linked in as context
//
// Never a unit of its own. Link-time code generation passes these functions their arguments in
// registers. The bodies are as large as their register use requires; noinline stands for the
// callers this link does not have.
#define VERSUS_MATRIX_TRANSFORM_VECTOR_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_CALLED   // retail calls the copy out of line
#include "../math/core_math.h"

#include "skeletal_render_types.h"
#include "../engine/engine_globals.h"

// FAKEMATCH: the original is FSceneNode::Project, 0x112d60
__declspec(noinline) FPlane FSceneNode::Project(const FVector &Point)
{
    const FMatrix &WorldToScreen = *(const FMatrix *)((const BYTE *)this + 0x114);
    FPlane Result = WorldToScreen.TransformFPlane(FPlane(Point, 1.f));
    FLOAT RHW = 1.f / Result.W;
    return FPlane(Result.X * RHW, Result.Y * RHW, Result.Z * RHW, Result.W);
}

// FAKEMATCH: the original is FMatrix::TransformFVector, 0x4ff40
__declspec(noinline) FVector FMatrix::TransformFVector(const FVector &V) const
{
    return TransformFPlane(FPlane(V.X, V.Y, V.Z, 1.f));
}

__declspec(noinline)
#include "../math/matrix_product.inl"

void FRenderInterface::EnableLighting(UBOOL Dynamic, UBOOL Static, UBOOL Unused, UBOOL Modulate,
                                      UBOOL LightingOnly, FSphere LightSphere)
{
    Target->EnableLighting(this, Dynamic, Static, Modulate, LightingOnly, LightSphere);
}

class URenderDevice : public UObject {
public:
    BYTE unk_28[0x58 - 0x28];
    UBOOL unk_58;
};
class UClient;
class UEngine : public UObject {
public:
    BYTE unk_28[8];
    UClient *Client;
    void *Audio;
    URenderDevice *GRenDev;
};
class UClient : public UObject {
public:
    UEngine *Engine;
    BYTE unk_2c[0x4c - 0x2c];
    UBOOL Decals;
    UBOOL unk_50;
    UBOOL Projectors;
};
#include "../render/projector_render_info.inl"

// The program exports IsA, so its callers keep the declared convention.
UBOOL (UObject::*GIsAExport)(UClass *) const = &UObject::IsKindOfClass;

// FAKEMATCH: the original is AActor::GetLightingActor, 0x86200
inline AActor *AActor::GetLightingActor()
{
    return bUseLightingFromBase && Base ? Base->GetLightingActor() : this;
}
AActor *(AActor::*GLightExport)() = &AActor::GetLightingActor;
