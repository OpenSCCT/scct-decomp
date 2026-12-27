// actor_scene_node_render.cpp -- draws one actor through its own scene node

#include "actor_scene_node_render.h"
#include "../core/memory_allocator.h"

enum { MAX_CANDIDATE_LIGHTS = 256 };

// FActorSceneNode::Render
void FActorSceneNode::Render(FRenderInterface *RI, UBOOL Nested)
{
    FMemMark Mark(GSceneMem);
    RI->PushState();

    INT RendMap = Viewport->Actor->RendMap;
    if (RendMap == REN_25) {
        Viewport->Actor->RendMap = REN_DynLight;
        RI->SetRenderPass(0);
    } else if (RendMap == REN_EMF) {
        RI->SetRenderPass(13);
    } else {
        RI->SetRenderPass(0);
    }

    if (Viewport->Actor->UseFixedVisibility)
        RI->SetTransform(TT_WorldToCamera, Viewport->Actor->RenderWorldToCamera);
    else
        RI->SetTransform(TT_WorldToCamera, WorldToCamera);
    RI->SetTransform(TT_CameraToScreen, CameraToScreen);

    FDynamicActor *DynamicActor = Actor->GetActorRenderData();

    // The static lights of the leaves that the actor stands in.
    FDynamicLightList *LightList = 0;
    if (Viewport->IsLit() && RendMap != REN_EMF) {
        INT NumLights = 0;
        FDynamicLight *Lights[MAX_CANDIDATE_LIGHTS];
        for (INT i = 0; i < Actor->Leaves.Num(); i++) {
            FLeafLights &LeafLights = Model->LeafLights(Actor->Leaves(i));
            if (LeafLights.iStaticLights == INDEX_NONE || NumLights >= MAX_CANDIDATE_LIGHTS)
                continue;
            for (INT j = LeafLights.iStaticLights; Model->StaticLights(j); j++) {
                AActor *LightActor = Model->StaticLights(j);
                FDynamicLight *Light = LightActor->GetLightRenderData();
                if (LightActor->bAffectOwnZoneOnly &&
                    LightActor->Region.ZoneNumber != Actor->Region.ZoneNumber)
                    continue;
                if (Actor->DrawType == DT_StaticMesh && Actor->bStatic && !Actor->bLightChanged &&
                    !Light->Dynamic && !Light->Changed)
                    continue;
                if (!LightActor->LightType || LightActor->LightBrightness == 0.f)
                    continue;
                if (LightActor->LightEffect == LE_ESpotShadow) {
                    FSpotShadowLight *SpotLight = (FSpotShadowLight *)Light;
                    if (!SpotLight->Frustum.SphereCheck(DynamicActor->BoundingSphere))
                        continue;
                } else {
                    if (Light->Actor->bSpecialLit != Actor->bSpecialLit)
                        continue;
                    DOUBLE DistanceSquared =
                        (Light->Position - DynamicActor->BoundingSphere).SizeSquared();
                    if (LightActor->LightEffect != LE_Sunlight &&
                        DistanceSquared > Square(DynamicActor->BoundingSphere.W + Light->Radius))
                        continue;
                }
                UBOOL bFound = 0;
                for (INT k = 0; k < NumLights; k++)
                    if (Lights[k] == Light) {
                        bFound = 1;
                        break;
                    }
                if (bFound)
                    continue;
                Lights[NumLights++] = Light;
                if (NumLights >= MAX_CANDIDATE_LIGHTS)
                    break;
            }
        }
        LightList = SelectActorLights(this, DynamicActor, DynamicActor->BoundingSphere, Lights,
                                      NumLights);
    }

    TList<FProjectorRenderInfo *> *Projectors = 0;
    if (Actor->bAcceptsProjectors && RendMap != REN_EMF) {
        for (INT i = 0; i < Level->StaticProjectors.Num(); i++) {
            FProjectorRenderInfo *Info = Level->StaticProjectors(i);
            if (!Info->Render(Level->GetLevelInfo()->TimeSeconds)) {
                Level->StaticProjectors(i--) =
                    Level->StaticProjectors(Level->StaticProjectors.Num() - 1);
                Level->StaticProjectors.Remove(Level->StaticProjectors.Num() - 1);
            } else if (ShouldDrawProjector(Info->Projector)) {
                if (!Info->Projector->bProjectActor && Actor->Mesh)
                    continue;
                if (!Info->Projector->bProjectStaticMesh && Actor->StaticMesh)
                    continue;
                const FBox &Box = DynamicActor->BoundingBox;
                FVector Center = Box.GetCenter();
                FVector Extent = Box.GetExtent();
                if (Info->BoxCheck(Center, Extent))
                    Projectors = new (GSceneMem) TList<FProjectorRenderInfo *>(Info, Projectors);
            }
        }
    }

    DynamicActor->Render(this, LightList, Projectors, RI, 0, 0);
    Viewport->Actor->RendMap = RendMap;
    RI->SetRenderPass(0);
    RI->PopState();
    Mark.Pop();
}

