// mem_stack.h -- the memory stack that short-lived lists are taken from
//
// The names are those of the Versus executable's stack, which has the same four members.
#ifndef CAMPAIGN_CORE_MEM_STACK_H
#define CAMPAIGN_CORE_MEM_STACK_H

#include "../../unreal_types.h"

// A stack of memory chunks. Everything on it is given back at once, by an FMemMark.
class FMemStack {
public:
    struct FTaggedMemory {
        FTaggedMemory *Next;
        INT            DataSize;
        BYTE           Data[1];
    };

    BYTE          *Top;                     // the next free byte
    BYTE          *End;                     // the end of the top chunk
    INT            DefaultChunkSize;
    FTaggedMemory *TopChunk;

    void FreeChunks(FTaggedMemory *NewTopChunk);    // 0x401cf0
};

extern FMemStack GMem;                      // 0x11230548

// Remembers the top of a memory stack; Pop goes back to it.
class FMemMark {
public:
    FMemMark(FMemStack &InMem) : Mem(&InMem), Top(InMem.Top), SavedChunk(InMem.TopChunk) {}
    void Pop()
    {
        if (SavedChunk != Mem->TopChunk)
            Mem->FreeChunks(SavedChunk);
        Mem->Top = Top;
    }

    FMemStack                *Mem;
    BYTE                     *Top;
    FMemStack::FTaggedMemory *SavedChunk;
};

#endif // CAMPAIGN_CORE_MEM_STACK_H
