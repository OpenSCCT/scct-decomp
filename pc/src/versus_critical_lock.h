// versus_critical_lock.h -- a lock over a Win32 critical section. The class names are invented.
#ifndef VERSUS_CRITICAL_LOCK_H
#define VERSUS_CRITICAL_LOCK_H

#include "versus_windows_critical_section.h"

extern "C" {
__declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION *Section);
__declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION *Section);
__declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION *Section);
__declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION *Section);
}

class FCriticalLock {
public:
    FCriticalLock()
    {
        Section = new CRITICAL_SECTION;
        InitializeCriticalSection(Section);
    }
    ~FCriticalLock()
    {
        DeleteCriticalSection(Section);
        delete Section;
    }

    void Lock() { EnterCriticalSection(Section); }
    void Unlock() { LeaveCriticalSection(Section); }

    CRITICAL_SECTION *Section;
};

// Holds a lock for as long as the object lives.
class FScopeLock {
public:
    FScopeLock(FCriticalLock *InObject) : Object(InObject) { Object->Lock(); }
    ~FScopeLock() { Object->Unlock(); }

    FCriticalLock *Object;
};

#endif
