// versus_engine_exec.cpp -- UEngine::Exec, the engine's console commands
//
// The declarations follow versus_vd4_item_0342.cpp, which holds the engine's other functions.
// The other bodies are only here to give the callees the register conventions of the retail link;
// members whose role is not evident are named after their offset.
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;
typedef unsigned __int64 QWORD;
extern "C" __declspec(dllimport) unsigned int wcslen(const TCHAR* S);
extern "C" __declspec(dllimport) int _wcsnicmp(const TCHAR* A, const TCHAR* B, unsigned int Count);
inline INT appStrlen(const TCHAR* S) { return (INT)wcslen(S); }
inline INT appStrnicmp(const TCHAR* A, const TCHAR* B, INT Count) { return _wcsnicmp(A, B, Count); }
inline UBOOL appIsAlnum(TCHAR c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
}

class UObject;

class FArchive
{
public:
    virtual ~FArchive();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual FArchive& operator<<(UObject*& Res);   // 0x18
};
template<class T> inline FArchive& operator<<(FArchive& Ar, T*& Res)
{
    return Ar << *(UObject**)&Res;
}

class FMalloc
{
public:
    virtual void* Malloc(DWORD Count, const TCHAR* Tag);
    virtual void* Realloc(void* Original, DWORD Count, const TCHAR* Tag);
    virtual void Free(void* Original);
};
extern FMalloc* GMalloc;                           // retail 0x10c73bf0
inline void appFree(void* Original) { GMalloc->Free(Original); }
inline void operator delete(void* Ptr) { appFree(Ptr); }

class FString
{
public:
    TCHAR* Data;
    INT ArrayNum;
    INT ArrayMax;
    ~FString();                                    // RVA 0x48b0
    const TCHAR* operator*() const;
    static FString Printf(const TCHAR* Fmt, ...);  // RVA 0x11b20
};
extern const TCHAR GNullString[];                  // L"" (stand-in use only)
inline const TCHAR* FString::operator*() const { return ArrayNum ? Data : GNullString; }

extern DWORD GLogGate;                             // stand-in use only
struct FUnnamedLogSettings { DWORD Field0; DWORD Flags; };
struct FUnnamedLogOwner { unsigned char unk_0[0x930]; FUnnamedLogSettings* Settings; };
extern FUnnamedLogOwner* GLogOwner;                // stand-in use only
extern TCHAR GCmdLine[];                           // stand-in use only
extern const TCHAR GUnnamedLogParam[];             // stand-in use only
const TCHAR* appStrfind(const TCHAR* Str, const TCHAR* Find);
// RVA 0x121c0 (Stream in EDI, Param in ESI), the function of the unit versus-vd-121c0.
__declspec(noinline) UBOOL ParseParam(const TCHAR* Stream, const TCHAR* Param)
{
    const TCHAR* Start = Stream;
    if (*Stream)
    {
        while ((Start = appStrfind(Start + 1, Param)) != 0)
        {
            if (Start > Stream && (Start[-1] == '-' || Start[-1] == '/'))
                return 1;
        }
    }
    return 0;
}
enum { NAME_Log = 0x24c };

class FOutputDevice
{
public:
    virtual void Serialize(const TCHAR* V, INT Event);
    virtual void Flush();
    // RVA 0x117a0 (this in EBX, text on the stack), as the unit versus-outputdevice-log.
    __declspec(noinline) void Log(const TCHAR* S)
    {
        if (!GLogGate || !(GLogOwner->Settings->Flags & 0x1000))
            Serialize(S, NAME_Log);
        if (!ParseParam(GCmdLine, GUnnamedLogParam))
            Flush();
    }
    // RVA 0x117f0 (this in EBX, string in EAX), as the unit versus-outputdevice-log-string.
    __declspec(noinline) void Log(const FString& S)
    {
        if (!GLogGate || !(GLogOwner->Settings->Flags & 0x1000))
            Serialize(*S, NAME_Log);
        if (!ParseParam(GCmdLine, GUnnamedLogParam))
            Flush();
    }
};

class FExec
{
public:
    virtual UBOOL Exec(const TCHAR* Cmd, FOutputDevice& Ar);
};

// RVA 0x125e0 (Stream in ESI, Match in EBX).
__declspec(noinline) UBOOL ParseCommand(const TCHAR** Stream, const TCHAR* Match)
{
    while ((**Stream == ' ') || (**Stream == 9))
        (*Stream)++;
    if (appStrnicmp(*Stream, Match, appStrlen(Match)) == 0)
    {
        *Stream += appStrlen(Match);
        if (!appIsAlnum(**Stream))
        {
            while ((**Stream == ' ') || (**Stream == 9))
                (*Stream)++;
            return 1;
        }
        else
        {
            *Stream -= appStrlen(Match);
            return 0;
        }
    }
    else return 0;
}

class UObject
{
public:
    virtual ~UObject();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void ConditionalRelease(INT Flag);     // 0x0c
    virtual void Destroy();                        // RVA 0x15ce0
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    DWORD ObjectFields[9];                         // 0x04..0x28
    void Serialize(FArchive& Ar);                  // RVA 0x15f50
    static UBOOL StaticExec(const TCHAR* Cmd, FOutputDevice& Ar); // RVA 0x188e0
};

class USubsystem : public UObject, public FExec
{
public:
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
};

class UViewport : public UObject, public FOutputDevice
{
public:
    DWORD Field2C;                                 // 0x2c
    UObject* Actor;                                // 0x30
};

