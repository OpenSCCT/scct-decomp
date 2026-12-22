// versus_actor_light_collection_link.cpp -- link context for versus_actor_light_collection.cpp: the
// direct callees under the class names of versus_level_render_layout.h, for their register
// conventions. Nothing here is counted.
#include "versus_level_render_layout.h"

// 0x86200 (versus_level_draw.cpp)
AActor *AActor::GetLightingActor()
{
    return bUseLightingFromBase && Base ? Base->GetLightingActor() : this;
}

// 0x117ca0 (versus_vd5_item_0370.cpp)
__declspec(noinline) UBOOL FViewFrustum::SphereCheck(const FSphere &S) const
{
    FLOAT NegRadius = -S.W;
    for (INT i = 0; i < 6; i++)
        if (Planes[i].PlaneDot(S) <= NegRadius)
            return 0;
    return 1;
}

// 0x137310 (versus_vd8_item_0064.cpp)
UBOOL CanActorReceiveLight(AActor *Actor, AActor *LightActor)
{
    if (!LightActor->bDynamicLight && Actor->bIgnoreEchelonLighting)
        return 0;
    if (LightActor->bDynamicLight && Actor->bIgnoreDynamicEchelonLighting)
        return 0;
    for (INT i = 0; i < Actor->IgnoredEchelonLights.Num(); i++)
        if (Actor->IgnoredEchelonLights(i) == LightActor)
            return 0;
    return Actor->GlassEffect == 0;
}

// 0x9e4d0 (versus_vd4_item_0360.cpp)
__declspec(noinline) void *operator new(unsigned int Size, FMemStack &Mem, INT Count, INT Align)
{
    return Mem.PushBytes(Size * Count, Align);
}

// 0x137460 (versus_vd8_item_0065.cpp)
__declspec(noinline) UBOOL FSpotShadowLight::IsInViewFrustum(
    FLevelRenderState *Context, const FViewFrustum &ViewVolume)
{
    if (Context->SceneNode->Viewport->Precaching)
        return 1;
    if (bFrustumTested)
        return bInFrustum;
    bInFrustum = Frustum.Intersects(ViewVolume);
    bFrustumTested = 1;
    return bInFrustum;
}

UBOOL CheckFaceOverlap(const FVector *A, const FVector *B, const FVector *C, const FVector *D,
    const FVector *E);
extern FVector *GFaceTable;
// FAKEMATCH: the original is the volume intersection test, 0x51870
__declspec(noinline) UBOOL FViewFrustum::Intersects(const FViewFrustum &Other) const
{
    FVector *T = GFaceTable;
    if (CheckFaceOverlap(&Other.Vertices[0], &Other.Vertices[1], &Other.Vertices[2], &T[0], &T[1]))
        return 1;
    if (CheckFaceOverlap(&Other.Vertices[3], &Other.Vertices[4], &Other.Vertices[5], &T[2], &T[3]))
        return 1;
    if (CheckFaceOverlap(&Vertices[0], &Other.Vertices[6], &Other.Vertices[7], &T[4], &T[5]))
        return 1;
    return Bounds.X > Other.Bounds.X;
}
