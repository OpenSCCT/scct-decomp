// versus_launch_win_main.cpp -- the game's entry point
//
// One copy only, the command line, the packages' folders, the core's start-up, the splash screen,
// the log window, the engine and its shutdown.
//
// Names follow the retail strings and the known symbols of the callees. The local names, the
// platform enumerators and the names of the class objects below are invented.

typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef char ANSICHAR;
typedef float FLOAT;
typedef void *HANDLE;
typedef struct HWND__ *HWND;
typedef struct HINSTANCE__ *HINSTANCE;

#define WAIT_TIMEOUT 258
#define WAIT_FAILED ((DWORD)-1)

extern "C" {
__declspec(dllimport) HANDLE __stdcall CreateMutexW(void *Security, INT bInitialOwner,
    const TCHAR *Name);
__declspec(dllimport) HANDLE __stdcall CreateMutexA(void *Security, INT bInitialOwner,
    const ANSICHAR *Name);
__declspec(dllimport) DWORD __stdcall WaitForSingleObject(HANDLE Handle, DWORD Milliseconds);
__declspec(dllimport) INT __stdcall ReleaseMutex(HANDLE Mutex);
__declspec(dllimport) INT __stdcall CloseHandle(HANDLE Object);
__declspec(dllimport) TCHAR *__stdcall GetCommandLineW();
__declspec(dllimport) INT __stdcall DestroyWindow(HWND Window);
__declspec(dllimport) INT __stdcall SetPropW(HWND Window, const TCHAR *Name, HANDLE Data);
__declspec(dllimport) INT __stdcall SetPropA(HWND Window, const ANSICHAR *Name, HANDLE Data);
__declspec(dllimport) HANDLE __stdcall RemovePropW(HWND Window, const TCHAR *Name);
__declspec(dllimport) HANDLE __stdcall RemovePropA(HWND Window, const ANSICHAR *Name);
__declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) TCHAR *__cdecl wcsstr(const TCHAR *Text, const TCHAR *Find);
__declspec(dllimport) int __cdecl _wtoi(const TCHAR *Text);
void *__cdecl _alloca(unsigned int Size);
}

// Each system call has a Unicode and an ANSI form; this build always takes the first.
#define GUnicodeOS 1
#define TCHAR_CALL_OS(funcW, funcA) (GUnicodeOS ? (funcW) : (funcA))
INT winGetSizeANSI(const TCHAR *Source);
ANSICHAR *winToANSI(ANSICHAR *Dest, const TCHAR *Source, INT Count);
#define TCHAR_TO_ANSI(str) \
    winToANSI((ANSICHAR *)_alloca(winGetSizeANSI(str)), str, winGetSizeANSI(str))
#define CreateMutexX(Security, Owner, Name) \
    TCHAR_CALL_OS(CreateMutexW(Security, Owner, Name), \
        CreateMutexA(Security, Owner, TCHAR_TO_ANSI(Name)))
#define SetPropX(Window, Name, Data) \
    TCHAR_CALL_OS(SetPropW(Window, Name, Data), SetPropA(Window, TCHAR_TO_ANSI(Name), Data))
#define RemovePropX(Window, Name) \
    TCHAR_CALL_OS(RemovePropW(Window, Name), RemovePropA(Window, TCHAR_TO_ANSI(Name)))

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}
inline void *operator new[](unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Add(INT Count, INT ElementSize);
    void Insert(INT Index, INT Count, INT ElementSize);
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
};

template <class T> inline void *operator new(unsigned int Size, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}
template <class T> inline void *operator new(unsigned int Size, TArray<T> &Array, INT Index)
{
    Array.FArray::Insert(Index, 1, sizeof(T));
    return &Array(Index);
}

class FString : public FArray {
public:
    FString();
    FString(const TCHAR *In);
    ~FString();
    FString &operator=(const TCHAR *Other);
    FString operator*(const TCHAR *Str) const;
    FString operator+(const TCHAR *Str) const;
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
};

enum EName { NAME_Title = 0x245 };
enum EFindName { FNAME_Find, FNAME_Add };
struct FName {
    INT Index;
    FName() {}
    // Inferred: retail builds the FName argument in place, which this constructor brings about.
    // Other recorded units declare the class without it.
    FName(const FName &Other) : Index(Other.Index) {}
    FName(const TCHAR *Name, EFindName FindType = FNAME_Add);
};

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, EName Event);
    virtual void Flush();
    void Log(EName Event, const TCHAR *Text);
};

// guess: the log file's device. WLog's constructor takes the addresses of both members.
class FOutputDeviceFile : public FOutputDevice {
public:
    const TCHAR *LogAr;
    TCHAR Filename[1024];
};

