// kernel32.h -- imports by DLL, with the handle types they take.
#ifndef CAMPAIGN_LIB_WIN32_KERNEL32_H
#define CAMPAIGN_LIB_WIN32_KERNEL32_H

// The Win32 object handle type, as winnt.h declares it.

typedef void* HANDLE;

// The Win32 LARGE_INTEGER union, as KERNEL32 declares it.

union _LARGE_INTEGER
{
    struct
    {
        unsigned long LowPart;
        long HighPart;
    } u;
    __int64 QuadPart;
};

typedef union _LARGE_INTEGER LARGE_INTEGER;

// A function imported from KERNEL32.dll. The retail import table names it CloseHandle.

extern "C" __declspec(dllimport) int __stdcall CloseHandle(HANDLE Object);

// A function imported from KERNEL32.dll. The retail import table names it CreateFileW.

#define GENERIC_READ 0x80000000
#define FILE_SHARE_READ 0x00000001
#define OPEN_EXISTING 3
#define FILE_FLAG_NO_BUFFERING 0x20000000
#define FILE_FLAG_OVERLAPPED 0x40000000
#define INVALID_HANDLE_VALUE ((HANDLE)-1)
struct _SECURITY_ATTRIBUTES;

extern "C" __declspec(dllimport) HANDLE __stdcall CreateFileW(
    const unsigned short* FileName,
    unsigned long DesiredAccess,
    unsigned long ShareMode,
    _SECURITY_ATTRIBUTES* SecurityAttributes,
    unsigned long CreationDisposition,
    unsigned long FlagsAndAttributes,
    HANDLE TemplateFile);

// The kernel32.dll import EnterCriticalSection.

struct _RTL_CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(
    _RTL_CRITICAL_SECTION* lpCriticalSection);

// The Win32 import ExitProcess (KERNEL32.dll), named by the import table.

extern "C" __declspec(dllimport) void __stdcall ExitProcess(unsigned int ExitCode);

// A function imported from KERNEL32.dll. The retail import table names it GetLocalTime.

struct _SYSTEMTIME
{
    unsigned short wYear;
    unsigned short wMonth;
    unsigned short wDayOfWeek;
    unsigned short wDay;
    unsigned short wHour;
    unsigned short wMinute;
    unsigned short wSecond;
    unsigned short wMilliseconds;
};

typedef struct _SYSTEMTIME SYSTEMTIME;
extern "C" __declspec(dllimport) void __stdcall GetLocalTime(SYSTEMTIME* Time);

// The kernel32.dll import LeaveCriticalSection.

extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(
    _RTL_CRITICAL_SECTION* lpCriticalSection);

// A function imported from KERNEL32.dll. The retail import table names it QueryPerformanceCounter.

extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(LARGE_INTEGER* Count);

// A function imported from KERNEL32.dll. The retail import table names it
// QueryPerformanceFrequency.

extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(LARGE_INTEGER* Frequency);

// A function imported from KERNEL32.dll. The retail import table names it ReadFile.

extern "C" __declspec(dllimport)
int __stdcall ReadFile(
    HANDLE File,
    void* Buffer,
    unsigned long BytesToRead,
    unsigned long* BytesRead,
    struct _OVERLAPPED* Overlapped);

// A function imported from KERNEL32.dll. The retail import table names it ReleaseMutex.

extern "C" __declspec(dllimport) int __stdcall ReleaseMutex(HANDLE Mutex);

// A function imported from KERNEL32.dll. The retail import table names it WaitForSingleObject.

#define WAIT_OBJECT_0 0

extern "C" __declspec(dllimport)
unsigned long __stdcall WaitForSingleObject(HANDLE Handle, unsigned long Milliseconds);

#endif
