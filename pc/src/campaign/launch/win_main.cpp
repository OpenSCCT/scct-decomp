// win_main.cpp -- the program's entry point and its main loop
//
// The function names are those of the same functions in Versus where there are such. The globals that no record names
// have invented names, most after their use here.
#include "native_classes.h"
#include "../core/app_exit.h"
#include "../core/app_text.h"
#include "../core/cycle_seconds.h"
#include "../core/file_manager.h"
#include "../core/lazy_array.h"
#include "../core/malloc_windows.h"
#include "../core/output_device_file.h"
#include "../core/program_state.h"
#include "../core/target_platform.h"
#include "../engine/editor_globals.h"
#include "../window/crash_box.h"
#include "../window/terminal.h"
#include "../window/window_manager.h"

extern "C" {
__declspec(dllimport) TCHAR *__stdcall GetCommandLineW();
__declspec(dllimport) UINT __stdcall SetErrorMode(UINT Mode);
__declspec(dllimport) HWND __stdcall FindWindowExW(HWND, HWND, const TCHAR *, const TCHAR *);
__declspec(dllimport) HWND __stdcall FindWindowExA(HWND, HWND, const ANSICHAR *, const ANSICHAR *);
__declspec(dllimport) HANDLE __stdcall GetPropW(HWND, const TCHAR *);
__declspec(dllimport) HANDLE __stdcall GetPropA(HWND, const ANSICHAR *);
__declspec(dllimport) BOOL __stdcall SetPropW(HWND, const TCHAR *, HANDLE);
__declspec(dllimport) BOOL __stdcall SetPropA(HWND, const ANSICHAR *, HANDLE);
__declspec(dllimport) HANDLE __stdcall RemovePropW(HWND, const TCHAR *);
__declspec(dllimport) HANDLE __stdcall RemovePropA(HWND, const ANSICHAR *);
__declspec(dllimport) BOOL __stdcall PostThreadMessageW(DWORD, UINT, WPARAM, LPARAM);
__declspec(dllimport) BOOL __stdcall PostThreadMessageA(DWORD, UINT, WPARAM, LPARAM);
__declspec(dllimport) BOOL __stdcall PeekMessageW(MSG *, HWND, UINT, UINT, UINT);
__declspec(dllimport) BOOL __stdcall PeekMessageA(MSG *, HWND, UINT, UINT, UINT);
__declspec(dllimport) BOOL __stdcall TranslateMessage(const MSG *);
__declspec(dllimport) LRESULT __stdcall DispatchMessageW(const MSG *);
__declspec(dllimport) LRESULT __stdcall DispatchMessageA(const MSG *);
__declspec(dllimport) HWND __stdcall GetForegroundWindow();
__declspec(dllimport) DWORD __stdcall GetWindowThreadProcessId(HWND, DWORD *);
__declspec(dllimport) DWORD __stdcall GetCurrentThreadId();
__declspec(dllimport) HANDLE __stdcall GetCurrentThread();
__declspec(dllimport) BOOL __stdcall SetThreadPriority(HANDLE, int);
__declspec(dllimport) void __stdcall Sleep(DWORD);
__declspec(dllimport) BOOL __stdcall PathAppendW(TCHAR *, const TCHAR *);
}

#define SEM_FAILCRITICALERRORS 1
#define WM_QUIT 0x0012
#define PM_REMOVE 1
#define SW_SHOW 5
#define CSIDL_LOCAL_APPDATA 0x1c
#define MAX_PATH 260
#define THREAD_PRIORITY_NORMAL 0
#define THREAD_PRIORITY_BELOW_NORMAL (-1)

#define FindWindowExX(Parent, After, Class, Title) \
    WINDOW_CALL(FindWindowExW(Parent, After, Class, Title), FindWindowExA(Parent, After, TCHAR_TO_ANSI(Class), Title))
#define GetPropX(Window, Name) WINDOW_CALL(GetPropW(Window, Name), GetPropA(Window, TCHAR_TO_ANSI(Name)))
#define SetPropX(Window, Name, Data) \
    WINDOW_CALL(SetPropW(Window, Name, Data), SetPropA(Window, TCHAR_TO_ANSI(Name), Data))
#define RemovePropX(Window, Name) WINDOW_CALL(RemovePropW(Window, Name), RemovePropA(Window, TCHAR_TO_ANSI(Name)))
#define PostThreadMessageX(Thread, Message, wParam, lParam) \
    WINDOW_CALL(PostThreadMessageW(Thread, Message, wParam, lParam), \
        PostThreadMessageA(Thread, Message, wParam, lParam))
