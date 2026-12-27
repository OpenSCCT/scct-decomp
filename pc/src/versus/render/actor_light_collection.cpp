// actor_light_collection.cpp -- gathers what an actor is lit by for one view: the static and
// dynamic lights of its leaves, the spot shadow lights and heat sources that reach it and the
// projectors that cover it. The result says whether the actor needs a lit draw of its own. The
// function name is invented.

#include "level_render_layout.h"

enum { DEFAULT_ALIGNMENT = 8 };
enum { MAX_CANDIDATE_LIGHTS = 256 };
enum { RM_HeatView = 0x24, RM_EMFView = 0x26 };

UBOOL CanActorReceiveLight(AActor *Actor, AActor *LightActor);
FDynamicLightList *SelectActorLights(FLevelSceneNode *SceneNode, FDynamicActor *DynamicActor,
    FSphere BoundingSphere, FDynamicLight **Lights, INT NumLights);

// FAKEMATCH: the original is an assignment of planes. Retail copies the four parts through the
// floating-point registers here and with integer moves everywhere else.
inline FPlane &AssignParts(FPlane &To, const FPlane &From)
{
    To.X = From.X;
    To.Y = From.Y;
    To.Z = From.Z;
    To.W = From.W;
    return To;
}

// CollectActorLights
UBOOL CollectActorLights(
    FLevelRenderState *Context, FDynamicActor *DynamicActor, const FViewFrustum &ViewVolume)
{
    AActor *Actor = DynamicActor->Actor;
    bool bHeatView = Context->SceneNode->Viewport->Actor->RendMap == RM_HeatView;
    UBOOL Result = DynamicActor->bTranslucent;
    DynamicActor->Lights = 0;
    DynamicActor->Projectors = 0;
    DynamicActor->EchelonLights = 0;
    DynamicActor->HeatLights = 0;

    // The bounds follow the root bone of an animated mesh.
    FSphere Sphere = DynamicActor->BoundingSphere;
    if (Actor->DrawType == DT_Mesh && Actor->Mesh &&
        Actor->Mesh->IsA(&USkeletalMesh::PrivateStaticClass)) {
        USkeletalMeshInstance *Instance =
            (USkeletalMeshInstance *)Actor->Mesh->MeshGetInstance(Actor);
        FVector Offset = Instance->GetBoneCoords(0, 0).Origin - Actor->Location;
        AssignParts(Sphere, FSphere(Sphere += Offset, Sphere.W));
    }

    if (Context->SceneNode->Viewport->Actor->RendMap == RM_EMFView) {
        if (Actor->DrawType != DT_StaticMesh || !Actor->bStatic || Actor->Projectors.Num() ||
            !Actor->StaticMesh || Actor->StaticMesh->unk_148 ||
                !Context->Level->Engine->unk_a4_b1 ||
            !Actor->bEMFIsOn || Actor->EMFIntensity != 0.f)
            Result = 0;
    } else {
        if (bHeatView || !Actor->GetLightingActor()->bUnlit) {
            INT NumLights = 0;
            FDynamicLight *Lights[MAX_CANDIDATE_LIGHTS];
            // A static mesh that is lit in advance needs no static lights.
            INT FirstPass = Actor->DrawType == DT_StaticMesh &&
                ((Actor->bStatic && !Actor->bLightChanged) ||
                    (Actor->IsKindOfClass(&AMover::PrivateStaticClass) &&
                        !((AMover *)Actor)->bDynamicLightMover)) ? 1 : 0;
            for (INT i = 0; i < Actor->Leaves.Num(); i++) {
                INT Leaf = Actor->Leaves(i);
                FLeafLights &LeafLights = Context->Model->LeafLights(Leaf);
                AActor **StaticLights = LeafLights.iStaticLights != INDEX_NONE ?
                    &Context->Model->StaticLights(LeafLights.iStaticLights) : 0;
                FDynamicLight **DynamicLights = Context->LeafLights[Leaf];
                for (INT Pass = FirstPass; Pass < 2; Pass++) {
                    if (NumLights >= MAX_CANDIDATE_LIGHTS)
                        continue;
                    if (Pass == 0 && LeafLights.iStaticLights == INDEX_NONE)
                        continue;
                    if (Pass == 1 && (!DynamicLights || !Actor->bUseDynamicLights))
                        continue;
                    while (1) {
                        AActor *LightActor;
                        FDynamicLight *Light;
                        if (Pass == 0) {
                            LightActor = *StaticLights++;
                            if (!LightActor)
                                break;
                            Light = LightActor->GetLightRenderData();
                        } else {
                            Light = *DynamicLights++;
                            if (!Light)
                                break;
                            LightActor = Light->Actor;
                        }
                        if (!Light)
                            continue;
                        Result = 1;
                        if (LightActor->bAffectOwnZoneOnly &&
                            LightActor->Region.ZoneNumber != Actor->Region.ZoneNumber)
                            continue;
                        if (!LightActor->LightType)
                            continue;
                        if (bHeatView && LightActor->HeatRadius != 0.f &&
                            LightActor->HeatIntensity != 0.f) {
                            if ((Light->Position - DynamicActor->BoundingSphere).SizeSquared() >
                                Square(DynamicActor->BoundingSphere.W + LightActor->HeatRadius))
                                continue;
                            FDynamicLightList *Node;
                            for (Node = DynamicActor->HeatLights; Node; Node = Node->Next)
                                if (Node->Light == Light)
                                    break;
                            if (!Node)
                                DynamicActor->HeatLights =
                                    new (GSceneMem) FDynamicLightList(Light,
                                        DynamicActor->HeatLights);
                        }
                        if (LightActor->LightEffect == LE_ESpotShadow) {
                            FSpotShadowLight *SpotLight = (FSpotShadowLight *)Light;
                            if (LightActor->LightBrightness == 0.f)
                                continue;
                            if (!CanActorReceiveLight(Actor, LightActor))
                                continue;
                            if (!SpotLight->IsInViewFrustum(Context, ViewVolume))
                                continue;
                            if (!SpotLight->Frustum.SphereCheck(DynamicActor->BoundingSphere))
                                continue;
                            FDynamicLightList *Node;
                            for (Node = DynamicActor->EchelonLights; Node; Node = Node->Next)
                                if (Node->Light == Light)
                                    break;
                            if (!Node)
                                DynamicActor->EchelonLights =
                                    new (GSceneMem, 1,
                                        DEFAULT_ALIGNMENT) FDynamicLightList(Light,
                                        DynamicActor->EchelonLights);
                        } else {
                            if (Actor->bSpecialLit != LightActor->bSpecialLit)
                                continue;
                            UBOOL bIgnored = 0;
                            for (INT j = 0; j < Actor->IgnoredEchelonLights.Num(); j++)
                                if (Actor->IgnoredEchelonLights(j) == LightActor)
                                    bIgnored = 1;
                            if (bIgnored)
                                continue;
                            FVector Delta = Light->Position - Sphere;
                            FLOAT DistanceSquared = Delta | Delta;
                            if (LightActor->LightEffect != LE_Sunlight &&
                                DistanceSquared > Square(Sphere.W + Light->Radius))
                                continue;
                            UBOOL bFound = 0;
                            for (INT k = 0; k < NumLights; k++)
                                if (Lights[k] == Light) {
                                    bFound = 1;
                                    break;
                                }
                            if (bFound)
                                continue;
                            Lights[NumLights++] = Light;
                        }
                        if (NumLights >= MAX_CANDIDATE_LIGHTS)
                            break;
                    }
                }

                if (!bHeatView && Actor->bAcceptsProjectors) {
                    for (FProjectorRenderInfo **Projectors = Context->LeafProjectors[Leaf];
                         Projectors && *Projectors; Projectors++) {
                        FProjectorRenderInfo *Projector = *Projectors;
                        Result = 1;
                        if (!Projector->Projector->bProjectActor && Actor->Mesh)
                            continue;
                        if (!Projector->Projector->bProjectStaticMesh && Actor->StaticMesh)
                            continue;
                        TList<FProjectorRenderInfo *> *Node;
                        for (Node = DynamicActor->Projectors; Node; Node = Node->Next)
                            if (Node->Element == Projector)
                                break;
                        if (Node)
                            continue;
                        const FBox &Box = DynamicActor->BoundingBox;
                        FVector Center = (Box.Min + Box.Max) * 0.5f;
                        FVector Extent = (Box.Max - Box.Min) * 0.5f;
                        if (Projector->BoxCheck(Center, Extent))
                            DynamicActor->Projectors = new (GSceneMem)
                                TList<FProjectorRenderInfo *>(Projector, DynamicActor->Projectors);
                    }
                }
            }
            if (NumLights)
                DynamicActor->Lights =
                    SelectActorLights(Context->SceneNode, DynamicActor, Sphere, Lights, NumLights);
        }

        if (Actor->DrawType != DT_StaticMesh || !Actor->bStatic || Actor->Projectors.Num() ||
            !Actor->StaticMesh || Actor->StaticMesh->unk_148 || DynamicActor->Projectors ||
            DynamicActor->Lights || DynamicActor->HeatLights ||
                !Context->Level->Engine->unk_a4_b1 ||
            (bHeatView && Actor->HeatOpacity != 0.f))
            Result = 0;
    }
    return Result;
}

