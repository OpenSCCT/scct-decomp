// sound_lock.h -- a Win32 critical section as an object, and a lock that lasts as long as its scope
#ifndef CAMPAIGN_LIB_DARE_SOUND_LOCK_H
#define CAMPAIGN_LIB_DARE_SOUND_LOCK_H

#include "sound_library.h"
#include "../win32/kernel32.h"

// The Win32 structure, as its documentation lays it out.
struct _RTL_CRITICAL_SECTION {
    void *DebugInfo;
    long LockCount;
    long RecursionCount;
    void *OwningThread;
    void *LockSemaphore;
    unsigned long SpinCount;
};

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(
    _RTL_CRITICAL_SECTION *lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(
    _RTL_CRITICAL_SECTION *lpCriticalSection);

// All names are invented.
class SoundSection {
public:
    SoundSection() { InitializeCriticalSection(&section); }
    ~SoundSection() { DeleteCriticalSection(&section); }

    void Enter() { EnterCriticalSection(&section); }
    void Leave() { LeaveCriticalSection(&section); }

    void *operator new(size_t size) { return SND_fn_pvMallocSnd(size); }
    void operator delete(void *memory) { SND_fn_vFreeSnd(memory); }

private:
    _RTL_CRITICAL_SECTION section;
};

// Holds a section from its construction to its destruction.
class SoundSectionLock {
public:
    SoundSectionLock(SoundSection *held)
    {
        section = held;
        locked = 1;
        section->Enter();
    }
    ~SoundSectionLock()
    {
        if (locked) {
            section->Leave();
        }
    }

private:
    SoundSection *section;
    int locked;
};

#endif
