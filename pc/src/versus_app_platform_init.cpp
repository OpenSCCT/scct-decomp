// versus_app_platform_init.cpp -- starting the engine core: settings, processor, clock
//
// Retail holds this function unoptimised: every local lives in the frame and every expression is
// evaluated through it.
#include "versus_build.h"
#include "unreal_types.h"

#define NULL 0
typedef void *HANDLE;

struct SYSTEM_INFO {
    DWORD dwOemId;
    DWORD dwPageSize;
    void *lpMinimumApplicationAddress;
    void *lpMaximumApplicationAddress;
    DWORD dwActiveProcessorMask;
    DWORD dwNumberOfProcessors;
    DWORD dwProcessorType;
    DWORD dwAllocationGranularity;
    unsigned short wProcessorLevel;
    unsigned short wProcessorRevision;
};

struct LARGE_INTEGER {
    DWORD LowPart;
    INT HighPart;
};

struct MEMORYSTATUS {
    DWORD dwLength;
    DWORD dwMemoryLoad;
    DWORD dwTotalPhys;
    DWORD dwAvailPhys;
    DWORD dwTotalPageFile;
    DWORD dwAvailPageFile;
    DWORD dwTotalVirtual;
    DWORD dwAvailVirtual;
};

extern "C" {
__declspec(dllimport) INT __stdcall SetConsoleCtrlHandler(INT(__stdcall *Handler)(DWORD), INT Add);
__declspec(dllimport) void __stdcall GetSystemInfo(SYSTEM_INFO *Info);
__declspec(dllimport) void __stdcall GlobalMemoryStatus(MEMORYSTATUS *Status);
__declspec(dllimport) INT __stdcall QueryPerformanceFrequency(LARGE_INTEGER *Frequency);
__declspec(dllimport) HANDLE __stdcall GetCurrentProcess();
__declspec(dllimport) INT __stdcall GetProcessWorkingSetSize(HANDLE Process, DWORD *Minimum,
                                                             DWORD *Maximum);
__declspec(dllimport) HANDLE __stdcall CreateThread(void *Attributes, DWORD StackSize,
                                                    DWORD(__stdcall *Start)(void *),
                                                    void *Parameter, DWORD Flags, DWORD *ThreadId);
__declspec(dllimport) INT __stdcall CloseHandle(HANDLE Object);
__declspec(dllimport) DWORD __stdcall timeBeginPeriod(DWORD Period);
__declspec(dllimport) DWORD __stdcall timeEndPeriod(DWORD Period);
__declspec(dllimport) DWORD __stdcall timeGetTime();
__declspec(dllimport) void __cdecl srand(DWORD Seed);
__declspec(dllimport) INT __cdecl time(INT *Time);
__declspec(dllimport) DOUBLE __cdecl floor(DOUBLE Value);
}

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

// FArray, TArray and FString: the destructors below are the ones retail keeps out of line at 0x48b0
// and 0xc4e0, byte for byte. They are inline, so the unoptimised function in this file still keeps
// a frame slot for each of their locals at every call. Retail has room for three words a call,
// which the element loop of TArray::Remove fills. The names of those locals are ours.
class FArray {
public:
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    void Remove(INT Index, INT Count, INT ElementSize);

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template<class T>
class TArray : public FArray {
public:
    ~TArray() { Remove(0, ArrayNum); }

    T &operator()(INT Index) { return ((T *)Data)[Index]; }

    void Remove(INT Index, INT Count)
    {
        INT End = Index + Count;
        for (INT i = Index; i < End; i++) {
            T *Item = &(*this)(i);
            Item->~T();
        }
        FArray::Remove(Index, Count, sizeof(T));
    }

    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
};

class FString : public TArray<TCHAR> {
public:
    ~FString() { Empty(); }
    const TCHAR *operator*() const;
    static FString Printf(const TCHAR *Format, ...);
};

enum EName { NAME_None = 0 };

class FName {
public:
    FName(EName Name);

    INT Index;
};

class UObject;

// Core.System: 0x84 bytes, the object that holds the settings of the engine core.
class USystem {
public:
    USystem();
    void *operator new(unsigned int Size, UObject *Outer, FName Name, DWORD Flags);

