// versus_mem_stack_new_link.cpp -- the ordinary copy of operator new on a memory stack, as link
// context for its callers
#include "versus_mem_stack.h"

extern FMemStack GMem;

// operator new, 0x9e4d0
__declspec(noinline) void *operator new(unsigned int Size, FMemStack &Mem, INT Count, INT Align)
{
    return Mem.PushBytes(Size * Count, Align);
}

// Scaffolding for the link, not part of the unit.
void *Driver_9e4d0(unsigned int Size, FMemStack &Mem, INT Count, INT Align)
{
    return operator new(Size, GMem, 1, 8) == operator new(Size, Mem, Count, Align) ? &Mem : 0;
}
