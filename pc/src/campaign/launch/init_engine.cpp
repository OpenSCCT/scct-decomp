// init_engine.cpp -- what the launcher does between the first picture and the start of the engine
//
// The name of the function is that of Versus. The texts are those of the executable.
#include "native_classes.h"
#include "config_wizard.h"
#include "exec_hook.h"
#include "../core/app_exit.h"
#include "../core/array_iterator.h"
#include "../core/app_text.h"
#include "../core/config_cache.h"
#include "../core/file_manager.h"
#include "../core/memory_allocator.h"
#include "../core/program_state.h"
#include "../engine/editor_globals.h"

extern "C" {
__declspec(dllimport) HANDLE __stdcall CreateMutexW(void *Security, BOOL bInitialOwner, const TCHAR *Name);
__declspec(dllimport) HANDLE __stdcall CreateMutexA(void *Security, BOOL bInitialOwner, const ANSICHAR *Name);
__declspec(dllimport) DWORD __stdcall GetLastError();
__declspec(dllimport) int __stdcall MessageBoxExW(HWND, const TCHAR *, const TCHAR *, UINT, WORD);
}

#define ERROR_ALREADY_EXISTS 183
#define MB_OK 0
#define MESSAGE_LANGUAGE 1                  // the number of a language. Nothing tells why it is this one. Name invented.
#define CSIDL_LOCAL_APPDATA 0x1c
#define MAX_PATH 260

#define CreateMutexX(Security, InitialOwner, Name) \
    WINDOW_CALL(CreateMutexW(Security, InitialOwner, Name), CreateMutexA(Security, InitialOwner, TCHAR_TO_ANSI(Name)))

// The settings keep the version that wrote them. Settings older than these are brought up to date.
#define VERSION_WITHOUT_SAVED_GAMES 220     // name invented
#define VERSION_CURRENT 829                 // name invented

extern FExec *GExec;                        // 0x11230568
extern HWND GSplashWindow;                  // 0x111f2d08

void appGetSpecialFolder(TCHAR *Path, INT Folder);          // 0x3d0f40
void InitSplash(const TCHAR *Filename);                     // 0x7920
void ExitSplash();                                          // 0x1190, closes the picture, name invented

// VIEW: part of FExecHook, to be joined with exec_hook.h. The constructor (0x7e20) is expanded here.
inline FExecHook::FExecHook()
    : Preferences(0)
{
}

// InitEngine: lets only one copy of the game run, serves the switches of the command line that need no engine, offers
// the wizard after a failed start and then starts the engine. Engine is 0 afterwards when the game must not go on.
void InitEngine(UEngine *&Engine)
{
    static FExecHook ExecHook;
    GExec = &ExecHook;

    if (!GIsEditor)
        CreateMutexX(0, 0, L"SplinterCell3UnrealIsRunning");
    else
        CreateMutexX(0, 0, L"SplinterCell3UnrealEditorIsRunning");
    UBOOL bAlreadyRunning = GetLastError() == ERROR_ALREADY_EXISTS;
    if (bAlreadyRunning) {
        MessageBoxExW(GSplashWindow, LocalizeGeneral(L"OtherInstanceRunning", GPackage, 0),
            L"Tom Clancy's Splinter Cell Chaos Theory", MB_OK, MESSAGE_LANGUAGE);
        GIsRequestingExit = 1;
        Engine = 0;
        return;
    }

    INT FirstRun = 0;
    GConfig->GetInt(L"FirstRun", L"FirstRun", FirstRun, 0);
    if (ParseParam(appCmdLine(), L"FirstRun"))
        FirstRun = 0;
    if (FirstRun < VERSION_WITHOUT_SAVED_GAMES) {
        // Every saved game gets a name.
        TArray<FString> Saves = GFileManager->FindFiles(L"..\\Save\\*.usa", 1, 0);
        for (TArrayIterator<FString> It(Saves); It; ++It) {
            INT Slot = appAtoi(**It + 4);
            FString Section = L"UnrealShare.UnrealSlotMenu";
            FString Key = FString::Printf(L"SlotNames[%i]", Slot);
            if (!appStricmp(GConfig->GetStr(*Section, *Key, L"user"), L""))
                GConfig->SetString(*Section, *Key, L"Saved game", L"user");
        }
    }

    FString Command;
    if (Parse(appCmdLine(), L"consolecommand=", Command)) {
        GExec->Exec(*Command, *GLog);
        Engine = 0;
        return;
    }

    // A test whether a renderer works. Its settings are written before, so that a crash leaves them behind.
    FString RenderDeviceName;
    if (Parse(appCmdLine(), L"testrendev=", RenderDeviceName)) {
        try {
            UClass *Class = UObject::StaticLoadClass(URenderDevice::StaticClass(), 0, *RenderDeviceName, 0, 0, 0);
            GConfig->SetInt(*RenderDeviceName, L"DescFlags", 2, 0);
            GConfig->Flush(0, 0);
            if (Class) {
                URenderDevice *RenderDevice = ConstructObject<URenderDevice>(Class);
                if (RenderDevice && !RenderDevice->Init())
                    delete RenderDevice;
            }
        } catch (...) {
        }
        FArchive *Ar = GFileManager->CreateFileWriter(L"Detected.ini", 0, GNull);
        if (Ar)
            delete Ar;
        Engine = 0;
        return;
    }

    if (!GIsEditor && GIsClient) {
        WConfigWizard Wizard;
        WWizardPage *Page = 0;
        if (ParseParam(appCmdLine(), L"safe") || appStrfind(appCmdLine(), L"readini")) {
            Page = new WConfigPageSafeMode(&Wizard);
            Wizard.Title = LocalizeGeneral(L"SafeMode", L"Startup", 0);
        } else if (FirstRun < VERSION_CURRENT) {
            GConfig->SetString(L"Engine.Engine", L"GameRenderDevice", L"D3DDrv.D3DRenderDevice", 0);
        } else if (ParseParam(appCmdLine(), L"changevideo")) {
            Page = new WConfigPageRenderer(&Wizard);
            Wizard.Title = LocalizeGeneral(L"Video", L"Startup", 0);
        }
        if (Page) {
            ExitSplash();
            Wizard.Advance(Page);
            if (!Wizard.DoModal(hInstanceWindow)) {
                Engine = 0;
                return;
            }
            InitSplash(0);
        }
    }

    // The file shows that the game runs.
    TCHAR Filename[MAX_PATH] = L"";
    appGetSpecialFolder(Filename, CSIDL_LOCAL_APPDATA);
    appSprintf(Filename, L"%s\\%s", Filename, L"Running.ini");
    FArchive *Ar = GFileManager->CreateFileWriter(Filename, 0, GNull);
    if (Ar)
        delete Ar;
    if (FirstRun < VERSION_CURRENT)
        FirstRun = VERSION_CURRENT;
    GConfig->SetInt(L"FirstRun", L"FirstRun", FirstRun, 0);
    Engine->Init();
}
