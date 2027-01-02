// sound_lock.cpp -- the members of the sound library's lock that retail keeps as functions
#include "sound_lock.h"

// EmitSoundSectionLock
// FAKEMATCH: no function of the original. It makes the compiler write the lock's inline members out.
void EmitSoundSectionLock(SoundSection *section)
{
#pragma inline_depth(0)
    SoundSectionLock lock(section);
    delete section;
#pragma inline_depth()
}