// Scaffolding for the link, not part of the unit. The function is reached through the virtual
// function table only, as in the executable.
void Escape(void *);
void Driver_RenderActorScene()
{
    Escape(&GSceneMem);
    Escape(&FMemStack::UnusedChunks);
    FActorSceneNode SceneNode;
    Escape(&SceneNode);
}

INT Sink(INT A, INT B, INT C, INT D);

template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

#pragma auto_inline(off)

// FMemStack::AllocateNewChunk
BYTE *FMemStack::AllocateNewChunk(INT MinSize)
{
    FTaggedMemory *Chunk = 0;
    for (FTaggedMemory **Link = &UnusedChunks; *Link; Link = &(*Link)->Next) {
        if ((*Link)->DataSize >= MinSize) {
            Chunk = *Link;
            *Link = (*Link)->Next;
            break;
        }
    }
    if (!Chunk) {
        INT DataSize = Max(MinSize, DefaultChunkSize - (INT)sizeof(FTaggedMemory));
        Chunk = (FTaggedMemory *)GMalloc->Malloc(DataSize + sizeof(FTaggedMemory), L"MemChunk");
        Chunk->DataSize = DataSize;
    }
    Chunk->Next = TopChunk;
    TopChunk = Chunk;
    Top = Chunk->Data;
    End = Top + Chunk->DataSize;
    return Top;
}

// FMemStack::FreeChunks
void FMemStack::FreeChunks(FTaggedMemory *NewTopChunk)
{
    while (TopChunk != NewTopChunk) {
        FTaggedMemory *RemoveChunk = TopChunk;
        TopChunk = TopChunk->Next;
        RemoveChunk->Next = UnusedChunks;
        UnusedChunks = RemoveChunk;
    }
    if (TopChunk) {
        Top = TopChunk->Data;
        End = Top + TopChunk->DataSize;
    } else {
        Top = 0;
        End = 0;
    }
}

// FViewFrustum::SphereCheck
UBOOL FViewFrustum::SphereCheck(const FSphere &Sphere) const
{
    FLOAT NegRadius = -Sphere.W;
    for (INT i = 0; i < 6; i++)
        if (Planes[i].PlaneDot(Sphere) <= NegRadius)
            return 0;
    return 1;
}

// operator new
inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}
// operator delete
inline void operator delete(void *Memory, const TCHAR *)
{
    GMalloc->Free(Memory);
}

// The render record as its constructor writes it.
class FDynamicActorRecord {
public:
    AActor *Actor;
    INT Revision;
    INT unk_08;
    INT VisibilityTag;
    BYTE unk_10[0x90 - 0x10];
    FVector BoxMin, BoxMax;
    BYTE unk_a8[0xc0 - 0xa8];
    INT unk_c0, unk_c4, unk_c8;
    FVector unk_cc, unk_d8;
    INT unk_e4, unk_e8, unk_ec, unk_f0, unk_f4;

    FDynamicActorRecord(AActor *InActor);
};

extern FVector *GRecordVectorA;
extern FVector *GRecordVectorB;

// FAKEMATCH: the original is FDynamicActor::FDynamicActor, 0x114ad0
FDynamicActorRecord::FDynamicActorRecord(AActor *InActor)
{
    Actor = InActor;
    Revision = -1;
    VisibilityTag = 0;
    BoxMin = *GRecordVectorA;
    BoxMax = *GRecordVectorB;
    unk_c0 = 0;
    unk_c4 = 0;
    unk_cc = *GRecordVectorA;
    unk_d8 = *GRecordVectorB;
    unk_e8 = 0;
    unk_ec = 0;
    unk_f0 = 0;
    unk_f4 = 0;
}

// FAKEMATCH: the original is the rebuild of a stale render record, 0x90e60
void RebuildDynamicActor(AActor *Actor)
{
    INT Local[20];
    if (Actor->RenderRevision & 0x8000)
        return;
    INT A = Sink(1, 2, 3, (INT)Actor->ActorRenderData);
    INT B = Sink(A, 2, 3, (INT)Local);
    INT C = Sink(A, B, 3, (INT)Local);
    INT D = Sink(A, B, C, (INT)Local);
    Sink(A, B, C, D);
    Sink(A, B, D, (INT)Local);
    Actor->ActorRenderData->Revision = Actor->RenderRevision + A + B + C + D;
}

// AActor::GetActorRenderData
FDynamicActor *AActor::GetActorRenderData()
{
    if (!ActorRenderData)
        ActorRenderData = (FDynamicActor *)new(L"new") FDynamicActorRecord(this);
    if (ActorRenderData->Revision != RenderRevision)
        RebuildDynamicActor(this);
    return ActorRenderData;
}

#pragma auto_inline(on)
