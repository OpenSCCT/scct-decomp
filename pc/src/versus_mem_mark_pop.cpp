// versus_mem_mark_pop.cpp -- FMemMark::Pop
#include "versus_core_memory.h"

// FMemMark::Pop: frees the chunks added since the mark and restores the stack's top.
void FMemMark::Pop()
{
    if (SavedChunk != Mem->TopChunk)
        Mem->FreeChunks(SavedChunk);
    Mem->Top = Top;
}

// Scaffolding for the link, not part of the unit.
void Driver_Pop(FMemMark *Marks)
{
    Marks[0].Pop();
    Marks[1].Pop();
}
