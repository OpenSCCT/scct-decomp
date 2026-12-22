// versus_engine_startup.cpp -- the launcher's engine creation: the saved-game slot names, a console
// command handed to a running copy, the safe-mode wizard and the engine object
//
// Names follow the retail strings, the known symbols of the callees and what each step does.
#include "versus_core_objects.h"

typedef void *HANDLE;
typedef struct HWND__ *HWND;
typedef struct HINSTANCE__ *HINSTANCE;

extern "C" __declspec(dllimport) DWORD __stdcall GetLastError();
extern "C" __declspec(dllimport) INT __stdcall DestroyWindow(HWND Window);
extern "C" __declspec(dllimport) HANDLE __stdcall CreateMutexW(void *Security, INT bInitialOwner,
                                                               const TCHAR *Name);
extern "C" __declspec(dllimport) HANDLE __stdcall CreateMutexA(void *Security, INT bInitialOwner,
                                                               const ANSICHAR *Name);
extern "C" void *__cdecl _alloca(unsigned int Size);

// Each system call has a Unicode and an ANSI form; this build always takes the first.
#define GUnicodeOS 1
#define TCHAR_CALL_OS(funcW, funcA) (GUnicodeOS ? (funcW) : (funcA))
INT winGetSizeANSI(const TCHAR *Source);
ANSICHAR *winToANSI(ANSICHAR *Dest, const TCHAR *Source, INT Count);
#define TCHAR_TO_ANSI(str) \
    winToANSI((ANSICHAR *)_alloca(winGetSizeANSI(str)), str, winGetSizeANSI(str))

double appSeconds();
UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, TCHAR *Value, INT MaxLen);
const TCHAR *appStrfind(const TCHAR *Text, const TCHAR *Find);
void InitSplash(const TCHAR *Filename);

extern TCHAR GCmdLine[];
extern const TCHAR Text_Empty[];        // L"", kept in writable data
extern UBOOL GIsClient;
extern HWND hWndSplash;
extern HINSTANCE hInstanceWindow;
extern FOutputDevice *GLog;
extern UObject *GObjTransientPkg;

// Its destructor is a recorded unit of its own, which this function calls.
template<> class TArray<FString> : public FArray {
public:
    ~TArray();
    FString &operator()(INT i) { return ((FString *)Data)[i]; }
    // Walks the items. The compiled loop shows the object: the item's address is worked out from
    // the index on every pass.
    class TIterator {
    public:
        TIterator(TArray<FString> &InArray) : Array(InArray), Index(0) {}
        void operator++() { ++Index; }
        operator UBOOL() const { return Index < Array.Num(); }
        FString &operator*() const { return Array(Index); }

    private:
        TArray<FString> &Array;
        INT Index;
    };
};

class FConfigFiles {
public:
    virtual void VirtualSlot0();
    virtual UBOOL GetInt(const TCHAR *Section, UBOOL unk_1, const TCHAR *Key, INT &Value,
                         const TCHAR *Filename);
    virtual void VirtualSlot2();
    virtual const TCHAR *GetStr(const TCHAR *Section, UBOOL unk_1, const TCHAR *Key,
                                const TCHAR *Filename);
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void SetInt(const TCHAR *Section, UBOOL unk_1, const TCHAR *Key, INT Value,
                        const TCHAR *Filename);
    virtual void VirtualSlot9();
    virtual void SetString(const TCHAR *Section, UBOOL unk_1, const TCHAR *Key, const TCHAR *Value,
                           const TCHAR *Filename);
};
#define GConfig ((FConfigFiles *)GConfig)

class FFileManager {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual TArray<FString> FindFiles(const TCHAR *Filename, UBOOL Files, UBOOL Directories);
};
extern FFileManager *GFileManager;

// The launcher's console command handler, which is also told when a property window closes.
class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
};
class FNotifyHook {
public:
    virtual void NotifyDestroy(void *Src);
};
class FExecHook : public FExec, public FNotifyHook {
public:
    void *Preferences;
    FExecHook() : Preferences(0) {}
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
    virtual void NotifyDestroy(void *Src);
};
extern FExec *GExec;

// The wizard dialog, and its page for a failed start.
class UnnamedOwnerWindow;
class WWizardPage {
    BYTE unk_00[0x218];
};
class WDialog {
public:
    virtual ~WDialog();
    virtual INT VirtualSlot58(HINSTANCE Instance);
};
class WWizardDialog : public WDialog {
public:
    virtual void Advance(WWizardPage *Page);
};
class UnnamedDialog_6b20 : public WWizardDialog {
public:
    BYTE unk_04[0x34c];
    FString Title;
    UnnamedDialog_6b20();
    ~UnnamedDialog_6b20();
};
class UnnamedDialog_71d0 : public WWizardPage {
public:
    UnnamedDialog_71d0(UnnamedOwnerWindow *InWizard);
    void *operator new(unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }
};