#define PeekMessageX(Message, Window, First, Last, Remove) \
    WINDOW_CALL(PeekMessageW(Message, Window, First, Last, Remove), PeekMessageA(Message, Window, First, Last, Remove))
#define DispatchMessageX(Message) WINDOW_CALL(DispatchMessageW(Message), DispatchMessageA(Message))

// VIEW: part of FGameFlow, to be joined with engine/game_flow_screens.h
class FGameFlow {
public:
    FGameFlow();                                            // 0x1ca00
    virtual ~FGameFlow();
    virtual void Exit();                                    // 1
    virtual void Reset(UBOOL bAll);                         // 2
    virtual void SetEngine(UGameEngine *InEngine);          // 3
    virtual void VirtualSlot4(INT Option);
    virtual void Tick(INT NewState, const TCHAR *NewURL);   // 5

    BYTE unk_4[0x104];
};

// VIEW: part of UInput, to be joined with input/input.h. Slot 46 is UInput::EndFrame, whose parameter is an INT there.
class UInputFrames : public USubsystem {
public:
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
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void EndFrame(FLOAT Seconds);                   // slot 46
};

// VIEW: part of UEngine, to be joined with engine/engine.h. The name is invented.
class UOnlineEngine : public UEngine {
public:
    void SetOnlineGame(UBOOL bInOnline);                    // 0x139dd0
};

// Finds a native function by its name in the table of one class.
typedef void *(*NativeLookup)(const ANSICHAR *Name);

void *FindUObjectNative(const ANSICHAR *Name);                          // 0x3ed830
void *FindUCommandletNative(const ANSICHAR *Name);                      // 0x3ed880
void *FindAActorNative(const ANSICHAR *Name);                           // 0x8d990
void *FindALevelInfoNative(const ANSICHAR *Name);                       // 0x8d9e0
void *FindAZoneInfoNative(const ANSICHAR *Name);                        // 0x8da30
void *FindAControllerNative(const ANSICHAR *Name);                      // 0x8dad0
void *FindAPlayerControllerNative(const ANSICHAR *Name);                // 0x8db20
void *FindUCanvasNative(const ANSICHAR *Name);                          // 0x148aa0
void *FindUInteractionMasterNative(const ANSICHAR *Name);               // 0x10c870
void *FindAProjectorNative(const ANSICHAR *Name);                       // 0x85b30
void *FindAVolumeNative(const ANSICHAR *Name);                          // 0x8db70
void *FindUParticleEmitterNative(const ANSICHAR *Name);                 // 0x11c000
void *FindAHUDNative(const ANSICHAR *Name);                             // 0x8da80
void *FindUInteractionNative(const ANSICHAR *Name);                     // 0x10b460
void *FindAEmitterNative(const ANSICHAR *Name);                         // 0xa45a0
void *FindUSCMagmaInteractionNative(const ANSICHAR *Name);              // 0x10d6f0
void *FindUSCMagmaInteractionPREGameNative(const ANSICHAR *Name);       // 0x220760
void *FindUSCMagmaInteractionSPGameNative(const ANSICHAR *Name);        // 0x21fd50
void *FindUSCMagmaInteractionMPGameNative(const ANSICHAR *Name);        // 0x220e90

extern NativeLookup GNativeLookups[32];         // 0x11312338

class FConfigCache;

// VIEW: part of FFileManagerWindows, to be joined with a header of its own
class FFileManagerWindows : public FFileManagerGeneric {
public:
    virtual FArchive *CreateFileReader(const TCHAR *Filename, DWORD Flags, FOutputDevice *Error);
    virtual FArchive *CreateFileWriter(const TCHAR *Filename, DWORD Flags, FOutputDevice *Error);
    virtual INT FileSize(const TCHAR *Filename);
    virtual UBOOL Delete(const TCHAR *Filename, UBOOL RequireExists, UBOOL EvenReadOnly);
    virtual UBOOL Copy(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace, UBOOL EvenIfReadOnly, UBOOL Attributes,
        FileCopyProgress Progress, INT Unused);
    virtual UBOOL Move(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace, UBOOL EvenIfReadOnly, UBOOL Attributes);
    virtual unsigned __int64 GetFileTime(const TCHAR *Filename);
    virtual INT VirtualSlot9(INT);
    virtual INT VirtualSlot10(INT, INT);
    virtual UBOOL MakeDirectory(const TCHAR *Path, UBOOL Tree);
    virtual UBOOL DeleteDirectory(const TCHAR *Path, UBOOL RequireExists, UBOOL Tree);
    virtual TArray<FString> FindFiles(const TCHAR *Filename, UBOOL Files, UBOOL Directories);
    virtual UBOOL SetDefaultDirectory(const TCHAR *Filename);
    virtual FString GetDefaultDirectory();
};

