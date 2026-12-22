// versus_mem_mark_pop.cpp -- FMemMark::Pop
#include "versus_mem_stack.h"

// The position of a memory stack at one moment.
class FMemMark {
public:
    void Pop();

private:
    FMemStack *Mem;
    BYTE *Top;
    FMemStack::FTaggedMemory *SavedChunk;
};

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
