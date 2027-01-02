// mem_pack.h -- FMemPack, one block of memory that the texture streamer and the mesh streamer share out themselves
//
// VIEW: the part of FMemPack that is used here, to be joined with static_mesh/mesh_stream_views.h. The name is the tag
// of its allocation. The base class and the names of all members are invented.
#ifndef CAMPAIGN_ENGINE_MEM_PACK_H
#define CAMPAIGN_ENGINE_MEM_PACK_H

#include "../core/map_template.h"

// A free piece of the memory as the lists hold it
struct FFreePiece {
    BYTE  unk_0[0xc];
    DWORD Value;            // 0xc, its address or its size
};

// The free pieces of a block of memory, sorted by address and by size: 0x5c bytes
class FFreeList {
public:
    void AddFree(void *Address, DWORD Size, INT Tag, UBOOL bSplit);     // 0x20d320
    void *TakeBest(DWORD &Size, INT Tag);                               // 0x20d660
    void *TakeFirst(DWORD &Size, INT Tag);                              // 0x20d720
    void *Take(DWORD &Size, INT Tag);                                   // 0x1ad0b0

    DWORD GetNumFree() const { return NumFree; }
    DWORD GetLargest() const
    {
        DWORD Size = 0;
        if (Largest)
            Size = Largest->Value;
        return Size;
    }

    UBOOL       unk_0;
    BYTE        unk_4[0x24];
    FFreePiece *First;              // 0x28, the free piece with the lowest address
    FFreePiece *unk_2c;
    DWORD       NumFree;            // 0x30
    BYTE        unk_34[0x18];
    FFreePiece *Smallest;           // 0x4c
    FFreePiece *Largest;            // 0x50
    INT         unk_54;
    INT         unk_58;
};

// 0xa0 bytes
class FMemPack : public FFreeList {
public:
    FMemPack();                                                         // 0x1dea00
    ~FMemPack();                                                        // 0x1de980

    UBOOL Init(INT InSize, INT InAlignment, UBOOL Option3, UBOOL bInSeparateHeaders);   // 0x1dddb0
    void *Malloc(DWORD Size, UBOOL bFirst, INT Tag);                    // 0x1af730
    void Free(void *Data, INT Tag);                                     // 0x1af7f0
    void *Realloc(void *Data, DWORD Size);                              // 0x1de660
    void Exit(INT Tag);                                                 // 0x1de5b0

    // The size of a block with its header, rounded up.
    DWORD GetBlockSize(DWORD Size) const
    {
        if (!bSeparateHeaders)
            Size = Max(Size + 9, (DWORD)40);
        return (Size + Alignment - 1) & ~(Alignment - 1);
    }
    // A piece with room for its header, rounded up.
    void *MallocAligned(DWORD Size, UBOOL bFirst, INT Tag)              // 0x1b0120
    {
        Size = GetBlockSize(Size);
        return Malloc(Size, bFirst, Tag);
    }
    // Gives a piece back with the usual tag for free memory.
    void Free(void *Data) { Free(Data, 0xfe); }                         // 0x1b0150

    void              *Memory;              // 0x5c
    INT                MemorySize;          // 0x60
    DWORD              Alignment;           // 0x64
    UBOOL              bSeparateHeaders;    // 0x68
    INT                NumBlocks;           // 0x6c
    INT                NumMallocs;          // 0x70
    DWORD              Used;                // 0x74
    BYTE               unk_78[0x14];
    TMap<DWORD, DWORD> Sizes;               // 0x8c, of the blocks without a header, by address
};

#endif // CAMPAIGN_ENGINE_MEM_PACK_H