    BYTE unk_0[0x58];
    INT UsePerformanceCounter;
    BYTE unk_5c[0x68 - 0x5c];
    INT unk_68;
    BYTE unk_6c[0x78 - 0x6c];
    INT unk_78;
    BYTE unk_7c[0x84 - 0x7c];
};

extern UObject *GObjTransientPkg;

__forceinline UObject *GetTransientPackage()
{
    return GObjTransientPkg;
}

extern USystem *GSys;
extern UBOOL GIsBenchmarking;
extern DWORD GPageSize;
extern DWORD GProcessorCount;
extern TCHAR GMachineCPU[];
extern UBOOL GIsMMX;
extern UBOOL GIsSSE;
extern UBOOL GHasCMov;
extern UBOOL GTimestamp;
extern DOUBLE GSecondsPerCycle;
extern DWORD GPhysicalMemory;
extern DWORD GSharedTableThreadId;

void __stdcall UnnamedListAdd_1d1a0(INT Item);
INT __stdcall ConsoleControlHandler(DWORD Type);
DWORD __stdcall SharedTableThread(void *Parameter);
void ReadProcessorId(INT Function, DWORD *OutEax, DWORD *OutEbx, DWORD *OutEcx, DWORD *OutEdx);
INT appSprintf(TCHAR *Dest, const TCHAR *Format, ...);
FLOAT appSqrt(FLOAT Value);
DOUBLE Min(DOUBLE A, DOUBLE B);
UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FLOAT &Value);
const TCHAR *appCmdLine();
TCHAR *appStrcat(TCHAR *Dest, const TCHAR *Src);

// appRound, 0xf4d0. Its caller here keeps one word of locals for each call. The name is ours.
inline INT appRound(FLOAT Value)
{
    INT Result = (INT)floor(Value + 0.5f);
    return Result;
}

// The square root the clock loop spends its time on.
// FAKEMATCH: the original is an inline helper round appSqrt, 0x42d0, that stores its argument once.
__forceinline FLOAT SquareRoot(FLOAT Value)
{
    FLOAT Copy = Value;
    return appSqrt(Copy);
}

// FAKEMATCH: the original is an inline float truncation that stores its argument once.
__forceinline INT appTrunc(FLOAT Value)
{
    FLOAT Copy = Value;
    return (INT)Copy;
}

// A log line that this build compiles out: only a call of an empty function is left.
void NoLog();

// Everything around this function is optimised; this function is not.
#pragma optimize("", off)