// VIEW: part of the device that takes warnings, to be joined with a header of its own. The name is invented after
// FFeedbackContext of Versus.
class FFeedbackContextWindows {
    DWORD unk_0[6];
};

extern FMallocWindows GMallocWindows;           // 0x1118ff60
extern FOutputDeviceFile GLogFile;              // 0x111b0608
extern FOutputDeviceWindowsError GErrorWindows; // 0x111b0e18
extern FFeedbackContextWindows GWarnWindows;    // 0x111b0e24
extern FFileManagerWindows GFileManagerWindows; // 0x111b0e3c
extern DWORD GExitObject;                       // 0x111f3320
extern FFileManager *GWindowsFileManager;       // 0x111c88ac
extern INT *GShowCommand;                       // 0x112327dc
extern UBOOL GIsRunning;                        // 0x112327b4
extern UBOOL GFixedFrameTime;                   // 0x112327d8
extern UBOOL GStartsVersus;                     // 0x112327f0
extern FGameFlow *GGameFlow;                    // 0x111fa2c8
extern DWORD GUnk_111f2d18;                     // 0x111f2d18, the thread of the splash screen
extern FLOAT GFixedFrameSeconds;                // 0x111c8b5c
extern FLOAT GMaxFrameSeconds;                  // 0x111b0e50
extern FLOAT GMinFrameSeconds;                  // 0x111b0e54
extern UBOOL GWasInForeground;                  // 0x111b0e4c
extern UBOOL GPumpMessages;                     // 0x111f3338
extern UBOOL GIsWritingVideo;                  // 0x111fa62c
extern UBOOL GCoopFramesOff;                   // 0x111f55c0, a guess
extern FExec *GExec;                            // 0x11230568

FConfigCache *CreateConfigCache();              // 0x24610
void appInit(const TCHAR *InPackage, const TCHAR *InCmdLine, FMalloc *InMalloc, FOutputDevice *InLog,
    FOutputDeviceWindowsError *InError, FFeedbackContextWindows *InWarn, FFileManager *InFileManager,
    FConfigCache *(*ConfigFactory)(), UBOOL bRequireConfig, DWORD *ExitObject);     // 0x3d0650
void appGetSpecialFolder(TCHAR *Path, INT Folder);          // 0x3d0f40
void appGetWindowsProfileFolder(TCHAR *Path);               // 0x3d2320
void appExit();                                 // 0x3ccc50
void appPreExit();                              // 0x3cdd10
void StartPhysics();                            // 0x1783a0
void StopPhysics();                             // 0x177e20
void RegisterEventNames();                      // 0x335190
void RegisterAIEventNames();                    // 0x5b3f0
void RegisterIngredientEventNames();            // 0x37f2e0
void RegisterMenuEventNames();                  // 0x221450
void InitSplash(const TCHAR *Filename);         // 0x7920
void InitEngine(UEngine *&Engine);              // 0x216e0
// Functions of the main loop. All names are invented.
UBOOL Unk_1095f180();                           // 0x5f180
FLOAT GetCoopFrameTime();                       // 0x5ba40
void SaveChangedPackages(UEngine *Engine);      // 0xbc20, asks for each package of the editor
void WriteVideoFrame(UEngine *Engine);          // 0x1751a0, the next picture of an AVI file
void EndCoopFrame();                            // 0x5df70
UBOOL CheckCoopFrame();                         // 0x64490, 0 when the two games have come apart

