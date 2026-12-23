// mem_mark.h -- FMemMark::Pop for the functions that have it in line
#ifndef VERSUS_CORE_MEM_MARK_H
#define VERSUS_CORE_MEM_MARK_H

#include "mem_stack.h"

// FMemMark::Pop: frees the chunks added since the mark and restores the stack's top.
inline void FMemMark::Pop()
{
    if (SavedChunk != Mem->TopChunk)
        Mem->FreeChunks(SavedChunk);
    Mem->Top = Top;
}

#endif
