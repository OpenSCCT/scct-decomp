// versus_core_memory.h -- the memory stacks that short-lived arrays are taken from
#ifndef VERSUS_CORE_MEMORY_H
#define VERSUS_CORE_MEMORY_H

#include "versus_build.h"
#include "unreal_types.h"

// Rounds Pointer up to a multiple of Alignment. The name is ours.
inline BYTE *AlignPointer(BYTE *Pointer, INT Alignment)
{
    return (BYTE *)(((INT)Pointer + (Alignment - 1)) & ~(Alignment - 1));
}

// A stack of memory chunks. Everything on it is given back at once, by an FMemMark or by Exit.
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

    static FTaggedMemory *UnusedChunks;     // chunks that FreeChunks keeps for later

    ~FMemStack() { Exit(); }
    void Init(INT InDefaultChunkSize)
    {
        DefaultChunkSize = InDefaultChunkSize;
        TopChunk = 0;
        End = 0;
        Top = 0;
    }
    void Exit();
    void Tick() {}
    BYTE *AllocateNewChunk(INT MinSize);
    void FreeChunks(FTaggedMemory *NewTopChunk);
    BYTE *PushBytes(INT AllocSize, INT Align)
    {
        BYTE *Result = AlignPointer(Top, Align);
        Top = Result + AllocSize;
        if (Top > End) {
            AllocateNewChunk(AllocSize + Align);
            Result = AlignPointer(Top, Align);
            Top = Result + AllocSize;
        }
        return Result;
    }
};

extern FMemStack GMem;                      // 0x10c78bb0
extern FMemStack GSceneMem;                 // what one rendered scene needs

// Remembers the top of a memory stack; Pop goes back to it.
class FMemMark {
public:
    FMemMark(FMemStack &InMem) : Mem(&InMem), Top(InMem.Top), SavedChunk(InMem.TopChunk) {}
    void Pop();                             // in line in versus_mem_mark.h; its own copy is at 0x92bd0

    FMemStack                *Mem;
    BYTE                     *Top;
    FMemStack::FTaggedMemory *SavedChunk;
};



#endif