// DeleteSettingsAfterCrash: throws the settings away when the last run left its file Running.ini behind, as it did not
// end well then. The name is invented.
static void DeleteSettingsAfterCrash(FFileManager *FileManager)
{
    TCHAR Path[MAX_PATH] = { 0 };
    appGetSpecialFolder(Path, CSIDL_LOCAL_APPDATA);
    PathAppendW(Path, L"Running.ini");
    FileManager->Init(1);
    FileManager->SetDefaultDirectory(appBaseDir());
    INT Unused = 0;     // the original passes its address where the function takes a number
    if (FileManager->FileExists(Path, (INT)&Unused)) {
        TCHAR Folder[MAX_PATH] = { 0 };
        appGetWindowsProfileFolder(Folder);
        appStrcpy(Path, Folder);
        PathAppendW(Path, L"SplinterCell3.ini");
        FileManager->Delete(Path, 0, 0);
    }
}

// MainLoop: runs the engine until the program is told to end. The name is that of Versus.
static void MainLoop(UEngine *Engine)
{
    if (GLogWindow)
        GLogWindow->Exec = Engine;
    if (Engine->IsOnlineGame() || Engine->bRecordReplay)
        Unk_1095f180();
    GIsRunning = 1;
    DWORD ThreadId = GetCurrentThreadId();
    HANDLE Thread = GetCurrentThread();
    DOUBLE OldTime = Engine->GetSeconds();
    DOUBLE SecondStartTime = OldTime;
    INT TickCount = 0;
    while (GIsRunning && !GIsRequestingExit) {
        DOUBLE CurrentTime = Engine->GetSeconds();
        FLOAT DeltaTime = CurrentTime - OldTime;
        if (Engine->IsOnlineGame() || Engine->bRecordReplay)
            DeltaTime = GetCoopFrameTime();
        FLOAT MinTime, MaxTime;
        if (GFixedFrameTime) {
            MaxTime = MinTime = GFixedFrameSeconds;
        } else {
            MinTime = GMinFrameSeconds;
            MaxTime = GMaxFrameSeconds;
        }
        if (Engine->Client->Viewports.Num() && Engine->Client->Viewports(0)->Input->HasRecording()) {
            Engine->Client->Viewports(0)->Input->SerializeRecorded(&DeltaTime);
        } else if (!Engine->IsOnlineGame()) {
            if (DeltaTime < MinTime) {
                do {
                    CurrentTime = Engine->GetSeconds();
                    DeltaTime = CurrentTime - OldTime;
                    appSleep(0);
                } while (DeltaTime < MinTime);
                DeltaTime = MinTime;
            } else if (DeltaTime > MaxTime) {
                DeltaTime = MaxTime;
            }
        }
        Engine->Tick(DeltaTime);
        if (GWindowManager)
            GWindowManager->Tick(DeltaTime);
        OldTime = CurrentTime;
        TickCount++;
        if (OldTime > SecondStartTime + 1) {
            Engine->CurrentTickRate = (FLOAT)TickCount / (OldTime - SecondStartTime);
            SecondStartTime = OldTime;
            TickCount = 0;
        }
        FLOAT MaxTickRate = Engine->GetMaxTickRate();
        if (MaxTickRate > 0.0) {
            FLOAT Delta = 1.0 / MaxTickRate - (Engine->GetSeconds() - OldTime);
            appSleep(Max(0.f, Delta));
        }
        if (Engine->Client->Viewports.Num())
            Engine->Client->Viewports(0)->Input->PlayRecordedStep();
        MSG Message;
        while (PeekMessageX(&Message, 0, 0, 0, PM_REMOVE) || GPumpMessages) {
            if (Message.message == WM_QUIT) {
                if (GIsEditor)
                    SaveChangedPackages(Engine);
                GIsRequestingExit = 1;
            }
            TranslateMessage(&Message);
            DispatchMessageX(&Message);
        }
        if (GIsWritingVideo)
            WriteVideoFrame(Engine);
        if (GIsEditor) {
            UBOOL bInForeground = GetWindowThreadProcessId(GetForegroundWindow(), 0) == ThreadId;
            if (GWasInForeground) {
                if (!bInForeground) {
                    SetThreadPriority(Thread, THREAD_PRIORITY_BELOW_NORMAL);
                    Sleep(0);
                }
            } else if (bInForeground) {
                SetThreadPriority(Thread, THREAD_PRIORITY_NORMAL);
            } else {
                Sleep(0);
            }
            GWasInForeground = bInForeground;
        }
        if (Engine->Client->Viewports.Num())
            ((UInputFrames *)Engine->Client->Viewports(0)->Input)->EndFrame(CurrentTime);
        if ((Engine->IsOnlineGame() || Engine->bRecordReplay) && !GCoopFramesOff) {
            EndCoopFrame();
            if (!CheckCoopFrame())
                ((UOnlineEngine *)Engine)->SetOnlineGame(0);
        }
    }
    GIsRunning = 0;
    if (GLogWindow)
        GLogWindow->Exec = 0;
    GExec = 0;
}

