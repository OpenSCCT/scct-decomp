// versus_level_batches_link.cpp -- link context for versus_level_batches.cpp: the functions it
// calls, so that link-time code generation gives them the retail register conventions
#include "versus_level_batches_types.h"

INT Sink(INT A, INT B, INT C, INT D, INT E, INT F);

inline void *operator new(size_t Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }

extern "C" __declspec(dllimport) double __cdecl floor(double);
inline INT appFloor(FLOAT Value) { return (INT)floor(Value); }
template <class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

// FColor::FColor, 0xf8870
__declspec(noinline) FColor::FColor(const FPlane &P)
    : B((BYTE)Clamp(appFloor(P.Z * 256.f), 0, 255)),
      G((BYTE)Clamp(appFloor(P.Y * 256.f), 0, 255)),
      R((BYTE)Clamp(appFloor(P.X * 256.f), 0, 255)),
      A((BYTE)Clamp(appFloor(P.W * 256.f), 0, 255))
{
}

// The drawing record of one actor.
class FDynamicActor {
public:
    AActor *Actor;
    INT Revision;
    BYTE unk_08[0xf8 - 0x08];

    FDynamicActor(AActor *InActor);
};

// FAKEMATCH: the original also fills in the rest of the record, 0x114ad0
__declspec(noinline) FDynamicActor::FDynamicActor(AActor *InActor)
{
    Actor = InActor;
    Revision = -1;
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

class UMaterial {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void ProcessEvent();
    virtual void ProcessDelegate();
    virtual void ProcessState();
    virtual void ProcessRemoteFunction();
    virtual void PostLoad();
    virtual void Destroy();
    virtual void Serialize();
    virtual void VirtualSlot11();
    virtual void GotoState();
    virtual void GotoLabel();
    virtual void InitExecution();
    virtual void ShutdownAfterError();
    virtual void PostEditChange();
    virtual void VirtualSlot17();
    virtual void ScriptConsoleExec();
    virtual void Register();
    virtual void LanguageChange();
    virtual void VirtualSlot21();
    virtual void CheckCircularReferences();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void MaterialUSize();
    virtual void MaterialVSize();
    virtual UBOOL RequiresSorting();          // slot 28
    virtual void VirtualSlot29();
    virtual BYTE RequiredUVStreams();         // slot 30
};

// FStaticMeshBatchVertexStream::FStaticMeshBatchVertexStream, 0x14aba0
__declspec(noinline)
FStaticMeshBatchVertexStream::FStaticMeshBatchVertexStream(UMaterial *InMaterial)
{
    CacheId = MakeCacheID(CID_RenderData);
    Size = 0;
    BYTE RequiredUVs = InMaterial->RequiredUVStreams();
    BYTE Mask = 0xff;
    for (INT i = 0; i < 8; i++, Mask <<= 1) {
        if (!(RequiredUVs & Mask)) {
            NumUVs = i;
            break;
        }
    }
    Revision = 1;
    Stride = 28 + NumUVs * 8;
}

// FStaticMeshBatch::FStaticMeshBatch, 0x14b1f0
__declspec(noinline)
FStaticMeshBatch::FStaticMeshBatch(UMaterial *InMaterial, UBOOL InDisableSorting)
    : Vertices(InMaterial)
{
    Material = InMaterial;
    Sorted = InMaterial->RequiresSorting() && !InDisableSorting;
}

// FAKEMATCH: the original calls FArray::Add (0x44e0) where this link expands it, 0x14b2b0
__declspec(noinline) INT FStaticMeshBatch::AddElement(AActor *Actor, INT SectionIndex)
{
    FStaticMeshSection &Section = Actor->StaticMesh->Sections(SectionIndex);
    if (!Section.NumPrimitives)
        return -1;

    FStaticMeshBatchElement Element;
    Element.Actor = Actor;
    Element.SectionIndex = SectionIndex;
    Element.FirstIndex = Indices.Size / sizeof(_WORD);
    Element.NumPrimitives = Section.NumPrimitives;
    Element.MinVertexIndex = (_WORD)(Vertices.Size / Vertices.Stride);
    Element.MaxVertexIndex =
        Element.MinVertexIndex - Section.MinVertexIndex + Section.MaxVertexIndex;

    INT ElementIndex = Elements.Add(1, sizeof(FStaticMeshBatchElement));
    Elements(ElementIndex) = Element;
    Indices.Size += Section.NumPrimitives * 3 * sizeof(_WORD);
    Vertices.Size += (Section.MaxVertexIndex - Section.MinVertexIndex + 1) * Vertices.Stride;
    return ElementIndex;
}
