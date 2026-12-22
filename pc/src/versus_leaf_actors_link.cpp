// versus_leaf_actors_link.cpp -- link context for versus_leaf_actors.cpp: the functions it calls,
// so that link-time code generation gives them the retail register conventions
#include "versus_leaf_actors.h"

extern "C" double __cdecl tan(double);
#pragma intrinsic(tan)

void Escape(void *);
INT Sink(INT A, INT B, INT C, INT D, INT E, INT F);

extern const TCHAR MemChunk_Tag[];
extern const FVector &GMath_UnitX;
extern const FVector &GMath_Zero;
extern UBOOL GIsSSE;
extern INT GDummy0, GDummy1, GDummy2;

inline void *operator new(size_t Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }
inline FLOAT appTan(FLOAT V) { return (FLOAT)tan(V); }
template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }
template <class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }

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
        INT DataSize = Max(MinSize, DefaultChunkSize - (INT)sizeof(FTaggedMemory));
        Chunk = (FTaggedMemory *)GMalloc->Malloc(DataSize + sizeof(FTaggedMemory), MemChunk_Tag);
        Chunk->DataSize = DataSize;
    }
    Chunk->Next = TopChunk;
    TopChunk = Chunk;
    Top = Chunk->Data;
    End = Top + Chunk->DataSize;
    return Top;
}

// FDynamicActor::FDynamicActor, 0x114ad0
// FAKEMATCH: the original also builds the first record, which this body leaves out
__declspec(noinline) FDynamicActor::FDynamicActor(AActor *InActor)
{
    Actor = InActor;
    Revision = -1;
    VisibilityTag = 0;
    BoundingBox.Min = GMath_UnitX;
    BoundingBox.Max = GMath_Zero;
    unk_c0 = 0;
    unk_c4 = 0;
}

// FAKEMATCH: the original is the rebuild of a stale render record, 0x90e60
__declspec(noinline) void AActor::RebuildRenderData()
{
    INT Local[20];
    if (RenderRevision & 0x8000)
        return;
    INT a = Sink(1, 2, 3, 4, 5, (INT)ActorRenderData);
    INT b = Sink(a, 2, 3, 4, 5, (INT)Local);
    INT c = Sink(a, b, 3, 4, 5, (INT)Local);
    INT d = Sink(a, b, c, 4, 5, (INT)Local);
    INT e = Sink(a, b, c, d, 5, (INT)Local);
    Sink(a, b, c, d, e, (INT)Local);
    Sink(a, b, c, d, e, (INT)Local);
    ActorRenderData->Revision = RenderRevision + a + b + c + d + e;
}

// AActor::GetActorRenderData, 0x90c90
__declspec(noinline) FDynamicActor *AActor::GetActorRenderData()
{
    if (!ActorRenderData)
        ActorRenderData = new(L"new") FDynamicActor(this);
    if (ActorRenderData->Revision != RenderRevision)
        RebuildRenderData();
    return ActorRenderData;
}

// FBox::operator+=, 0x4f820
__declspec(noinline) FBox &FBox::operator+=(const FVector &Other)
{
    if (Min.X - Max.X != 1.f) {
        Min.X = ::Min(Min.X, Other.X);
        Min.Y = ::Min(Min.Y, Other.Y);
        Min.Z = ::Min(Min.Z, Other.Z);
        Max.X = ::Max(Max.X, Other.X);
        Max.Y = ::Max(Max.Y, Other.Y);
        Max.Z = ::Max(Max.Z, Other.Z);
    } else {
        Min = Max = Other;
    }
    return *this;
}

// FBox::FBox, 0x81ad0
__declspec(noinline) FBox::FBox(const FVector &InMin, const FVector &InMax) : Min(InMin), Max(InMax)
{
    Min = GMath_UnitX;
    Max = GMath_Zero;
    *this += InMin;
    *this += InMax;
}

// FBox::GetCenterAndExtents
__declspec(noinline) void FBox::GetCenterAndExtents(FVector &Center, FVector &Extents) const
{
    Extents.X = (Max.X - Min.X) * 0.5f;
    Extents.Y = (Max.Y - Min.Y) * 0.5f;
    Extents.Z = (Max.Z - Min.Z) * 0.5f;
    Center.X = Min.X + Extents.X;
    Center.Y = Min.Y + Extents.Y;
    Center.Z = Min.Z + Extents.Z;
}

// FAKEMATCH: the original is the box test of a convex volume with a vector-instruction path
__declspec(noinline) BYTE FConvexVolume::BoxCheck(const FVector &Origin,
                                                   const FVector &Extent) const
{
    __declspec(align(16)) FLOAT LocalBuf[8];
    BYTE Result = 1;
    if (GIsSSE && NumPlanes >= 4) {
        INT A = GDummy0 / GDummy1;
        INT B = A << GDummy2;
        INT C = NumPlanes - (NumPlanes % 4);
        for (INT i = 0; i < C; i += 4) {
            A += i;
            B ^= A;
            LocalBuf[0] = Origin.X + Extent.X;
            LocalBuf[1] = Origin.Y + Extent.Y;
            FLOAT Push = BoundingPlanes[i].X * Extent.X + BoundingPlanes[i].Y * Extent.Y +
                BoundingPlanes[i].Z * Extent.Z;
            FLOAT Dist = BoundingPlanes[i].PlaneDot(Origin);
            if (Dist > Push + LocalBuf[0])
                return 2;
            if (Dist > -Push + LocalBuf[1])
                Result |= 2;
        }
        GDummy0 = A + B;
    }
    for (INT j = 0; j < NumPlanes; j++) {
        FLOAT Push = BoundingPlanes[j].X * Extent.X + BoundingPlanes[j].Y * Extent.Y +
            BoundingPlanes[j].Z * Extent.Z;
        FLOAT Dist = BoundingPlanes[j].PlaneDot(Origin);
        if (Dist > Push)
            return 2;
        if (Dist > -Push)
            Result |= 2;
    }
    return Result;
}