// appPlatformInit: creates the settings object, names the processor, measures its clock and
// starts the shared table's thread.
void appPlatformInit()
{
    GSys = new (GetTransientPackage(), NAME_None, 0) USystem;
    GSys->unk_78 = GSys->unk_68;
    UnnamedListAdd_1d1a0((INT)GSys);

    SetConsoleCtrlHandler(ConsoleControlHandler, 1);

    if (GIsBenchmarking)
        srand(0);
    else
        srand(time(NULL));

    NoLog();
    NoLog();

    SYSTEM_INFO Info;
    GetSystemInfo(&Info);
    GPageSize = Info.dwPageSize;
    GProcessorCount = Info.dwNumberOfProcessors;
    NoLog();

    appSprintf(GMachineCPU, L"%sXBox CPU", Info.dwNumberOfProcessors > 1 ? L"SMP " : L"");
    try {
        DWORD A = 0, B = 0, C = 0, D = 0;
        ReadProcessorId(0, &A, &B, &C, &D);

        TCHAR CPUFeatures[256] = L"", Brand[13], *Model;
        Brand[0] = (char)B;
        Brand[1] = (char)(B >> 8);
        Brand[2] = (char)(B >> 16);
        Brand[3] = (char)(B >> 24);
        Brand[4] = (char)D;
        Brand[5] = (char)(D >> 8);
        Brand[6] = (char)(D >> 16);
        Brand[7] = (char)(D >> 24);
        Brand[8] = (char)C;
        Brand[9] = (char)(C >> 8);
        Brand[10] = (char)(C >> 16);
        Brand[11] = (char)(C >> 24);
        Brand[12] = 0;

        ReadProcessorId(1, &A, &B, &C, &D);
        switch ((A >> 8) & 15) {
        case 4:
            Model = L"486-class processor";
            break;
        case 5:
            Model = L"Pentium-class processor";
            break;
        case 6:
            Model = L"PentiumPro-class processor";
            break;
        case 7:
            Model = L"P7-class processor";
            break;
        default:
            Model = L"Unknown processor";
            break;
        }

        if (D & 0x00008000) {
            appStrcat(CPUFeatures, L" CMov");
            GHasCMov = 1;
        }
        if (D & 0x00000001)
            appStrcat(CPUFeatures, L" FPU");
        if (D & 0x00000010)
            appStrcat(CPUFeatures, L" RDTSC");
        if (D & 0x00000040)
            appStrcat(CPUFeatures, L" PAE");
        if (D & 0x00800000) {
            if (!ParseParam(appCmdLine(), L"NOMMX")) {
                appStrcat(CPUFeatures, L" MMX");
                GIsMMX = 1;
            }
        }
        if (D & 0x02000000) {
            if (!ParseParam(appCmdLine(), L"NOSSE")) {
                appStrcat(CPUFeatures, L" SSE");
                GIsSSE = 1;
            }
        }
        NoLog();
        NoLog();
        appSprintf(GMachineCPU, L"%s %s", Brand, Model);
    } catch (...) {
        NoLog();
        appSprintf(GMachineCPU, L"Unknown CPU");
    }

    {
        FLOAT CpuSpeed;
        try {
            LARGE_INTEGER Frequency;
            if (GSys->UsePerformanceCounter) {
                if (QueryPerformanceFrequency(&Frequency)) {
                    GSecondsPerCycle = 1.f / *(__int64 *)&Frequency;
                    GTimestamp = 1;
                } else {
                    GTimestamp = 0;
                }
            }

            if (!GTimestamp) {
                timeBeginPeriod(1);
                GSecondsPerCycle = 1.0;
                for (INT Pass = 0; Pass < 3; Pass++) {
                    DOUBLE FloatSum = 0.0, ClocksFirst, ClocksEnd;
                    DWORD MillisecondsNew;
                    INT Total = 0;
                    INT HighPartStart;
                    DWORD LowPartStart;
                    __asm {
                        rdtsc
                        mov HighPartStart, edx
                        mov LowPartStart, eax
                    }
                    DWORD MillisecondsStart = timeGetTime();
                    MillisecondsNew = MillisecondsStart;
                    while (MillisecondsNew - MillisecondsStart < 200) {
                        FloatSum += SquareRoot(FloatSum) + 3.14;
                        Total *= (appTrunc(FloatSum) + 555) / 13;
                        MillisecondsNew = timeGetTime();
                    }
                    INT HighPartEnd;
                    DWORD LowPartEnd;
                    __asm {
                        rdtsc
                        mov HighPartEnd, edx
                        mov LowPartEnd, eax
                    }
                    ClocksFirst = LowPartStart + ((__int64)HighPartStart << 32);
                    ClocksEnd = LowPartEnd + ((__int64)HighPartEnd << 32);
                    GSecondsPerCycle = Min(GSecondsPerCycle,
                                           1.0 / ((ClocksEnd - ClocksFirst) * 1000.0 /
                                                  (MillisecondsNew - MillisecondsStart)));
                }
                timeEndPeriod(1);
            }
            NoLog();
            appStrcat(GMachineCPU,
                      *FString::Printf(L" @ %d MHz", appRound(0.000001 / GSecondsPerCycle)));
        } catch (...) {
            NoLog();
            appStrcat(GMachineCPU, L" Unknown clock");
            GSecondsPerCycle = 1.0;
        }

        if (Parse(appCmdLine(), L"CPUSPEED=", CpuSpeed)) {
            GSecondsPerCycle = 0.000001 / CpuSpeed;
            NoLog();
            appStrcat(GMachineCPU,
                      *FString::Printf(L" @ %d MHz", appRound(0.000001 / GSecondsPerCycle)));
        }
    }

    {
        MEMORYSTATUS Memory;
        GlobalMemoryStatus(&Memory);
        GPhysicalMemory = Memory.dwTotalPhys;
        NoLog();
        appStrcat(GMachineCPU, *FString::Printf(L" with %dMB RAM", Memory.dwTotalPhys >> 20));
    }

    {
        DWORD MinimumSize = 0, MaximumSize = 0;
        GetProcessWorkingSetSize(GetCurrentProcess(), &MinimumSize, &MaximumSize);
        NoLog();
    }

    HANDLE Thread = CreateThread(NULL, 0x3000, SharedTableThread, NULL, 0, &GSharedTableThreadId);
    CloseHandle(Thread);
}

#pragma optimize("", on)

// Scaffolding for the link, not part of the unit. A driver that reaches several functions with
// double locals keeps its own stack aligned to eight bytes. The link then aligns the 64-bit
// temporaries of the function above, as it does in retail.
void DoubleUser1();
void DoubleUser2();
void DoubleUser3();
void Driver_e980()
{
    appPlatformInit();
    DoubleUser1();
    DoubleUser2();
    DoubleUser3();
}
