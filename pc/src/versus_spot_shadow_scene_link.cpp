// versus_spot_shadow_scene_link.cpp -- link context for versus_spot_shadow_scene.cpp: the functions
// it calls, so that link-time code generation gives them the retail register conventions
#include "versus_spot_shadow_scene.h"

void Escape(void *);

// FMemStack::AllocateNewChunk, 0x577c0
__declspec(noinline) BYTE *FMemStack::AllocateNewChunk(INT MinSize)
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
        INT DefaultSize = DefaultChunkSize - (INT)sizeof(FTaggedMemory);
        INT DataSize = MinSize >= DefaultSize ? MinSize : DefaultSize;
        Chunk = (FTaggedMemory *)GMalloc->Malloc(DataSize + sizeof(FTaggedMemory), L"MemChunk");
        Chunk->DataSize = DataSize;
    }
    Chunk->Next = TopChunk;
    TopChunk = Chunk;
    Top = Chunk->Data;
    End = Top + Chunk->DataSize;
    return Top;
}

// FViewFrustum::SphereCheck, 0x117ca0
UBOOL FViewFrustum::SphereCheck(const FSphere &Sphere) const
{
    for (INT i = 0; i < 6; i++)
        if (Planes[i].PlaneDot(Sphere) <= -Sphere.W)
            return 0;
    return 1;
}

// FArray::Empty, 0x4550
void FArray::Empty(INT ElementSize, INT Slack)
{
    ArrayNum = 0;
    if (Slack) {
        if (ArrayMax != Slack) {
            ArrayMax = Slack;
            if (!Data)
                Data = GMalloc->Malloc(ElementSize * Slack, L"FArray::Empty");
            else
                Data = GMalloc->Realloc(Data, ElementSize * Slack, L"FArray");
        }
    } else if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

// FAKEMATCH: the original is calls from objects without link-time code generation, which hold
// FArray::Empty (0x4550) to the ordinary member convention. Taking its address does the same here.
void (FArray::*GSpotShadowLinkEmpty)(INT, INT) = &FArray::Empty;

inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}

// FAKEMATCH: the original is AActor::GetActorRenderData, 0x90c90;
// the body is still a near match
__declspec(noinline) FDynamicActor *AActor::GetActorRenderData()
{
    if (!ActorRenderData)
        ActorRenderData = new(L"new") FDynamicActor(this);
    if (ActorRenderData->Revision != RenderRevision)
        RebuildActorRenderData();
    return ActorRenderData;
}

// CanActorReceiveLight, 0x137310
__declspec(noinline) UBOOL CanActorReceiveLight(AActor *Actor, AActor *LightActor)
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

// FMatrix::Determinant, 0x4ff90
__declspec(noinline) FLOAT FMatrix::Determinant() const throw()
{
    return  M[0][0] * (
                M[1][1] * (M[2][2] * M[3][3] - M[2][3] * M[3][2]) -
                M[2][1] * (M[1][2] * M[3][3] - M[1][3] * M[3][2]) +
                M[3][1] * (M[1][2] * M[2][3] - M[1][3] * M[2][2])
                ) -
            M[1][0] * (
                M[0][1] * (M[2][2] * M[3][3] - M[2][3] * M[3][2]) -
                M[2][1] * (M[0][2] * M[3][3] - M[0][3] * M[3][2]) +
                M[3][1] * (M[0][2] * M[2][3] - M[0][3] * M[2][2])
                ) +
            M[2][0] * (
                M[0][1] * (M[1][2] * M[3][3] - M[1][3] * M[3][2]) -
                M[1][1] * (M[0][2] * M[3][3] - M[0][3] * M[3][2]) +
                M[3][1] * (M[0][2] * M[1][3] - M[0][3] * M[1][2])
                ) -
            M[3][0] * (
                M[0][1] * (M[1][2] * M[2][3] - M[1][3] * M[2][2]) -
                M[1][1] * (M[0][2] * M[2][3] - M[0][3] * M[2][2]) +
                M[2][1] * (M[0][2] * M[1][3] - M[0][3] * M[1][2])
                );
}

// FAKEMATCH: the original is the full inverse at 0x53af0; this one has its register use
__declspec(noinline) FMatrix FMatrix::Inverse() const throw()
{
    FMatrix Result;
    FLOAT Det = Determinant();
    if (Det == 0.0f)
        return GIdentityMatrix;
    FLOAT Scale = 1.0f / Det;
    for (INT i = 0; i < 4; i++)
        for (INT j = 0; j < 4; j++)
            Result.M[i][j] = Scale * M[j][i];
    return Result;
}

// FAKEMATCH: the original is the unrolled product at 0x7b110; this one has its register use
__declspec(noinline) FMatrix FMatrix::operator*(const FMatrix &Other) const throw()
{
    FMatrix Result;
    for (INT i = 0; i < 4; i++)
        for (INT j = 0; j < 4; j++)
            Result.M[i][j] = M[i][0] * Other.M[0][j] + M[i][1] * Other.M[1][j] +
                             M[i][2] * Other.M[2][j] + M[i][3] * Other.M[3][j];
    return Result;
}