// FZoneVisibility::FilterBox, 0x135b00
__declspec(noinline) UBOOL FZoneVisibility::FilterBox(const FBox &Box) const
{
    FVector Extents;
    FVector Center;
    Box.GetCenterAndExtents(Center, Extents);

    UBOOL Visible = 0;
    for (TList<FConvexVolume *> *Volume = Portals; Volume; Volume = Volume->Next) {
        if (Volume->Element->BoxCheck(Center, Extents) & 1) {
            Visible = 1;
            break;
        }
    }
    if (Visible) {
        for (TList<FConvexVolume *> *Volume = AntiPortals; Volume; Volume = Volume->Next) {
            if (!(Volume->Element->BoxCheck(Center, Extents) & 2)) {
                Visible = 0;
                break;
            }
        }
    }
    return Visible;
}

// FDynamicActor::BoxDistanceSquared, 0x135c10
__declspec(noinline) FLOAT FDynamicActor::BoxDistanceSquared(const FVector &Point) const
{
    FBox Box = BoundingBox;
    FLOAT DistSquared = 0.0f;

    if (Point.X < Box.Min.X)
        DistSquared = Square(Point.X - Box.Min.X);
    else if (Point.X > Box.Max.X)
        DistSquared = Square(Point.X - Box.Max.X);

    if (Point.Y < Box.Min.Y)
        DistSquared += Square(Point.Y - Box.Min.Y);
    else if (Point.Y > Box.Max.Y)
        DistSquared += Square(Point.Y - Box.Max.Y);

    if (Point.Z < Box.Min.Z)
        DistSquared += Square(Point.Z - Box.Min.Z);
    else if (Point.Z > Box.Max.Z)
        DistSquared += Square(Point.Z - Box.Max.Z);

    return DistSquared;
}

// FDynamicActor::CheckCullDistance, 0x135d00
__declspec(noinline) UBOOL FDynamicActor::CheckCullDistance(const FDynamicActor *DynamicActor,
                                                             UViewport *Viewport,
                                                             const FVector &ViewOrigin)
{
    if (DynamicActor->Actor->CullDistance != 0.0f && Viewport->Precaching != 1) {
        FLOAT TanHalfFov = appTan(Viewport->Actor->FovAngle * (3.1415926535897932f / 360.0f));
        FLOAT DistSquared =
            DynamicActor->BoxDistanceSquared(ViewOrigin) * TanHalfFov * TanHalfFov;
        if (DynamicActor->Actor->CullDistance > 0.0f)
            return Square(DynamicActor->Actor->CullDistance) >= DistSquared;
        else
            return -Square(DynamicActor->Actor->CullDistance) <= DistSquared;
    }
    return 1;
}

// CanActorReceiveLight, 0x137310
__declspec(noinline) UBOOL CanActorReceiveLight(AActor *Actor, AActor *LightActor)
{
    if (!LightActor->bDynamicLight && Actor->bIgnoreEchelonLighting)
        return 0;
    if (LightActor->bDynamicLight && Actor->bIgnoreDynamicEchelonLighting)
        return 0;
    for (INT i = 0; i < Actor->ManualExcludes.Num(); i++)
        if (Actor->ManualExcludes(i) == LightActor)
            return 0;
    return Actor->GlassEffect == 0;
}

template <class T> inline T *New(FMemStack &Mem, INT Count = 1)
{
    return (T *)Mem.PushBytes(Count * sizeof(T), 8);
}

// AddStaticMeshBatches, 0x14e3f0
__declspec(noinline) void AddStaticMeshBatches(FStaticMeshBatchList *BatchList,
                                               FDynamicActor *DynamicActor,
                                               FLevelSceneNode *SceneNode, FRenderInterface *RI)
{
    AActor *Owner = DynamicActor->Actor;
    UStaticMesh *Mesh = Owner->StaticMesh;
    if (Mesh && Owner->StaticSectionBatches.Num() == Mesh->NumSections) {
        for (INT SectionIndex = 0; SectionIndex < Mesh->NumSections; SectionIndex++) {
            FBatchReference &Entry = Owner->StaticSectionBatches(SectionIndex);
            if (Entry.ElementIndex != -1) {
                if (!BatchList->Elements[Entry.BatchIndex]) {
                    BatchList->Elements[Entry.BatchIndex] = New<INT>(
                        GSceneMem,
                        SceneNode->Level->StaticMeshBatches(Entry.BatchIndex).Elements.Num());
                    BatchList->NumElements[Entry.BatchIndex] = 0;
                    BatchList->Batches[BatchList->NumBatches++] = Entry.BatchIndex;
                }
                BatchList->Elements[Entry.BatchIndex][BatchList->NumElements[Entry.BatchIndex]++] =
                    Entry.ElementIndex;
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_LeafActorsLink(AActor *Actor)
{
    Escape(&GMalloc);
    Escape(&GSceneMem);
    Escape(&FMemStack::UnusedChunks);
    Escape(Actor->GetActorRenderData());
}
