// versus_mem_mark.h -- FMemMark: remembers where a memory stack stood and takes it back there
#ifndef VERSUS_MEM_MARK_H
#define VERSUS_MEM_MARK_H

#include "versus_mem_stack.h"

class FMemMark {
public:
    FMemMark(FMemStack &InMem) : Mem(&InMem), Top(InMem.Top), SavedChunk(InMem.TopChunk) {}
    void Pop()
    {
        if (SavedChunk != Mem->TopChunk)
            Mem->FreeChunks(SavedChunk);
        Mem->Top = Top;
    }

private:
    FMemStack                *Mem;
    BYTE                     *Top;
    FMemStack::FTaggedMemory *SavedChunk;
};

#endif // VERSUS_MEM_MARK_H
