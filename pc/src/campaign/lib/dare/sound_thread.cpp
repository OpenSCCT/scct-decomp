// sound_thread.cpp -- the members of the library's thread class that retail keeps as functions
#include "propagation_manager.h"

// EmitSoundThread
// FAKEMATCH: no function of the original. It makes the compiler write the thread's inline members out.
void EmitSoundThread(SoundThread *thread)
{
#pragma inline_depth(0)
    thread->Start(0, 0, 0);
    thread->Wait(0);
#pragma inline_depth()
}
