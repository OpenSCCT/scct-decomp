// mem_pack_setup.h -- the whole of FMemPack, one block of memory that the streamers share out themselves
//
// VIEW: part of FFreeList and FMemPack, to be joined with mem_pack.h, which leaves the trees and the clocks out. The
// name FMemPack is the tag of its allocation. All other names are invented.
#ifndef CAMPAIGN_ENGINE_MEM_PACK_SETUP_H
#define CAMPAIGN_ENGINE_MEM_PACK_SETUP_H

#include "../core/map_template.h"

// A place in a sorted tree: 0x14 bytes. Order says what the tree is sorted by: 0 the address, 1 the size.
template<INT Order> class TPieceNode {
public:
    TPieceNode *Parent;             // 0x00
    TPieceNode *Left;               // 0x04
    TPieceNode *Right;              // 0x08
    DWORD       Value;              // 0x0c, the address or the size
    BYTE        unk_10;
    BYTE        unk_11;

    void Reset(TPieceNode *InParent)                                    // 0x1ddbd0 and 0x1ddc00
    {
        Parent = InParent;
        Left = 0;
        Right = 0;
        unk_10 = 0;
        unk_11 = 0;
    }
};

// A sorted tree whose nodes lie in the pieces themselves: 0x24 bytes
template<INT Order> class TPieceTree {
public:
    TPieceNode<Order>  Head;        // 0x00
    TPieceNode<Order> *First;       // 0x14
    TPieceNode<Order> *Last;        // 0x18
    INT                Num;         // 0x1c
    INT                unk_20;

    TPieceTree()                                                        // 0x1dde40 and 0x1dde70
    {
        First = 0;
        Last = 0;
        Num = 0;
        Head.Reset(0);
    }
};

// A free piece of the memory (the allocations carry the tag L"MemChunkInfo"): 0x28 bytes
struct FFreePiece {
    TPieceNode<0> ByAddress;
    TPieceNode<1> BySize;
};

// What the two checks of a block note of a piece
struct FFreeCheck {
    void *Address;
    DWORD Size;
};
struct FUsedCheck {
    void *Address;
    DWORD Size;
};

// The free pieces of a block of memory, sorted by address and by size: 0x5c bytes
class FFreeList {
public:
    UBOOL                bOwnPieces;    // 0x00, whether the descriptions of the pieces lie outside of the memory
    TArray<FFreePiece *> Pieces;        // 0x04
    INT                  Unit;          // 0x10, how many bytes a size counts
    TPieceTree<0>        ByAddress;     // 0x14
    TPieceTree<1>        BySize;        // 0x38

    FFreeList(INT InUnit, UBOOL bInOwnPieces);                          // 0x1de510
    ~FFreeList();                                                       // 0x20d8a0

    void AddFree(void *Address, DWORD Size, INT Tag, UBOOL bSplit);     // 0x20d320
    void *TakeAt(void *Address, DWORD &Size, INT Tag);                  // 0x20d7e0
};

// 0xa0 bytes
class FMemPack : public FFreeList {
public:
    void              *Memory;              // 0x5c
    INT                MemorySize;          // 0x60
    DWORD              Alignment;           // 0x64
    UBOOL              bSeparateHeaders;    // 0x68
    INT                NumBlocks;           // 0x6c
    INT                NumMallocs;          // 0x70
    DWORD              Used;                // 0x74
    INT                NumReallocs;         // 0x78
    INT                MallocCycles;        // 0x7c
    INT                FreeCycles;          // 0x80
    INT                ReallocCycles;       // 0x84
    INT                unk_88;
    TMap<DWORD, DWORD> Sizes;               // 0x8c, of the blocks without a header, by address

    FMemPack();                                                         // 0x1dea00
    FMemPack(INT InSize, INT InAlignment, UBOOL Option3);               // 0x1de8c0

    // Forgets the memory and all counts.
    void Reset()                                                        // 0x1ddaf0
    {
        bSeparateHeaders = 0;
        Memory = 0;
        NumBlocks = 0;
        NumMallocs = 0;
        Used = 0;
        Alignment = 0;
        NumReallocs = 0;
        MallocCycles = 0;
        FreeCycles = 0;
        ReallocCycles = 0;
        unk_88 = -1;
    }
    // Starts to count the times again.
    void ResetTimes() { MallocCycles = FreeCycles = ReallocCycles = 0; }    // 0x1ddb30

    UBOOL Init(INT InSize, INT InAlignment, UBOOL Option3, UBOOL bInSeparateHeaders);   // 0x1dddb0
    void *Realloc(void *Data, DWORD Size);                              // 0x1de660
    void CheckFree(INT Option);                                         // 0x1de560
    void CheckUsed(INT Option);                                         // 0x1de610
    void Check();                                                       // 0x1de7e0
    FString GetTimes(UBOOL bKeep, FLOAT Scale);                         // 0x1de2a0
};

#endif // CAMPAIGN_ENGINE_MEM_PACK_SETUP_H