class UEngineClass : public UClass {
public:
    BYTE unk_8c[0x104 - 0x8c];
    void (*ClassConstructor)(void *);
};

class UGameEngine : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void Init();
    static UClass PrivateStaticClass;
};

void CreatePersistentData(UGameEngine *Engine);
void MakeProfileDirectory();

enum { NAME_Engine = 0x15, NAME_GameEngine = 0xc4 };

inline UObject *StaticConstructObject(UClass *Class, UObject *InOuter, FName InName,
                                      DWORD SetFlags, UObject *Template, FOutputDevice *Error,
                                      UObject *SubobjectRoot)
{
    UObject *Result = UObject::StaticAllocateObject(Class, InOuter, InName, SetFlags, Template,
                                                    Error, 0, SubobjectRoot);
    if (Result)
        ((UEngineClass *)Class)->ClassConstructor(Result);
    return Result;
}

template<class T> inline T *ConstructObject(UClass *Class, UObject *InOuter = GObjTransientPkg,
                                            FName InName = NAME_None, DWORD SetFlags = 0)
{
    return (T *)StaticConstructObject(Class, InOuter, InName, SetFlags, 0, GError, 0);
}

// InitEngine: creates and starts the engine, or returns 0 when the wizard was cancelled.
UGameEngine *InitEngine()
{
    double StartTime = appSeconds();    // nothing left in this build reads it
    static FExecHook GLocalHook;
    GExec = &GLocalHook;

    TCHAR_CALL_OS(CreateMutexW(0, 0, L"UnrealIsRunning"),
                  CreateMutexA(0, 0, TCHAR_TO_ANSI(L"UnrealIsRunning")));
    GetLastError();

    INT FirstRun = 0;
    GConfig->GetInt(L"FirstRun", 0, L"FirstRun", FirstRun, 0);
    if (ParseParam(GCmdLine, L"FirstRun"))
        FirstRun = 0;
    if (FirstRun < 220) {
        TArray<FString> Saves = GFileManager->FindFiles(L"..\\Save\\*.usa", 1, 0);
        for (TArray<FString>::TIterator It(Saves); It; ++It) {
            INT Pos = _wtoi(**It + 4);
            FString Section = L"UnrealShare.UnrealSlotMenu";
            FString Key = FString::Printf(L"SlotNames[%i]", Pos);
            const TCHAR *Name = GConfig->GetStr(*Section, 0, *Key, L"user");
            if (!Name || !_wcsicmp(Name, L""))
                GConfig->SetString(*Section, 0, *Key, L"Saved game", L"user");
        }
    }

    FString Command;
    TCHAR Temp[4096] = { Text_Empty[0] };
    if (Parse(GCmdLine, L"consolecommand=", Temp, 4096)) {
        Command = Temp;
        GExec->Exec(*Command, *GLog);
        return 0;
    }

    if (GIsClient) {
        UnnamedDialog_6b20 Wizard;
        WWizardPage *Page = 0;
        if (ParseParam(GCmdLine, L"safe") || appStrfind(GCmdLine, L"readini")) {
            Page = new UnnamedDialog_71d0((UnnamedOwnerWindow *)&Wizard);
            Wizard.Title = L"Unreal Engine Safe Mode";
        }
        if (Page) {
            DestroyWindow(hWndSplash);
            Wizard.Advance(Page);
            if (!Wizard.VirtualSlot58(hInstanceWindow))
                return 0;
            InitSplash(0);
        }
    }

    if (FirstRun < 2110)
        FirstRun = 2110;
    GConfig->SetInt(L"FirstRun", 0, L"FirstRun", FirstRun, 0);

    UClass *EngineClass = UObject::StaticLoadClass(&UGameEngine::PrivateStaticClass, 0,
                                                   (EName)NAME_Engine, NAME_None,
                                                   (EName)NAME_GameEngine, 0, 1, 0);
    UGameEngine *Engine = ConstructObject<UGameEngine>(EngineClass);
    CreatePersistentData(Engine);
    MakeProfileDirectory();
    Engine->Init();
    return Engine;
}

// Scaffolding for the link, not part of the unit.
// In retail WinMain makes the one call to InitEngine and keeps its stack aligned to 8 bytes, as the
// link decides from all the functions with doubles that it reaches. Most of those are not linked
// here: a double of the driver's own and three calls bring the link to the same decision.
void Escape(void *);
void EscapeDouble(double *);
void Driver_InitEngine()
{
    double Time;
    EscapeDouble(&Time);
    Escape(InitEngine());
    Escape(InitEngine());
    Escape(InitEngine());
    EscapeDouble(&Time);
}