class WWindow {
public:
    virtual void Unused();
    virtual ~WWindow();
    HWND hWnd;
    operator HWND() const { return hWnd; }
};
class WLogBase : public WWindow {
public:
    BYTE unk_8[0x3c - 0x8];
};
class WLog : public WLogBase, public FOutputDevice {
public:
    BYTE unk_40[0x2c0 - 0x40];
    WLog(const TCHAR *InLogFilename, const TCHAR *&InLogAr, FName InPersistentName,
        WWindow *InOwnerWindow = 0);
    void OpenWindow(UBOOL bShow, UBOOL bMdi);
};

class FFileManager {
public:
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
    virtual void Virtual3();
    virtual INT FileSize(const TCHAR *Filename);
};

class FConfigCache {
public:
    virtual void Virtual0();
    virtual UBOOL GetInt(const TCHAR *Section, UBOOL unk_1, const TCHAR *Key, INT &Value,
        const TCHAR *Filename);
};

struct FMemStack {
    void Exit();
};

class UObject {
public:
    static void StaticExit();
};
class UClass;
struct UnnamedPeriodic;
class UEngine {};
class UGameEngine : public UEngine {};

// The platform's settings: where packages live, and which platform's packages to use.
struct FPlatformInfo_46cc {
    INT unk_0[16];
    FArray CachePath;
    FArray CacheExt;
    INT unk_58;
    TArray<FString> Paths;
    INT Platform;
    INT unk_6c[3];
    INT unk_78;
    INT unk_7c;
    INT unk_80;
};
extern FPlatformInfo_46cc *GPlatformInfo;

extern FMalloc Malloc;
extern FOutputDeviceFile GLogFile;
extern FOutputDevice Error;
extern FOutputDevice Warn;
extern FFileManager FileManager;

extern FFileManager *GFileManager;
extern FConfigCache *GConfig;
extern FMemStack GMem;
extern WLog *GLogWindow;
extern TCHAR GPackage[64];
extern TCHAR GCmdLine[];
extern TCHAR GJoinIpAddress[64];
extern INT GJoinIpPort;
extern UBOOL unk_10c92328;
extern UBOOL unk_10c923b0;
extern UBOOL GIsStarted;
extern UBOOL unk_10c96908;
extern UBOOL GIsClient;
extern UBOOL GIsServer;
extern UBOOL GScriptFunctionLookupEnabled;
extern UBOOL GLazyLoad;
extern UBOOL GIsRequestingExit;
extern HANDLE hInstance;
extern HINSTANCE hInstanceWindow;
extern HWND hWndSplash;
extern BYTE *unk_10c9775c;
extern TCHAR SoundFolder[];

// Settings that later code overwrites. What the unnamed ones are for is not known.
extern INT GShadowMapSize, GShadowMapPitch, GShadowBlurSize, GShadowDetail, GVersusGameMode;
extern INT dat_10c78b5c, dat_10c78ba8, dat_10c78bc0, unk_10c78b54, unk_10c78b58, unk_10c78b60;
extern INT unk_10c78b6c, unk_10c78b70, unk_10c78b78, unk_10c78b7c, unk_10c78b80, unk_10c78ba0;
extern FLOAT GShadowDepthScale;

// Classes that engine code looks up by pointer.
extern UClass *GClass_f5250_A, *GClass_f5250_B;
extern UnnamedPeriodic *GUnnamed_10c92428, *GUnnamed_10c92430, *GUnnamed_10c92434;
extern UnnamedPeriodic *GUnnamed_10c92438;
extern char Unnamed_10cc1568;           // a class object whose class is not named
class APlayerController {
public:
    static UClass PrivateStaticClass;
};
class AInfo {
public:
    static UClass PrivateStaticClass;
};
class AProjectile {
public:
    static UClass PrivateStaticClass;
};
class ASObjective {
public:
    static UClass PrivateStaticClass;
};
class AMover {
public:
    static UClass PrivateStaticClass;
};

const TCHAR *appPackage();
inline const TCHAR *appCmdLine() { return GCmdLine; }
UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, TCHAR *Value, INT MaxLen);
void appInit(const TCHAR *Package, const TCHAR *CmdLine, FMalloc *Malloc, FOutputDevice *Log,
    FOutputDevice *Error, FOutputDevice *Warn, FFileManager *FileManager);
void InitSplash(const TCHAR *Filename);
void InitWindowing();
void WriteHardwareConfigDefaults_00b440();
void UnnamedShutdown_140e0();
UGameEngine *InitEngine();
void MainLoop(UEngine *Engine);

