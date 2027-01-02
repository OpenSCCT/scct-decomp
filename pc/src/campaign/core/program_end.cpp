// program_end.cpp -- the end of the program's basis
#include "../object/object.h"
#include "mem_stack.h"

void appPlatformExit();         // 0x3d2340, name invented: nothing to do on this platform

// VIEW: part of FMemStack, to be joined with mem_stack.h. FreeUnusedChunks there is this function.
class FEndingMemStack : public FMemStack {
public:
    void Exit();                // 0x401c90
};

// appExit (0x3ccc50): gives the memory of the stack back and ends the object system
void appExit()
{
    appPlatformExit();
    ((FEndingMemStack &)GMem).Exit();
    UObject::StaticExit();
}
