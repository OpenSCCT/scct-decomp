// versus_actor_scene_node_render_link.cpp -- link context for versus_actor_scene_node_render.cpp:
// the functions it calls, so that link-time code generation gives them the register conventions of
// the executable. Nothing here is counted.
#include "versus_actor_scene_node_render.h"

void Escape(void *);
INT Sink(INT A, INT B, INT C, INT D);

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

#pragma auto_inline(off)

// FMemStack::AllocateNewChunk, 0x577c0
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

// FMemStack::FreeChunks, 0x57830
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

// FViewFrustum::SphereCheck, 0x117ca0
UBOOL FViewFrustum::SphereCheck(const FSphere &Sphere) const
{
    FLOAT NegRadius = -Sphere.W;
    for (INT i = 0; i < 6; i++)
        if (Planes[i].PlaneDot(Sphere) <= NegRadius)
            return 0;
    return 1;
}

inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}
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

// AActor::GetActorRenderData, 0x90c90
FDynamicActor *AActor::GetActorRenderData()
{
    if (!ActorRenderData)
        ActorRenderData = (FDynamicActor *)new(L"new") FDynamicActorRecord(this);
    if (ActorRenderData->Revision != RenderRevision)
        RebuildDynamicActor(this);
    return ActorRenderData;
}

#pragma auto_inline(on)
