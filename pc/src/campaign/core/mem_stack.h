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

    // Size bytes from the top of the stack
    BYTE *PushBytes(INT Size, INT Align)
    {
        BYTE *Result = (BYTE *)(((INT)Top + Align - 1) & ~(Align - 1));
        Top = Result + Size;
        if (Top > End) {
            AllocateNewChunk(Size + Align);
            Result = (BYTE *)(((INT)Top + Align - 1) & ~(Align - 1));
            Top = Result + Size;
        }
        return Result;
    }

    BYTE *AllocateNewChunk(INT MinSize);            // 0x401de0
    void FreeChunks(FTaggedMemory *NewTopChunk);    // 0x401cf0
};

// Takes the memory of a new object from a memory stack.
inline void *operator new(unsigned int Size, FMemStack &Mem) { return Mem.PushBytes(Size, 8); }
inline void operator delete(void *, FMemStack &) {}
// The same for a row of objects. Only the first one is constructed.
inline void *operator new(unsigned int Size, FMemStack &Mem, INT Count) { return Mem.PushBytes(Size * Count, 8); }
inline void operator delete(void *, FMemStack &, INT) {}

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
