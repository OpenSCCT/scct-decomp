// versus_engine_loop_end.cpp -- the end of the launcher's main loop object
//
// The executable does not name the class: FEngineLoop is an invented name.
//
// Retail's unwind table has 39 states and 35 of them, 2 to 36, have nothing left to unwind: five
// objects inside one another, 19 more inside the innermost, one beside the second and two for
// each of the five on the way out. The original held a block of code that was compiled out.
#include "versus_build.h"
#include "unreal_types.h"

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

class FExec;

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    void Remove(INT Index, INT Count, INT ElementSize);
    // FAKEMATCH: the original has no __forceinline; the link expands it here in retail.
    __forceinline ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayMax = 0;
        ArrayNum = 0;
    }
};

template <class T> class TArray : public FArray {
public:
    // FAKEMATCH: the original has no __forceinline; the link expands it here in retail.
    __forceinline ~TArray()
    {
        INT Count = ArrayNum;
        for (INT i = 0; i < Count; i++)
            (&(*this)(i))->~T();
        Remove(0, Count, sizeof(T));
    }
    T &operator()(INT i) { return ((T *)Data)[i]; }
};

class FString : public TArray<TCHAR> {
public:
    FString(const TCHAR *In);
    ~FString();                                             // 0x48b0
    FString operator+(const TCHAR *Other) const;
};

// The log window; its command target is at 0x9c.
class WLog {
public:
    BYTE unk_0[0x9c];
    FExec *Exec;
};

extern WLog *GLogWindow;
extern FExec *GExec;
extern UBOOL GIsRunning;

// The loop object: the layout is that of its recorded constructor, 0x7c70.
class FEngineLoop {
public:
    ~FEngineLoop();

    BYTE unk_0[0x38];
    TArray<FString> FrameNames;
    TArray<INT> FrameTimes;
};

// FEngineLoop::~FEngineLoop: the engine no longer runs, and commands no longer reach it
FEngineLoop::~FEngineLoop()
{
    GIsRunning = 0;
    if (GLogWindow)
        GLogWindow->Exec = 0;
    GExec = 0;
    // FAKEMATCH: the original is a discarded block of unknown content with 35 exception states.
    // This one is invented to have as many, which sets the state numbers of the code below it.
    if (0) {
        FString First(L"");
        FString Second = First + L"" + L"" + L"" + L"";
        FString Third = Second + L"" + L"" + L"" + L"";
        FString Fourth = Third + L"" + L"" + L"" + L"";
        FString Fifth = Fourth + L"" + L"" + L"" + L"";
        Fifth + L"" + L"" + L"" + L"" + L"" + L"" + L"";
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_8150(FEngineLoop *Loop)
{
    Escape(&GLogWindow);
    Escape(&GIsRunning);
    Escape(&GExec);
    Loop->~FEngineLoop();
}
