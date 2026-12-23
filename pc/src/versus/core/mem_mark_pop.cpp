// mem_mark_pop.cpp -- FMemMark::Pop
#include "mem_stack.h"

// FMemMark::Pop: frees the chunks added since the mark and restores the stack's top.
void FMemMark::Pop()
{
    if (SavedChunk != Mem->TopChunk)
        Mem->FreeChunks(SavedChunk);
    Mem->Top = Top;
}

// Scaffolding for the link, not part of the units.
void Driver_Pop(FMemMark *Marks)
{
    Marks[0].Pop();
    Marks[1].Pop();
}
