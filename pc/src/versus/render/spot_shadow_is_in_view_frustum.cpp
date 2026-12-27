// spot_shadow_is_in_view_frustum.cpp -- whether the view reaches the volume of a spot shadow
//
// The answer is kept for the frame. While the level is precached every light counts as seen.

#include "../build.h"
#include "../../unreal_types.h"
#include "../math/core_math.h"

class UViewport
{
public:
    BYTE unk_00[0x14c];
    INT Precaching;
};

class FSceneNode
{
public:
    BYTE unk_00[0x04];
    UViewport *Viewport;
};

struct FLevelRenderState
{
    FSceneNode *SceneNode;
};

#include "../math/core_view_frustum.h"

class FSpotShadowLight
{
public:
    BYTE unk_00[0x34];
    BITFIELD unk_34_0 : 7;
    BITFIELD bFrustumTested : 1;    // 0x80
    BITFIELD bInFrustum : 1;        // 0x100
    BYTE unk_38[0x18];
    FViewFrustum Frustum;           // +0x50

    UBOOL IsInViewFrustum(
        FLevelRenderState *State,
        const FViewFrustum &ViewFrustum);
};

// FSpotShadowLight::IsInViewFrustum
__declspec(noinline) UBOOL FSpotShadowLight::IsInViewFrustum(
    FLevelRenderState *State,
    const FViewFrustum &ViewFrustum)
{
    if (State->SceneNode->Viewport->Precaching)
        return 1;
    if (bFrustumTested)
        return bInFrustum;
    bInFrustum = Frustum.Intersects(ViewFrustum);
    bFrustumTested = 1;
    return bInFrustum;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
UBOOL CheckFaceOverlap(
    const FVector *A, const FVector *B, const FVector *C,
    const FVector *D, const FVector *E);
void SomeCall(void *P);

extern FVector *GFaceTable;
// FViewFrustum::Intersects
__declspec(noinline) UBOOL FViewFrustum::Intersects(
    const FViewFrustum &Other) const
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

void Driver_137460(
    FSpotShadowLight **Lights, INT Count,
    FLevelRenderState *Ctx, const FViewFrustum *View, INT Mode)
{
    for (INT i = 0; i < Count; i++)
    {
        FSpotShadowLight *L = Lights[i];
        SomeCall(L);
        if (Mode == 1 && L->IsInViewFrustum(Ctx, *View))
            Escape(L);
        else if (Mode == 2 && L->IsInViewFrustum(Ctx + 1, *View))
            Escape(L + 1);
        else if (Mode == 3 && L->IsInViewFrustum(Ctx, *(View + 1)))
            Escape((void *)View);
        else if (Mode == 4)
        {
            const FViewFrustum *F = &L->Frustum;
            SomeCall((void *)F);
            if (F->Intersects(*View))
                Escape((void *)F);
            SomeCall((void *)View);
        }
    }
}
