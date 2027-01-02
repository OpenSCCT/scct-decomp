// platform_api.h -- the functions of Windows that the Quazal Net-Z library calls
#ifndef CAMPAIGN_QUAZAL_PLATFORM_API_H
#define CAMPAIGN_QUAZAL_PLATFORM_API_H

#include <stddef.h>

struct _RTL_CRITICAL_SECTION {
    void *DebugInfo;
    long LockCount;
    long RecursionCount;
    void *OwningThread;
    void *LockSemaphore;
    unsigned long SpinCount;
};

typedef struct _RTL_CRITICAL_SECTION CRITICAL_SECTION;
typedef void *HANDLE;

union _LARGE_INTEGER {
    struct {
        unsigned long LowPart;
        long HighPart;
    } u;
    __int64 QuadPart;
};

typedef union _LARGE_INTEGER LARGE_INTEGER;

extern "C" {

__declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int codePage, unsigned long flags, const char *text, int length,
                                                        wchar_t *wide, int wideLength);
__declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int codePage, unsigned long flags, const wchar_t *wide,
                                                        int wideLength, char *text, int length, const char *defaultChar,
                                                        int *usedDefaultChar);
__declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION *section);
__declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION *section);
__declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION *section);
__declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION *section);

__declspec(dllimport) int __stdcall QueryPerformanceCounter(LARGE_INTEGER *count);
__declspec(dllimport) int __stdcall QueryPerformanceFrequency(LARGE_INTEGER *frequency);
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
__declspec(dllimport) int __stdcall SetThreadPriority(HANDLE thread, int priority);
__declspec(dllimport) unsigned long __stdcall WaitForSingleObject(HANDLE object, unsigned long milliseconds);
__declspec(dllimport) unsigned long __stdcall GetLastError();
__declspec(dllimport) HANDLE __stdcall CreateEventA(void *attributes, int manualReset, int initialState, const char *name);
__declspec(dllimport) int __stdcall SetEvent(HANDLE event);
__declspec(dllimport) int __stdcall ResetEvent(HANDLE event);
__declspec(dllimport) int __stdcall CloseHandle(HANDLE object);
__declspec(dllimport) unsigned long __stdcall WaitForMultipleObjects(unsigned long count, const HANDLE *handles, int waitAll,
                                                                     unsigned long milliseconds);

// The thread functions of the C runtime.
unsigned int _beginthreadex(void *security, unsigned int stackSize, unsigned int (__stdcall *start)(void *), void *argument,
                            unsigned int flags, unsigned int *id);
void _endthreadex(unsigned int result);

} // extern "C"

enum { CP_ACP = 0, WAIT_TIMEOUT = 0x102, WAIT_FAILED = 0xffffffff };

#define INVALID_HANDLE_VALUE ((HANDLE)-1)

#endif // CAMPAIGN_QUAZAL_PLATFORM_API_H
