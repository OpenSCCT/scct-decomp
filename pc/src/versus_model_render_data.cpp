// versus_model_render_data.cpp -- dropping what the renderer built for a model
//
// The class is UModel, whose destructor at 0xa8830 owns the same arrays. The members' names and
// the function's are invented; unk_<offset> covers what this function does not touch.
#include "versus_build.h"
#include "unreal_types.h"

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

class FArray {
public:
    INT Num() const { return ArrayNum; }
    void Remove(INT Index, INT Count, INT ElementSize);

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    ~TArray() { FArray::Remove(0, ArrayNum, sizeof(T)); }
    T &operator()(INT i) { return ((T *)Data)[i]; }
    void Empty()
    {
        for (INT i = 0; i < ArrayNum; i++)
            (*this)(i).~T();
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
};

// The renderer's device interface, as far as this function goes.
class FRenderInterface {
public:
    virtual void VirtualSlot0(); virtual void VirtualSlot1(); virtual void VirtualSlot2();
    virtual void VirtualSlot3(); virtual void VirtualSlot4(); virtual void VirtualSlot5();
    virtual void VirtualSlot6(); virtual void VirtualSlot7(); virtual void VirtualSlot8();
    virtual void VirtualSlot9(); virtual void VirtualSlot10(); virtual void VirtualSlot11();
    virtual void VirtualSlot12(); virtual void VirtualSlot13(); virtual void VirtualSlot14();
    virtual void VirtualSlot15(); virtual void VirtualSlot16(); virtual void VirtualSlot17();
    virtual void VirtualSlot18(); virtual void VirtualSlot19(); virtual void VirtualSlot20();
    virtual void VirtualSlot21(); virtual void VirtualSlot22(); virtual void VirtualSlot23();
    virtual void VirtualSlot24(); virtual void VirtualSlot25(); virtual void VirtualSlot26();
    virtual void VirtualSlot27(); virtual void VirtualSlot28(); virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void FlushResource(unsigned __int64 CacheId);
};

struct FModelNode {
    BYTE unk_0[0x50];
    short SectionIndex;             // -1 when the node is in no section
    short SectionVertex;
    BYTE unk_54[0x5c - 0x54];
};

struct FModelVertex {
    BYTE unk_0[0x28];
};

#pragma pack(push, 4)
// The vertices of one material with their cache entry: 0x38 bytes.
struct FModelSection {
    ~FModelSection();                                       // RVA 0xa8c70

    void *unk_0;
    TArray<FModelVertex> Vertices;
    unsigned __int64 CacheId;       // +0x10
    BYTE unk_18[0x30 - 0x18];
    void *unk_30;
    INT unk_34;
};
#pragma pack(pop)

class UModel {
public:
    void ClearRenderData(FRenderInterface *RI);

    BYTE unk_0[0x54];
    TArray<FModelNode> Nodes;       // +0x54
    BYTE unk_60[0xd4 - 0x60];
    TArray<FModelSection> Sections; // +0xd4
};

// UModel::ClearRenderData
void UModel::ClearRenderData(FRenderInterface *RI)
{
    if (Sections.Num()) {
        if (RI)
            for (INT i = 0; i < Sections.Num(); i++)
                RI->FlushResource(Sections(i).CacheId);
        for (INT i = 0; i < Nodes.Num(); i++) {
            Nodes(i).SectionIndex = -1;
            Nodes(i).SectionVertex = -1;
        }
        Sections.Empty();
    }
}

// Scaffolding for the link, not part of the unit.
// FAKEMATCH: the original is the destructor at 0xa8c70, versus_model_destructor.cpp
__declspec(noinline) FModelSection::~FModelSection()
{
    if (unk_30)
        GMalloc->Free(unk_30);
    unk_30 = 0;
    unk_34 = 0;
}
void Driver_ClearRenderData(UModel *Models, FRenderInterface *RI)
{
    Models[0].ClearRenderData(RI);
    Models[1].ClearRenderData(0);
}
