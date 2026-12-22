// versus_engine_loop_tick.cpp -- one frame of the launcher's main loop
//
// The loop object times each frame, drives the engine and the window manager, keeps the frame
// rate under the engine's limit and pumps the window messages. With RECORDMOVIE on the command
// line every frame lasts a thirtieth of a second and ends with a screen shot. The program does
// not name the class: FEngineLoop is an invented name.
#include "versus_build.h"
#include "versus_engine_stats.h"

typedef void *HANDLE;

struct LARGE_INTEGER {
    DWORD LowPart;
    INT HighPart;
};

struct POINT {
    INT x;
    INT y;
};

struct MSG {
    HANDLE hwnd;
    DWORD message;
    DWORD wParam;
    INT lParam;
    DWORD time;
    POINT pt;
};

enum { WM_QUIT = 0x12, PM_REMOVE = 1 };

extern "C" __declspec(dllimport) INT __stdcall QueryPerformanceCounter(LARGE_INTEGER *Count);
extern "C" __declspec(dllimport) void __stdcall Sleep(DWORD Milliseconds);
extern "C" __declspec(dllimport) INT __stdcall TranslateMessage(const MSG *Msg);
extern "C" __declspec(dllimport) INT __stdcall PeekMessageW(MSG *Msg, HANDLE Window, DWORD First,
                                                            DWORD Last, DWORD Remove);
extern "C" __declspec(dllimport) INT __stdcall PeekMessageA(MSG *Msg, HANDLE Window, DWORD First,
                                                            DWORD Last, DWORD Remove);
extern "C" __declspec(dllimport) INT __stdcall DispatchMessageW(const MSG *Msg);
extern "C" __declspec(dllimport) INT __stdcall DispatchMessageA(const MSG *Msg);

// The program is Unicode only. The ANSI half of each call is still compiled.
#define GUnicodeOS 1
#define TCHAR_CALL_OS(FuncW, FuncA) (GUnicodeOS ? (FuncW) : (FuncA))

inline INT PeekMessageX(MSG *Msg, HANDLE Window, DWORD First, DWORD Last, DWORD Remove)
{
    return TCHAR_CALL_OS(PeekMessageW(Msg, Window, First, Last, Remove),
                         PeekMessageA(Msg, Window, First, Last, Remove));
}

inline INT TranslateMessageX(const MSG *Msg)
{
    return TranslateMessage(Msg);
}

inline INT DispatchMessageX(const MSG *Msg)
{
    return TCHAR_CALL_OS(DispatchMessageW(Msg), DispatchMessageA(Msg));
}

// Core.Subsystem, with its frame function named.
class USubsystem : public UObject {
public:
    virtual ~USubsystem();
    virtual void Tick(FLOAT DeltaTime);     // +0x58
};

// Where text goes: a log, a console, a player.
class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, EName Event);
};

// A console command handler.
class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
};

// The script class names the two other bases: vfOut at +0x28 and vfExec at +0x2c.
class UPlayer : public UObject, public FOutputDevice, public FExec {
};

class UViewport : public UPlayer {
};

class UClient : public UObject {
public:
    BYTE                unk_28[0x2c - 0x28];
    TArray<UViewport *> Viewports;          // +0x2c
};

class UEngine : public USubsystem {
public:
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual FLOAT GetMaxTickRate();         // +0xa0

    BYTE     unk_28[0x30 - 0x28];
    UClient *Client;                        // +0x30
    BYTE     unk_34[0xa8 - 0x34];
    FLOAT    CurrentTickRate;               // +0xa8
};

class UWindowManager : public USubsystem {
};

extern UWindowManager *GWindowManager;
extern FOutputDevice *GLog;
extern UBOOL GIsRunning;
extern UBOOL GIsRequestingExit;
extern UBOOL GTimestamp;        // non-zero when the performance counter stands in for rdtsc
extern INT GFrameCounter;       // 0x10ccb43c, an invented name: goes up by one with every frame

DOUBLE appSeconds();

#pragma warning(disable : 4035)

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