// The client object at UGameEngine+0x30.
class UClient : public UObject
{
public:
    virtual void Flush(UBOOL AllowPrecache);       // 0x5c
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual UBOOL Exec(const TCHAR* Cmd, FOutputDevice& Ar); // 0x74
    DWORD Field28;                                 // 0x28
    UViewport** Viewports;                         // 0x2c (TArray data)
    INT ViewportsNum;
    INT ViewportsMax;
    DWORD Fields38[27];                            // 0x38..0xa4
    class UInteractionMaster* InteractionMaster;   // 0xa4
};

extern const TCHAR GUnnamedCommand[];              // stand-in use only

struct FCacheItem
{
    const TCHAR* Name;
    DWORD Fields04[4];
    FCacheItem* Next;                              // 0x14
};

// GCache, retail 0x10ca77f0.
struct FMemCache
{
    DWORD Initialized;                             // 0x00
    DWORD Fields04[4];
    void* Buffer14;                                // 0x14
    struct FCacheItem* First;                      // 0x18
    struct FCacheItem* Last;                       // 0x1c
    unsigned char Data20[0x10004];
    void* Buffer10024;                             // 0x10024
    // FAKEMATCH: the original is FMemCache::Exec (0x220440, this in EDI, arguments on the stack),
    // which lists the state of every item for the DUMPCACHE command. This body is invented.
    __declspec(noinline) UBOOL Exec(const TCHAR* Cmd, FOutputDevice& Ar)
    {
        if (ParseCommand(&Cmd, GUnnamedCommand))
        {
            for (FCacheItem* Item = First; Item != Last; Item = Item->Next)
                Ar.Log(Item->Name);
            return 1;
        }
        return 0;
    }
};
extern FMemCache GCache;

extern FExec* GExec;                               // retail 0x10c946c8
extern USubsystem* GPlatformInfo;        // retail 0x10c946cc

// Object at retail 0x10c8bbf8.
class FStatGraph
{
public:
    DWORD Field0;
    // FAKEMATCH: the original is the 652-byte FStatGraph::Exec (0x134dc0, this on the stack),
    // which reads the GRAPH command. This body is invented.
    __declspec(noinline) UBOOL Exec(const TCHAR* Cmd, FOutputDevice& Ar)
    {
        if (ParseCommand(&Cmd, GUnnamedCommand))
        {
            Ar.Log(GUnnamedCommand);
            return 1;
        }
        return 0;
    }
};
extern FStatGraph* GStatGraph;

// Strings live in writable .data in retail.
extern const TCHAR TEXT_VER[];                     // L"VER"
extern const TCHAR TEXT_VerFormat[];               // L"Ver: %d"
extern const TCHAR TEXT_FLUSH[];                   // L"FLUSH"
extern const TCHAR TEXT_FlushedEngineCaches[];     // L"Flushed engine caches"

class UGameEngine : public USubsystem
{
public:
    UObject*    Cylinder;                          // 0x2c
    UClient*    Client;                            // 0x30
    USubsystem* Field34;                           // 0x34
    UObject*    Field38;                           // 0x38
    DWORD       Field3C;                           // 0x3c
    USubsystem* Field40;                           // 0x40
    UObject*    Field44;                           // 0x44

    virtual void Flush(UBOOL AllowPrecache);       // slot 27 (0x6c)
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual UBOOL Key(UViewport* Viewport, INT Key, INT Unicode); // slot 30
    void Destroy();
    UBOOL Exec(const TCHAR* Cmd, FOutputDevice& Ar);
    void ReleaseField34();
    void Serialize(FArchive& Ar);
};

// UEngine::Exec
UBOOL UGameEngine::Exec(const TCHAR* Cmd, FOutputDevice& Ar)
{
    if (GPlatformInfo && GPlatformInfo->Exec(Cmd, Ar))
        return 1;
    if (UObject::StaticExec(Cmd, Ar))
        return 1;
    if (GCache.Exec(Cmd, Ar))
        return 1;
    if (GExec && GExec->Exec(Cmd, Ar))
        return 1;
    if (Client && Client->Exec(Cmd, Ar))
        return 1;
    if (Field34 && Field34->Exec(Cmd, Ar))
        return 1;
    if (Field40 && Field40->Exec(Cmd, Ar))
        return 1;
    if (GStatGraph && GStatGraph->Exec(Cmd, Ar))
        return 1;
    if (ParseCommand(&Cmd, TEXT_VER))
    {
        if (Client)
        {
            UBOOL Valid = 1;
            UViewport* Viewport = Client->Viewports[0];
            if (!Viewport)
                Valid = 0;
            if (Viewport->Actor && Valid)
                Client->Viewports[0]->Log(FString::Printf(TEXT_VerFormat, 167));
        }
        return 1;
    }
    else if (ParseCommand(&Cmd, TEXT_FLUSH))
    {
        Flush(1);
        Ar.Log(TEXT_FlushedEngineCaches);
        return 1;
    }
    else
        return 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void*);
inline void* operator new(unsigned int, void* Where) { return Where; }
INT Driver_Exec(void* Mem, UGameEngine* E, const TCHAR* Cmd, FOutputDevice* Ar)
{
    Escape(new (Mem) UGameEngine);                 // emits the vtable
    Escape(&GCache);
    Escape(&GStatGraph);
    Escape(&GExec);
    Escape(&GPlatformInfo);
    return ((FExec*)E)->Exec(Cmd, *Ar);
}