// The registration of the GUI classes, under the name its own unit gives it.
class UnkType_10a649c0 {
public:
    static void Unk_10a649c0();
};
void RegisterCoreClasses_3f530();
void RegisterD3DDrvClasses();
void RegisterEngineClasses();
void RegisterIpDrvClasses();
void RegisterClasses_1ea780();
void RegisterSoftBodyClasses();
void RegisterUNIAudioClasses();
void RegisterWinDrvClasses();
void RegisterGameServiceClasses();
void RegisterWindowClasses();
void RegisterMenusClasses();
extern "C" {
void register_core_natives(void);
void register_engine_natives(void);
void register_gui_natives(void);
void register_ipdrv_natives(void);
void register_sbase_natives(void);
}

enum EPlatform { PLATFORM_PS2 = 1, PLATFORM_Xbox = 2, PLATFORM_PC = 3 };

// appStrcpy
inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src)
{
    return wcscpy(Dest, Src);
}

// WinMain: starts the core, the splash screen, the log and the engine, runs the main loop and
// shuts everything down.
//
// The link keeps this function's stack aligned to eight bytes, for the functions with doubles below
// it. That is why each C call's arguments are removed at once.
extern "C" INT __stdcall WinMain(HINSTANCE hInInstance, HINSTANCE hPrevInstance,
    ANSICHAR *CmdLineAnsi, INT nCmdShow)
{
    HANDLE hMutex = CreateMutexX(0, 1, L"SC_CHAOS_THEORY");
    DWORD WaitResult = WaitForSingleObject(hMutex, 0);
    if (WaitResult == WAIT_TIMEOUT || WaitResult == WAIT_FAILED)
        return 0;

    // The order of these is inferred from how the compiler scheduled the stores.
    GShadowMapSize = 1024;
    GShadowMapPitch = 2048;
    GVersusGameMode = 80;
    GShadowDepthScale = 65535.0f;
    GShadowBlurSize = 512;
    unk_10c78b80 = 256;
    unk_10c78ba0 = 256;
    dat_10c78bc0 = 512;
    dat_10c78b5c = 256;
    unk_10c78b6c = 128;
    unk_10c78b54 = 64;
    unk_10c78b7c = 32;
    unk_10c78b70 = 512;
    dat_10c78ba8 = 256;
    unk_10c78b58 = 128;
    unk_10c78b60 = 64;
    unk_10c78b78 = 32;
    GShadowDetail = 0;
    unk_10c9775c = new (L"new") BYTE[500];

    GIsStarted = 1;
    hInstance = hInInstance;
    hInstanceWindow = hInInstance;
    const TCHAR *CmdLine = GetCommandLineW();
    appStrcpy(GPackage, appPackage());

    unk_10c92328 = 0;
    if (Parse(CmdLine, L"-connect ", GJoinIpAddress, 64)) {
        TCHAR *Port = wcsstr(GJoinIpAddress, L":");
        if (Port) {
            *Port = 0;
            GJoinIpPort = _wtoi(Port + 1);
            unk_10c92328 = 1;
        }
        *GetCommandLineW() = 0;
    }
    unk_10c923b0 = 0;
    if (Parse(CmdLine, L"-host", GJoinIpAddress, 64)) {
        unk_10c923b0 = 1;
        *GetCommandLineW() = 0;
    }
    if (!((wcsstr(CmdLine, L"Autoplay.sds") || wcsstr(CmdLine, L"Autoplay.sdc"))
        && wcsstr(CmdLine, L"?GameMode=") && wcsstr(CmdLine, L"?team=")
        && wcsstr(CmdLine, L"PLATFORM=") && wcsstr(CmdLine, L"HWND=")))
        *GetCommandLineW() = 0;

    unk_10c96908 = 1;
    GIsClient = 1;
    RegisterCoreClasses_3f530();
    RegisterD3DDrvClasses();
    RegisterEngineClasses();
    UnkType_10a649c0::Unk_10a649c0();
    RegisterIpDrvClasses();
    RegisterClasses_1ea780();
    RegisterSoftBodyClasses();
    RegisterUNIAudioClasses();
    RegisterWinDrvClasses();
    RegisterGameServiceClasses();
    RegisterWindowClasses();
    RegisterMenusClasses();
    GClass_f5250_A = (UClass *)&Unnamed_10cc1568;
    GClass_f5250_B = &APlayerController::PrivateStaticClass;
    GUnnamed_10c92428 = (UnnamedPeriodic *)&AInfo::PrivateStaticClass;
    GUnnamed_10c92430 = (UnnamedPeriodic *)&AProjectile::PrivateStaticClass;
    GUnnamed_10c92434 = (UnnamedPeriodic *)&AMover::PrivateStaticClass;
    GUnnamed_10c92438 = (UnnamedPeriodic *)&ASObjective::PrivateStaticClass;

    appInit(GPackage, CmdLine, &Malloc, &GLogFile, &Error, &Warn, &FileManager);

    GPlatformInfo->Platform = PLATFORM_PC;
    GPlatformInfo->unk_78 = PLATFORM_PC;
    switch (GPlatformInfo->Platform) {
    case PLATFORM_PC:
        new (GPlatformInfo->Paths, 1) FString(L"../System/_PC_/*.u");
        new (GPlatformInfo->Paths) FString(L"../Packages/Textures/*.utx");
        new (GPlatformInfo->Paths) FString(L"../Packages/Textures/*.utc");
        new (GPlatformInfo->Paths) FString(L"../Packages/StaticMeshes/*.usx");
        new (GPlatformInfo->Paths) FString(L"../Packages/Maps/*.sds");
        new (GPlatformInfo->Paths) FString(L"../Packages/Maps/*.sdc");
        GPlatformInfo->unk_80 = 3;
        break;
    case PLATFORM_Xbox:
        new (GPlatformInfo->Paths, 1) FString(L"../System/XBOX/*.u");
        new (GPlatformInfo->Paths) FString(L"../Packages/TexturesXBOX/*.utx");
        new (GPlatformInfo->Paths) FString(L"../Packages/StaticMeshesXBOX/*.usx");
        new (GPlatformInfo->Paths) FString(L"../Packages/MapsXBOX/*.sds");
        GPlatformInfo->unk_80 = 2;
        break;
    case PLATFORM_PS2:
        new (GPlatformInfo->Paths, 1) FString(L"../System/PSX2/*.u");
        new (GPlatformInfo->Paths) FString(L"../Packages/TexturesPSX2/*.utx");
        new (GPlatformInfo->Paths) FString(L"../Packages/StaticMeshesPSX2/*.usx");
        new (GPlatformInfo->Paths) FString(L"../Packages/MapsPSX2/*.sds");
        GPlatformInfo->unk_80 = 1;
        break;
    default:
        new (GPlatformInfo->Paths) FString(L"../Packages/Maps/*.sds");
        new (GPlatformInfo->Paths) FString(L"../Packages/Maps/*.sdc");
        GPlatformInfo->unk_80 = -1;
        break;
    }
    if (GPlatformInfo->Platform == PLATFORM_PC) {
        wcscpy(SoundFolder, L"..\\packages\\soundsPC\\");
        new (GPlatformInfo->Paths, 0) FString(L"../packages/soundsPC/*.uax");
    }

    GIsServer = 1;
    GIsClient = !ParseParam(appCmdLine(), L"SERVER");
    GScriptFunctionLookupEnabled = 1;
    GLazyLoad = !GIsClient || ParseParam(appCmdLine(), L"LAZY");

    FString Splash = FString(L"") * GPackage + L"SCCT_Versus.bmp";
    if (GFileManager->FileSize(*Splash) < 0)
        Splash = L"SCCT_Versus.bmp";
    wcscpy(GPackage, appPackage());
    if (!ParseParam(appCmdLine(), L"server"))
        InitSplash(*Splash);

    INT FirstRun = 0;
    GConfig->GetInt(L"FirstRun", 0, L"FirstRun", FirstRun, 0);
    if (GIsClient && !FirstRun)
        WriteHardwareConfigDefaults_00b440();
    if (GIsRequestingExit) {
        DestroyWindow(hWndSplash);
        GMem.Exit();
        UObject::StaticExit();
        UnnamedShutdown_140e0();
        return 0;
    }

    InitWindowing();
    GLogWindow = new (L"new") WLog(GLogFile.Filename, GLogFile.LogAr, FName(L"GameLog"));
    GLogWindow->OpenWindow(0, 0);
    GLogWindow->Log(NAME_Title, L"Start");
    if (GIsClient)
        SetPropX(*GLogWindow, L"IsBrowser", (HANDLE)1);

    // Nothing in this build reads or fills these two.
    FString Unused1;
    FString Unused2;
    register_core_natives();
    register_engine_natives();
    register_gui_natives();
    register_ipdrv_natives();
    register_sbase_natives();
    UEngine *Engine = InitEngine();
    if (Engine) {
        GLogWindow->Log(NAME_Title, L"Run");
        DestroyWindow(hWndSplash);
        if (!GIsRequestingExit)
            MainLoop(Engine);
    }
    RemovePropX(*GLogWindow, L"IsBrowser");
    GLogWindow->Log(NAME_Title, L"Exit");
    delete GLogWindow;
    GMem.Exit();
    UObject::StaticExit();
    unk_10c96908 = 0;
    UnnamedShutdown_140e0();
    GIsStarted = 0;
    CloseHandle(hMutex);
    ReleaseMutex(hMutex);
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_WinMain(HINSTANCE Instance)
{
    Escape((void *)&WinMain);
}
