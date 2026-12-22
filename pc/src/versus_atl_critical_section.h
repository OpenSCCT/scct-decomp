/* versus_atl_critical_section.h -- ATL critical section wrapper */
#ifndef VERSUS_ATL_CRITICAL_SECTION_H
#define VERSUS_ATL_CRITICAL_SECTION_H

struct CRITICAL_SECTION {
    void *DebugInfo;
    long LockCount;
    long RecursionCount;
    void *OwningThread;
    void *LockSemaphore;
    unsigned long SpinCount;
};

struct GUID {
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

extern "C" {
__declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION *section);
__declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION *section);
}

class CComCriticalSection {
public:
    CComCriticalSection();
    long Init();
    long Lock();
    long Unlock() {
        LeaveCriticalSection(&Section);
        return 0;
    }
    long Term() {
        DeleteCriticalSection(&Section);
        return 0;
    }

    CRITICAL_SECTION Section;
};

/* Identifies the version of the library in the module structure. */
extern const GUID GUID_ATLVer70;

#endif
