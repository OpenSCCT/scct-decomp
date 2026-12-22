// versus_engine_loop_constructor.cpp -- sets up the launcher's main loop
//
// The program does not name the class: FEngineLoop is an invented name, with the member names of
// versus_engine_loop_tick.cpp. SECONDS= on the command line times a run of that many seconds at
// thirty frames a second.
#include "versus_malloc.h"

typedef void *HANDLE;

struct LARGE_INTEGER {
    DWORD LowPart;
    INT HighPart;
};

extern "C" __declspec(dllimport) DWORD __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) HANDLE __stdcall GetCurrentThread();
extern "C" __declspec(dllimport) INT __stdcall QueryPerformanceCounter(LARGE_INTEGER *Count);
extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
extern "C" __declspec(dllimport) INT __cdecl _wtoi(const TCHAR *Text);
extern "C" __declspec(dllimport) INT __cdecl _wcsnicmp(const TCHAR *First, const TCHAR *Second,
                                                       unsigned int Count);

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray();                                              // 0x45d0
    INT Add(INT Count, INT ElementSize);                    // 0x44e0
    void Remove(INT Index, INT Count, INT ElementSize);

    void Realloc(INT ElementSize)
    {
        if (Data == 0)
            Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
        else
            Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
    }
};

template<class T> class TArray : public FArray {
public:
    TArray() {}
    ~TArray();

    INT Add(INT Count) { return FArray::Add(Count, sizeof(T)); }

    INT AddOne()
    {
        INT Index = ArrayNum;
        if ((ArrayNum += 1) > ArrayMax) {
            ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
            Realloc(sizeof(T));
        }
        return Index;
    }

    T &operator()(INT i) { return ((T *)Data)[i]; }
};

template<class T> TArray<T>::~TArray()
{
    Remove(0, ArrayNum, sizeof(T));
}

class FString : public TArray<TCHAR> {
public:
    FString(const TCHAR *In);                               // 0x46c0
};

template<class T> inline void *operator new(unsigned int Size, TArray<T> &Array)
{
    INT Index = Array.AddOne();
    return &Array(Index);
}

// A console command handler.
class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Cmd, class FOutputDevice &Ar);
};

// The engine object; its command handler follows the object's own 0x28 bytes.
class UEngineObject {
public:
    virtual ~UEngineObject();
    BYTE unk_4[0x24];
};

class UEngine : public UEngineObject, public FExec {
};

// The log window; its command target is at 0x9c.
class WLog {
public:
    BYTE unk_0[0x9c];
    FExec *Exec;
};

extern WLog *GLogWindow;
extern UBOOL GIsRunning;
extern UBOOL GTimestamp;        // non-zero when the performance counter stands in for rdtsc
extern TCHAR GCmdLine[];

DOUBLE appSeconds();
const TCHAR *appStrfind(const TCHAR *Str, const TCHAR *Find);

inline const TCHAR *appCmdLine()
{
    return GCmdLine;
}

// The low word of the clock.
inline DWORD appCycles()
{
    if (GTimestamp) {
        LARGE_INTEGER Cycles;
        QueryPerformanceCounter(&Cycles);
        return Cycles.LowPart;
    }
    __asm rdtsc
}

inline UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, INT &Value)
{
    const TCHAR *Temp = appStrfind(Stream, Match);
    if (Temp == 0)
        return 0;
    Temp += wcslen(Match);
    Value = _wtoi(Temp);
    return 1;
}

inline UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param)
{
    const TCHAR *Start = Stream;
    if (*Stream) {
        while ((Start = appStrfind(Start + 1, Param)) != 0) {
            if (Start > Stream && (Start[-1] == '-' || Start[-1] == '/'))
                return 1;
        }
    }
    return 0;
}

class FEngineLoop {
public:
    FEngineLoop(UEngine *InEngine, UBOOL InPumpMessages);

    UEngine *Engine;                                        // 0x00
    UBOOL PumpMessages;                                     // 0x04
    DWORD ThreadId;                                         // 0x08
    HANDLE Thread;                                          // 0x0c
    DOUBLE LastTime;                                        // 0x10
    DOUBLE TickRateTime;                                    // 0x18
    INT TickRateFrames;                                     // 0x20
    DWORD LastCycles;                                       // 0x24
    INT BenchFrame;                                         // 0x28
    INT BenchStartFrame;                                    // 0x2c
    INT BenchEndFrame;                                      // 0x30
    FLOAT BenchTime;                                        // 0x34
    TArray<FString> FrameNames;                             // 0x38
    TArray<INT> FrameTimes;                                 // 0x44
    UBOOL RecordMovie;                                      // 0x50
};

// FEngineLoop::FEngineLoop
FEngineLoop::FEngineLoop(UEngine *InEngine, UBOOL InPumpMessages)
    : Engine(InEngine), PumpMessages(InPumpMessages)
{
    if (GLogWindow)
        GLogWindow->Exec = Engine;
    GIsRunning = 1;
    ThreadId = GetCurrentThreadId();
    Thread = GetCurrentThread();
    LastTime = appSeconds();
    TickRateTime = LastTime;
    TickRateFrames = 0;
    BenchFrame = 0;
    BenchStartFrame = 10;
    BenchTime = 0;
    BenchEndFrame = 0;
    Parse(appCmdLine(), L"SECONDS=", BenchEndFrame);
    BenchEndFrame *= 30;
    for (INT i = 0; i < BenchEndFrame - BenchStartFrame + 1; i++)
        new(FrameNames) FString(L"");
    if (BenchEndFrame)
        FrameTimes.Add(BenchEndFrame - BenchStartFrame + 1);
    LastCycles = appCycles();
    RecordMovie = ParseParam(appCmdLine(), L"RECORDMOVIE");
}

// appStrfind (0x11f90), linked in with the constructor above: the first word of a text that starts
// with another text, ignoring case.
const TCHAR *appStrfind(const TCHAR *Str, const TCHAR *Find)
{
    UBOOL Alnum = 0;
    TCHAR f = (*Find < 'a' || *Find > 'z') ? (*Find) : (*Find + 'A' - 'a');
    INT Length = (INT)wcslen(Find++) - 1;
    TCHAR c = *Str++;
    while (c) {
        if (c >= 'a' && c <= 'z')
            c += 'A' - 'a';
        if (!Alnum && c == f && !_wcsnicmp(Str, Find, Length))
            return Str - 1;
        Alnum = (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
        c = *Str++;
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *Pointer);

inline void *operator new(unsigned int, void *Memory) { return Memory; }

FEngineLoop *Driver_EngineLoop(void *Memory, UEngine *Engine, UBOOL Pump)
{
    Escape(&GMalloc);
    Escape(&GLogWindow);
    Escape(&GIsRunning);
    Escape(&GTimestamp);
    Escape(GCmdLine);
    return new(Memory) FEngineLoop(Engine, Pump);
}

void Driver_FrameTimes(TArray<INT> *First, TArray<INT> *Second)
{
    First->~TArray();
    Second->~TArray();
}
