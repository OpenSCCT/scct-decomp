// versus_engine_loop_end.cpp -- the end of the launcher's main loop object
//
// The executable does not name the class: FEngineLoop is an invented name.
//
// The destructor holds the report of a benchmark run, which this program compiled out: retail's
// unwind table still has the block's 35 states, 2 to 36, with nothing left to unwind. The shipped
// editor keeps the block, behind a flag, at 0x10e447c0. Its states have the same tree. The block
// below is read from there: the texts are the editor's and the variables' names are ours. The name
// of the flag, a constant 0 in this program, is not known.
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_malloc.h"
#include "versus_core_globals.h"
#include "versus_object_globals.h"
#include "versus_window_globals.h"
#include "versus_core_output_device.h"
#include "versus_core_file_manager.h"

// The three tests in TArray::Remove are the shipped editor's, in its order (UnTemplate.h, lines 835
// to 837).
// FAKEMATCH: how this program compiled its assertions out is not established. The bytes need a call
// that does not return, which keeps the string destructor in the loop below a call.
__declspec(noreturn) void FailAssert(const char *Expression);
#define check(Expression) { if (0) FailAssert(#Expression); }

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    void Remove(INT Index, INT Count, INT ElementSize);
};

template <class T> class TArray : public FArray {
public:
    // FAKEMATCH: the original has no __forceinline; the link expands it here in retail.
    __forceinline ~TArray() { Remove(0, ArrayNum); }
    T &operator()(INT i) { return ((T *)Data)[i]; }
    void Remove(INT Index, INT Count)
    {
        check(Index >= 0);
        check(Index <= ArrayNum);
        check(Index + Count <= ArrayNum);
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
};

class FString : public TArray<TCHAR> {
public:
    FString(const FString &Other);
    FString(const TCHAR *In);
    ~FString()                                              // 0x48b0
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
    FString &operator=(const FString &Other);
    FString &operator=(const TCHAR *Other);
    FString &operator+=(const TCHAR *Text);
    FString &operator+=(const FString &Text) { return *this += *Text; }
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
    FString LeftChop(INT Count) const;                      // all but the last Count; name invented
    static FString __cdecl Printf(const TCHAR *Format, ...);
};

// What the compiled-out report uses. It leaves no code, so only the names and types matter here.
class UObject {
public:
    const TCHAR *GetPathName(UObject *StopOuter, TCHAR *Text) const;
};
class ULevel : public UObject {
};
class AActor {
public:
    virtual AActor *GetViewTarget();                        // slot 84 in the editor; name invented
    ULevel *XLevel;
};
class UViewport {
public:
    AActor *Actor;
};
class UClient {
public:
    TArray<UViewport *> Viewports;
};
class UEngine {
public:
    UClient *Client;
};
const TCHAR *appCmdLine();
UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FLOAT &Value);
void appSystemTime(INT &Year, INT &Month, INT &DayOfWeek, INT &Day, INT &Hour, INT &Min, INT &Sec,
                   INT &MSec);
UBOOL appSaveStringToFile(const FString &String, const TCHAR *Filename, FFileManager *FileManager);
UBOOL appLoadFileToString(FString &Result, const TCHAR *Filename, FFileManager *FileManager);
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);
INT appRand();
extern FFileManager *GFileManager;
// Four texts about the machine; the editor's start values are "No Label", "No OS", "No CPU" and
// "No Video". Names invented.
extern TCHAR GMachineLabel[], GMachineOS[], GMachineCPU[], GMachineVideo[];

#include "versus_window_terminals.h"

// The loop object: the layout is that of its recorded constructor, 0x7c70.
class FEngineLoop {
public:
    ~FEngineLoop();

    UEngine *Engine;
    BYTE unk_4[0x2c - 0x4];
    INT BenchStartFrame;
    INT BenchEndFrame;
    FLOAT BenchTime;
    TArray<FString> FrameNames;
    TArray<FLOAT> FrameTimes;                               // milliseconds
};