inline void appSleep(FLOAT Seconds)
{
    Sleep((DWORD)(Seconds * 1000.0));
}

template<class T> inline T Max(const T A, const T B)
{
    return (A >= B) ? A : B;
}

class FEngineLoop {
public:
    void Tick();

    UEngine        *Engine;                 // +0x00
    UBOOL           PumpMessages;           // +0x04
    DWORD           ThreadId;               // +0x08
    HANDLE          Thread;                 // +0x0c
    DOUBLE          LastTime;               // +0x10
    DOUBLE          TickRateTime;           // +0x18, when CurrentTickRate was last set
    INT             TickRateFrames;         // +0x20, frames since then
    DWORD           LastCycles;             // +0x24
    INT             BenchFrame;             // +0x28
    INT             BenchStartFrame;        // +0x2c
    INT             BenchEndFrame;          // +0x30
    FLOAT           BenchTime;              // +0x34
    TArray<FString> FrameNames;             // +0x38
    TArray<INT>     FrameTimes;             // +0x44
    UBOOL           RecordMovie;            // +0x50
};

// FEngineLoop::Tick, 0x7ef0: runs one frame.
void FEngineLoop::Tick()
{
    if (!GIsRunning || GIsRequestingExit)
        return;
    GFrameCounter++;
    GStats.Clear();
    DOUBLE Now = appSeconds();
    FLOAT DeltaTime = Now - LastTime;
    if (RecordMovie) {
        Engine->Tick(1.f / 30.f);
        if (GWindowManager)
            GWindowManager->Tick(1.f / 30.f);
        if (BenchFrame < BenchEndFrame)
            BenchTime += DeltaTime;
        BenchFrame++;
    } else {
        Engine->Tick(DeltaTime);
        if (GWindowManager)
            GWindowManager->Tick(DeltaTime);
    }
    TickRateFrames++;
    LastTime = Now;
    if (TickRateTime + 1.0 < LastTime) {
        Engine->CurrentTickRate = TickRateFrames / (LastTime - TickRateTime);
        TickRateTime = LastTime;
        TickRateFrames = 0;
    }
    if (PumpMessages) {
        FLOAT MaxTickRate = Engine->GetMaxTickRate();
        if (MaxTickRate > 0.0) {
            FLOAT Delta = (1.0 / MaxTickRate) - (appSeconds() - LastTime);
            appSleep(Max(0.f, Delta));
        }
        if (PumpMessages) {
            MSG Msg;
            while (PeekMessageX(&Msg, 0, 0, 0, PM_REMOVE)) {
                if (Msg.message == WM_QUIT)
                    GIsRequestingExit = 1;
                TranslateMessageX(&Msg);
                DispatchMessageX(&Msg);
            }
        }
    }
    if (RecordMovie)
        Engine->Client->Viewports(0)->Exec(L"shot", *GLog);
    GStats.Integers.Current(GEngineStats.FrameTime) = appCycles() - LastCycles;
    LastCycles = appCycles();
}

// Scaffolding for the link, not part of the unit. The frame function leaves the alignment of its
// doubles to its caller when the link knows that every caller has an aligned stack. A function
// that takes a DOUBLE, called beside it, gives the caller here such a stack.
void Escape(void *Address);

void Restart(FEngineLoop *Loop, DOUBLE Time)
{
    Escape(Loop);
    Loop->LastTime = Time;
    Escape(Loop);
    Loop->TickRateTime = appSeconds() + Time;
    Escape(Loop);
}

void Driver_7ef0(FEngineLoop *Loop)
{
    Escape(&GIsRunning);
    Escape(&GIsRequestingExit);
    Escape(&GFrameCounter);
    Escape(&GWindowManager);
    Escape(&GTimestamp);
    Escape(&GStats);
    Escape(&GEngineStats);
    Escape(&GLog);
    DOUBLE Time = appSeconds();
    Restart(Loop, Time);
    Loop->Tick();
    Loop->Tick();
    Restart(Loop, Time);
}