// FAKEMATCH: the original is the walk down the BSP tree at 0x143370
__declspec(noinline) FPointRegion UModel::PointRegion(AZoneInfo *Zone,
                                                      const FVector &Location) const throw()
{
    FPointRegion Result;
    Result.Zone = Zone;
    Result.iLeaf = INDEX_NONE;
    Result.ZoneNumber = 0;
    if (Nodes.Num()) {
        INT iNode = 0;
        INT iPrevNode = 0;
        INT IsFront = 0;
        while (iNode != INDEX_NONE) {
            const FBspNode &Node = Nodes(iNode);
            IsFront = Node.Plane.PlaneDot(Location) >= 0.0f;
            iPrevNode = iNode;
            iNode = Node.iChild[IsFront];
        }
        Result.iLeaf = Nodes(iPrevNode).iLeaf[IsFront];
        Result.ZoneNumber = Nodes(iPrevNode).iZone[IsFront];
    }
    return Result;
}

// FAKEMATCH: the original is FLevelSceneNode::FLevelSceneNode, 0x115450;
// the body is still a near match
__declspec(noinline) FLevelSceneNode::FLevelSceneNode(UViewport *InViewport,
                                                      FRenderTarget *InRenderTarget)
    : FSceneNode(InViewport, InRenderTarget)
{
    Level = InViewport->Actor->XLevel;
    Model = Level->Model;
    ViewZone = INDEX_NONE;
    InvisibleZone = INDEX_NONE;
    ViewActor = 0;
    StencilRef = 0;
    if (!Model->Sections.Num())
        Model->BuildRenderData();
    if (!Level->unk_4ae0)
        Level->BuildRenderData();
}

// FAKEMATCH: the original is FSpotShadowSceneNode::FSpotShadowSceneNode, 0x116f00;
// the body is still a near match
__declspec(noinline) FSpotShadowSceneNode::FSpotShadowSceneNode(UViewport *InViewport,
                                                                FRenderTarget *InRenderTarget,
                                                                AActor *InLightActor,
                                                                FLevelSceneNode *InViewScene,
                                                                UBOOL bFlip)
    : FLevelSceneNode(InViewport, InRenderTarget), ViewScene(InViewScene), LightActor(InLightActor)
{
    Model->PointRegion(InLightActor->Level, InLightActor->Location);
    ViewOrigin = InLightActor->Location;
    ViewActor = InLightActor;
    ViewZone = Viewport->Precaching
                   ? 0
                   : Model->PointRegion(InLightActor->Level, ViewOrigin).ZoneNumber;

    FSpotShadowLight *Light = (FSpotShadowLight *)InLightActor->LightRenderData;
    WorldToCamera = Light->WorldToCamera;
    CameraToWorld = WorldToCamera.Inverse();
    CameraToScreen = Light->CameraToScreen;
    ScreenToCamera = CameraToScreen.Inverse();
    WorldToScreen = WorldToCamera * CameraToScreen;
    ScreenToWorld = ScreenToCamera * CameraToWorld;
    if (bFlip)
        Determinant = -WorldToScreen.Determinant();
    else
        Determinant = WorldToScreen.Determinant();
}

// FBspDrawList::FBspDrawList, 0x135a10
FBspDrawList::FBspDrawList(UModel *InModel, INT InSectionIndex)
    : Model(InModel), SectionIndex(InSectionIndex), NumNodes(0), NumTriangles(0)
{
    Nodes = New<INT>(GSceneMem, Model->Sections(InSectionIndex).NumNodes);
}

// FPassBspDrawList::FPassBspDrawList, 0x135aa0
__declspec(noinline) FPassBspDrawList::FPassBspDrawList(UModel *InModel, INT InSectionIndex)
    : FBspDrawList(InModel, InSectionIndex), Projectors(0)
{
}

// AddStaticMeshBatch, 0x14e3f0
__declspec(noinline) void AddStaticMeshBatch(FDynamicActor *DynamicActor,
                                             FStaticMeshBatchList *Batches,
                                             FLevelSceneNode *SceneNode, FRenderInterface *RI)
{
    AActor *Owner = DynamicActor->Actor;
    UStaticMesh *Mesh = Owner->StaticMesh;
    if (Mesh && Owner->StaticSectionBatches.Num() == Mesh->Sections.Num()) {
        for (INT i = 0; i < Mesh->Sections.Num(); i++) {
            FStaticMeshBatchIndex &Entry = Owner->StaticSectionBatches(i);
            if (Entry.ElementIndex != INDEX_NONE) {
                if (!Batches->Elements[Entry.BatchIndex]) {
                    Batches->Elements[Entry.BatchIndex] = New<INT>(GSceneMem,
                        SceneNode->Level->StaticMeshBatches(Entry.BatchIndex).Elements.Num());
                    Batches->NumElements[Entry.BatchIndex] = 0;
                    Batches->Batches[Batches->NumBatches++] = Entry.BatchIndex;
                }
                Batches->Elements[Entry.BatchIndex][Batches->NumElements[Entry.BatchIndex]++] =
                    Entry.ElementIndex;
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_SpotShadowSceneLink(AActor *Actor, FArray *Array, INT Count,
                                FViewFrustum *Frustum, FSphere *Sphere)
{
    Escape(&GMalloc);
    Escape(&GSceneMem);
    Escape(&FMemStack::UnusedChunks);
    Escape(&GVisibilityTag);
    Escape((void *)Frustum[0].SphereCheck(Sphere[0]));
    Escape((void *)Frustum[1].SphereCheck(Sphere[1]));
    Array[0].Empty(4, Count);
    Array[1].Empty(8, Count + 1);
    Array[2].Empty(Count, Count + 2);
    Escape(NewZeroed<DWORD>(GSceneMem, Count));
    Escape(NewZeroed<DWORD>(GSceneMem, Count + 1));
    Escape(Actor->GetActorRenderData());
    Escape((void *)CanActorReceiveLight(Actor, Actor + 1));
}