// Scaffolding for the link, not counted: two callers.
void Escape(void *);
void Driver_CollectActorLights(
    FLevelRenderState *Context, FDynamicActor *DynamicActor, const FViewFrustum &ViewVolume)
{
    if (CollectActorLights(Context, DynamicActor, ViewVolume))
        Escape(Context);
    if (CollectActorLights(Context, DynamicActor + 1, ViewVolume))
        Escape(DynamicActor);
}

// The link reads the functions below as context. Other sources record them.

// as in render/level_draw.cpp
AActor *AActor::GetLightingActor()
{
    return bUseLightingFromBase && Base ? Base->GetLightingActor() : this;
}

// as in render/view_frustum_sphere_check.cpp
__declspec(noinline) UBOOL FViewFrustum::SphereCheck(const FSphere &S) const
{
    FLOAT NegRadius = -S.W;
    for (INT i = 0; i < 6; i++)
        if (Planes[i].PlaneDot(S) <= NegRadius)
            return 0;
    return 1;
}

// as in render/actor_lighting_update_light_fade.cpp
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

// as in math/perlin_noise.cpp
__declspec(noinline) void *operator new(unsigned int Size, FMemStack &Mem, INT Count, INT Align)
{
    return Mem.PushBytes(Size * Count, Align);
}

// as in render/spot_shadow_is_in_view_frustum.cpp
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