// FEngineLoop::~FEngineLoop: the engine no longer runs, and commands no longer reach it
FEngineLoop::~FEngineLoop()
{
    GIsRunning = 0;
    if (0) {
        INT NumFrames = BenchEndFrame - BenchStartFrame;
        UBOOL bOnlyLogLowFrames = ParseParam(appCmdLine(), L"ONLYLOGLOWFPS");
        FLOAT LowFrameTime = 100.f;
        FString MapName =
            Engine->Client->Viewports(0)->Actor->GetViewTarget()->XLevel->GetPathName(0, 0);
        MapName = MapName.LeftChop(8);
        INT Year, Month, DayOfWeek, Day, Hour, Min, Sec, MSec;
        appSystemTime(Year, Month, DayOfWeek, Day, Hour, Min, Sec, MSec);
        FString Date =
            FString::Printf(L"%i-%02i-%02i-%02i-%02i-%02i", Year, Month, Day, Hour, Min, Sec);
        FString Machine = FString::Printf(L"%s\r\n%s\r\n%s\r\n%s\r\n\r\n%s\r\n\r\n",
            GMachineLabel, GMachineOS, GMachineCPU, GMachineVideo, appCmdLine());
        FString Text(Machine);
        FString LowFrames(L"");
        if (bOnlyLogLowFrames) {
            INT NumLowFrames = 0;
            for (INT i = 1; i < NumFrames; i++) {
                if (FrameTimes(i) > LowFrameTime)
                    NumLowFrames++;
            }
            LowFrames = FString::Printf(L"High frametimes: %i / %i == %f percent \r\n\r\n",
                NumLowFrames, NumFrames, 100.f * NumLowFrames / NumFrames);
            Text += *LowFrames;
        }

        FLOAT MinRate = 1000.f;
        FLOAT MaxRate = 0.f;
        FLOAT Score = 0.f;
        FLOAT Average = NumFrames / BenchTime;
        FLOAT RateLimit = 0.f;
        Parse(appCmdLine(), L"MAXFPS=", RateLimit);
        if (RateLimit <= 0.f)
            RateLimit = 10000.f;
        FLOAT MinFrameTime = 1000.f / RateLimit;
        for (INT i = 1; i < NumFrames; i++) {
            FLOAT Rate = 1000.f / FrameTimes(i);
            if (Rate < MinRate)
                MinRate = Rate;
            if (Rate > MaxRate)
                MaxRate = Rate;
            Score += FrameTimes(i) < MinFrameTime ? MinFrameTime : FrameTimes(i);
        }
        Score = NumFrames / Score * 1000.f;
        INT Random = appRand();
        for (INT i = 0; i < NumFrames; i++) {
            if (bOnlyLogLowFrames && i) {
                if (FrameTimes(i) > LowFrameTime)
                    Text += FrameNames(i);
            } else
                Text += FrameNames(i);
        }

        TCHAR Filename[1024];
        appSprintf(Filename, L"..\\Benchmark\\CSVs\\stats-%s.csv", *Date);
        appSaveStringToFile(Text, Filename, GFileManager);

        Text = L"";
        appLoadFileToString(Text, L"..\\Benchmark\\benchmark.log", GFileManager);
        Text += FString::Printf(L"%f / %f / %f fps -- Score = %f        rand[%i]\r\n",
            MinRate, Average, MaxRate, Score, Random);
        appSaveStringToFile(Text, L"..\\Benchmark\\benchmark.log", GFileManager);

        Text = Machine;
        if (bOnlyLogLowFrames)
            Text += LowFrames;
        Text += FString::Printf(L"%f / %f / %f fps         rand[%i]\r\nScore = %f\r\n",
            MinRate, Average, MaxRate, Random, Score);
        appSaveStringToFile(Text, *FString::Printf(L"..\\Benchmark\\Results\\avgfps-%s.log", *Date),
            GFileManager);

        Text = L"";
        appLoadFileToString(Text, L"..\\Benchmark\\lowframerate.log", GFileManager);
        Text += FString::Printf(L"%s\r\n%f / %f / %f fps\r\nScore = %f\r\n%s\r\n",
            *MapName, MinRate, Average, MaxRate, Score, *LowFrames);
        appSaveStringToFile(Text, L"..\\Benchmark\\lowframerate.log", GFileManager);

        if (ParseParam(appCmdLine(), L"UPT")) {
            Text = FString::Printf(L"%f", Average);
            appSaveStringToFile(Text, L"dummy.ben", GFileManager);
        }

        GLog->Flush();
        GFileManager->Copy(*FString::Printf(L"..\\Benchmark\\Logs\\ut2003-%s.log", *Date),
            L"ut2003.log", 1, 0, 0, 0, 0);
    }
    if (GLogWindow)
        GLogWindow->Exec = 0;
    GExec = 0;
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
