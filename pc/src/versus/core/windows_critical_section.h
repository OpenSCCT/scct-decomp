// windows_critical_section.h -- the Win32 critical section, whose members the system owns
#ifndef VERSUS_CORE_WINDOWS_CRITICAL_SECTION_H
#define VERSUS_CORE_WINDOWS_CRITICAL_SECTION_H

struct CRITICAL_SECTION {
    void *DebugInfo;
    long LockCount;
    long RecursionCount;
    void *OwningThread;
    void *LockSemaphore;
    unsigned long SpinCount;
};

#endif