// Makes the engine object and its client and starts them. WinMain contains the code of this function. The name is
// invented.
static __forceinline UEngine *CreateEngine(URenderDevice *RenderDevice)
{
    UClass *EngineClass;
    if (!GIsEditor)
        EngineClass = UObject::StaticLoadClass(UGameEngine::StaticClass(), 0, L"ini:Engine.Engine.GameEngine", 0, 1, 0);
    else
        EngineClass = UObject::StaticLoadClass(UEngine::StaticClass(), 0, L"ini:Engine.Engine.EditorEngine", 0, 1, 0);
    GEngine = ConstructObject<UEngine>(EngineClass);
    UEngine *Engine = GEngine;
    GEngine->GRenDev = RenderDevice;
    UClass *ClientClass = UObject::StaticLoadClass(UClient::StaticClass(), 0,
        L"ini:Engine.Engine.ViewportManager", 0, 1, 0);
    GEngine->Client = ConstructObject<UClient>(ClientClass);
    GEngine->Client->Init(GEngine);
    InitEngine(Engine);
    return Engine;
}

// WinMain: starts the core, the splash screen, the log and the engine, runs the main loop and shuts everything down.
// The name is fixed by Windows.
extern "C" INT __stdcall WinMain(HINSTANCE hInInstance, HINSTANCE hPrevInstance, ANSICHAR *, INT nCmdShow)
{
    GShowCommand = &nCmdShow;
    GIsStarted = 1;
    hInstance = hInInstance;
    const TCHAR *CmdLine = GetCommandLineW();
    SetErrorMode(SEM_FAILCRITICALERRORS);
    GTargetPlatform = TP_Windows;

    // Looks for the log window of another copy. What it finds has no effect.
    if (!appStrfind(CmdLine, L"NewWindow") && !appStrfind(CmdLine, L"changevideo")
            && !appStrfind(CmdLine, L"TestRenDev")) {
        TCHAR ClassName[256];
        MAKE_WINDOW_CLASS_NAME(ClassName, L"WLog");
        HWND Window = 0;
        for (;;) {
            Window = FindWindowExX(Window, 0, ClassName, 0);
            if (!Window)
                break;
            GetPropX(Window, L"IsBrowser");
        }
    }

    INT Index = 0;
    while (Index < ARRAY_COUNT(GNativeLookups))
        GNativeLookups[Index++] = 0;
    GNativeLookups[0] = FindUObjectNative;
    GNativeLookups[1] = FindUCommandletNative;
    GNativeLookups[2] = FindAActorNative;
    GNativeLookups[3] = FindALevelInfoNative;
    GNativeLookups[5] = FindAZoneInfoNative;
    GNativeLookups[9] = FindAControllerNative;
    GNativeLookups[10] = FindAPlayerControllerNative;
    GNativeLookups[11] = FindUCanvasNative;
    GNativeLookups[12] = FindUInteractionMasterNative;
    GNativeLookups[13] = FindAProjectorNative;
    GNativeLookups[14] = FindAVolumeNative;
    GNativeLookups[15] = FindUParticleEmitterNative;
    GNativeLookups[16] = FindAHUDNative;
    GNativeLookups[19] = FindUInteractionNative;
    GNativeLookups[20] = FindAEmitterNative;
    GNativeLookups[21] = FindUSCMagmaInteractionNative;
    GNativeLookups[22] = FindUSCMagmaInteractionPREGameNative;
    GNativeLookups[23] = FindUSCMagmaInteractionSPGameNative;
    GNativeLookups[24] = FindUSCMagmaInteractionMPGameNative;

    GIsGuarded = 1;
    GIsClient = 1;
    GWindowsFileManager = &GFileManagerWindows;
    DeleteSettingsAfterCrash(&GFileManagerWindows);
    appInit(GPackage, CmdLine, &GMallocWindows, &GLogFile, &GErrorWindows, &GWarnWindows, &GFileManagerWindows,
        CreateConfigCache, 1, &GExitObject);

    REGISTER_ENGINE_CLASSES
    REGISTER_D3DDRV_CLASSES

    UClass *RenderDeviceClass = UObject::StaticLoadClass(URenderDevice::StaticClass(), 0,
        L"ini:Engine.Engine.RenderDevice", 0, 1, 0);
    URenderDevice *RenderDevice = ConstructObject<URenderDevice>(RenderDeviceClass);
    RenderDevice->Init();
    StartPhysics();

    GIsServer = 1;
    GIsClient = !ParseParam(appCmdLine(), L"SERVER");
    GIsEditor = 0;
    GIsScriptable = 1;
    GLazyLoad = !GIsClient || ParseParam(appCmdLine(), L"LAZY");
    UBOOL ShowLog = ParseParam(CmdLine, L"LOG");

    FString Splash = FString(GPackage) + FString(L"Logo.bmp");
    GGameFlow = new(L"FGameFlow") FGameFlow;
    GGameFlow->Exit();
    GGameFlow->Tick(3, 0);
    if (GFileManager->FileSize(*Splash) < 0) {
        // The original adds the string to the pointer as a number: 1, as the string is not empty.
        Splash = appPackage() + (FString(L"Logo.bmp").Num() != 0);
        if (GFileManager->FileSize(*Splash) < 0)
            Splash = L"..\\Help\\Logo.bmp";
    }
    if (!ShowLog && !ParseParam(CmdLine, L"server") && !appStrfind(CmdLine, L"TestRenDev")
            && GFileManager->FileSize(*Splash) >= 0)
        InitSplash(*Splash);

    InitWindowing();
    GLogWindow = new(L"WLog") WLog(GLogFile.Filename, GLogFile.LogAr, L"GameLog", 0);
    GLogWindow->OpenWindow(ShowLog, 0);
    GLogWindow->Log(NAME_Title, LocalizeGeneral(L"Start", GPackage, 0));
    if (GIsClient)
        SetPropX(*GLogWindow, L"IsBrowser", (HANDLE)1);

    REGISTER_WINDRV_CLASSES
    REGISTER_ECHELON_CLASSES
    REGISTER_ECHELON_AI_CLASSES
    REGISTER_ECHELON_INGREDIENT_CLASSES
    REGISTER_ECHELON_MENUS_CLASSES
    REGISTER_DARE_AUDIO_CLASSES
    RegisterEventNames();
    RegisterAIEventNames();
    RegisterIngredientEventNames();
    RegisterMenuEventNames();

    DOUBLE StartTime = appCycleSeconds();
    UEngine *Engine = CreateEngine(RenderDevice);
    if (Engine) {
        GLogWindow->Log(NAME_Title, LocalizeGeneral(L"Run", GPackage, 0));
        if (GUnk_111f2d18)
            PostThreadMessageX(GUnk_111f2d18, WM_QUIT, 0, 0);
        if (!GIsEditor) {
            HWND Window = (HWND)Engine->Client->Viewports(0)->GetWindow();
            ShowWindow(Window, SW_SHOW);
        }
        {
            FString Command;
            if (Parse(CmdLine, L"EXEC=", Command)) {
                Command = FString(L"exec ") + Command;
                if (Engine->Client && Engine->Client->Viewports.Num() && Engine->Client->Viewports(0))
                    Engine->Client->Viewports(0)->Exec(*Command, *GLogWindow);
            }
            if (!GIsRequestingExit)
                MainLoop(Engine);
            if (Engine->Client && Engine->Client->Viewports.Num())
                Engine->Client->Viewports(0)->Input->CloseRecording();
        }
        Engine->GetCurrentViewport()->VirtualSlot70();
    }

    TCHAR Path[MAX_PATH] = { 0 };
    appGetSpecialFolder(Path, CSIDL_LOCAL_APPDATA);
    appSprintf(Path, L"%s\\%s", Path, L"Running.ini");
    GFileManager->Delete(Path, 0, 0);

    RemovePropX(*GLogWindow, L"IsBrowser");
    GLogWindow->Log(NAME_Title, LocalizeGeneral(L"Exit", GPackage, 0));
    delete GLogWindow;
    delete GGameFlow;
    if (Engine)
        Engine->Exit();
    appExit();
    GEngine = 0;
    StopPhysics();
    GIsGuarded = 0;
    appPreExit();
    GIsStarted = 0;
    if (GStartsVersus) {
        GFileManager->SetDefaultDirectory(L"..\\Versus\\System");
        appRunInConsole(L"SCCT_Versus.exe");
    }
    return 0;
}
