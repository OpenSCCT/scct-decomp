// versus_bsp_draw_list.cpp -- list of the BSP nodes to draw for one section, and the destructor of
// a small owner of heap memory that sits between its functions
//
// The names FPassBspDrawList, FHeapBlockOwner and FHeapBlockPairOwner are invented; the layouts
// come from the constructors and destructors.

#include "versus_mem_stack.h"

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag) = 0;
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag) = 0;
    virtual void Free(void *Original) = 0;
};
extern FMalloc *GMalloc;

struct FBspSection {
    BYTE unk_0[0x1c];
    INT NumNodes;     // 0x1c
    BYTE unk_20[0x18];
};

class UModel {
public:
    BYTE unk_0[0xd4];
    FBspSection *Sections; // 0xd4
};

// The nodes of one BSP section that are visible.
class FBspDrawList {
public:
    UModel *Model;    // 0x00
    INT SectionIndex; // 0x04
    INT NumNodes;     // 0x08
    INT unk_c;        // 0x0c
    DWORD *Nodes;     // 0x10

    FBspDrawList(UModel *InModel, INT InSectionIndex);
};

// The draw list that the opaque pass keeps for a section.
class FPassBspDrawList : public FBspDrawList {
public:
    INT unk_14;       // 0x14

    FPassBspDrawList(UModel *InModel, INT InSectionIndex);
};

// Owner of one block of heap memory.
class FHeapBlockOwner {
public:
    BYTE unk_0[0x10];
    void *Block;       // 0x10

    // FHeapBlockOwner::~FHeapBlockOwner
    ~FHeapBlockOwner()
    {
        if (Block)
            GMalloc->Free(Block);
    }
};

// Owner of a second block.
class FHeapBlockPairOwner : public FHeapBlockOwner {
public:
    void *SecondBlock; // 0x14

    FHeapBlockPairOwner();
    ~FHeapBlockPairOwner();
};

#pragma auto_inline(off)

// FBspDrawList::FBspDrawList: context for the link, matched elsewhere.
FBspDrawList::FBspDrawList(UModel *InModel, INT InSectionIndex)
    : Model(InModel), SectionIndex(InSectionIndex), NumNodes(0), unk_c(0)
{
    Nodes = (DWORD *)GSceneMem.PushBytes(
        Model->Sections[InSectionIndex].NumNodes * sizeof(DWORD), 8);
}

// FPassBspDrawList::FPassBspDrawList
FPassBspDrawList::FPassBspDrawList(UModel *InModel, INT InSectionIndex)
    : FBspDrawList(InModel, InSectionIndex), unk_14(0)
{
}

// FHeapBlockPairOwner::~FHeapBlockPairOwner: context for the link, matched elsewhere.
FHeapBlockPairOwner::~FHeapBlockPairOwner()
{
    if (SecondBlock)
        GMalloc->Free(SecondBlock);
}

#pragma auto_inline(on)

// Link scaffolding, not part of any unit.
void Escape(void *);
inline void *operator new(unsigned int, void *Mem) { return Mem; }

void Driver_DrawList(FPassBspDrawList *Lists, UModel *Model, INT SectionIndex)
{
    Escape(&GMalloc);
    Escape(&GSceneMem);
    Escape(new (Lists) FPassBspDrawList(Model, SectionIndex));
    Escape(new (Lists + 1) FPassBspDrawList(Model, SectionIndex + 1));
}

void Driver_HeapBlocks()
{
    FHeapBlockPairOwner First;
    Escape(&First);
    FHeapBlockPairOwner Second;
    Escape(&Second);
}
