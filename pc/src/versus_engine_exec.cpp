// versus_engine_exec.cpp -- UEngine::Exec, the engine's console commands
//
// The declarations follow versus_vd4_item_0342.cpp, which holds the engine's other functions.
// The bodies marked "stand-in" are only here to give the callees the register conventions of the
// retail link; members whose role is not evident are named after their offset.
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;
typedef unsigned __int64 QWORD;
extern "C" void* memset(void* Dest, int Value, unsigned int Count);
#pragma intrinsic(memset)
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
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0C();
    virtual void Pad10();
    virtual void Pad14();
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
struct FUnnamedLogOwner { unsigned char Pad[0x930]; FUnnamedLogSettings* Settings; };
extern FUnnamedLogOwner* GLogOwner;                // stand-in use only
extern TCHAR GCmdLine[];                           // stand-in use only
extern const TCHAR GUnnamedLogParam[];             // stand-in use only
const TCHAR* appStrfind(const TCHAR* Str, const TCHAR* Find);
// RVA 0x121c0 (Stream in EDI, Param in ESI): stand-in body.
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
    // RVA 0x117a0 (this in EBX, text on the stack): stand-in body.
    __declspec(noinline) void Log(const TCHAR* S)
    {
        if (!GLogGate || !(GLogOwner->Settings->Flags & 0x1000))
            Serialize(S, NAME_Log);
        if (!ParseParam(GCmdLine, GUnnamedLogParam))
            Flush();
    }
    // RVA 0x117f0 (this in EBX, string in EAX): stand-in body.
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
    virtual void Pad04();
    virtual void Pad08();
    virtual void ConditionalRelease(INT Flag);     // 0x0c
    virtual void Destroy();                        // RVA 0x15ce0
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1C();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2C();
    virtual void Pad30();
    virtual void Pad34();
    virtual void Pad38();
    virtual void Pad3C();
    virtual void Pad40();
    virtual void Pad44();
    virtual void Pad48();
    virtual void Pad4C();
    virtual void Pad50();
    virtual void Pad54();
    virtual void Pad58();
    DWORD ObjectFields[9];                         // 0x04..0x28
    void Serialize(FArchive& Ar);                  // RVA 0x15f50
    static UBOOL StaticExec(const TCHAR* Cmd, FOutputDevice& Ar); // RVA 0x188e0
};

class USubsystem : public UObject, public FExec
{
public:
    virtual void Pad5C();
    virtual void Pad60();
    virtual void Pad64();
    virtual void Pad68();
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
    virtual void Pad60();
    virtual void Pad64();
    virtual void Pad68();
    virtual void Pad6C();
    virtual void Pad70();
    virtual UBOOL Exec(const TCHAR* Cmd, FOutputDevice& Ar); // 0x74
    DWORD Field28;                                 // 0x28
    UViewport** Viewports;                         // 0x2c (TArray data)
    INT ViewportsNum;
    INT ViewportsMax;
    DWORD Fields38[27];                            // 0x38..0xa4
    class UInteractionMaster* InteractionMaster;   // 0xa4
};

// Client+0xa4. RVA 0x10fa00 (this in ESI, arguments on the stack).
UBOOL UnnamedKeyHandler(INT Key, INT Unicode);
void UnnamedKeyNotify(class UInteractionMaster* Master);
class UInteractionMaster
{
public:
    INT Field0;
    __declspec(noinline) UBOOL MasterProcessKeyType(INT Key, INT Unicode) // stand-in body
    {
        UnnamedKeyNotify(this);
        Field0 = UnnamedKeyHandler(Key, Unicode);
        UnnamedKeyNotify(this);
        return Field0;
    }
};

void FArray_Remove(void* Array, INT Index, INT Count, INT ElementSize);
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
    // RVA 0x21fec0 (this in EDX): stand-in body.
    __declspec(noinline) void Exit()
    {
        memset(Data20, 0, sizeof(Data20));
        Fields04[0] = 0;
    }
    // RVA 0x220440 (this in EDI, arguments on the stack): stand-in body.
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
// RVA 0x21ffd0, FMemCache::Flush(QWORD Id, DWORD Mask, UBOOL IgnoreLocked);
// link-time code generation passes `this` on the stack, written as __stdcall.
void __stdcall FMemCache_Flush(FMemCache* This, QWORD Id, DWORD Mask, UBOOL IgnoreLocked);

extern FExec* GExec;                               // retail 0x10c946c8
extern USubsystem* GPlatformInfo;        // retail 0x10c946cc
extern INT GUnnamed_9690c;                         // retail 0x10c9690c

// TArray<UObject*> (RVA 0x10bd60: RemoveItem, this in EDI).
struct FObjectArray
{
    UObject** Data;
    INT ArrayNum;
    INT ArrayMax;
    __declspec(noinline) INT RemoveItem(UObject* const& Item)
    {
        INT OriginalNum = ArrayNum;
        for (INT Index = 0; Index < ArrayNum; Index++)
            if (Data[Index] == Item)
                FArray_Remove(this, Index--, 1, sizeof(UObject*));
        return OriginalNum - ArrayNum;
    }
};
extern FObjectArray GUnnamedEngineList;            // retail 0x10cc9ea4

void UnnamedShutdown_33390();                      // RVA 0x133390

// Global at retail 0x10c8bbe0 (RVA 0x57780 cleans it up, this on the stack).
struct FUnnamedGlobal_c8bbe0
{
    DWORD Fields[6];
    __declspec(noinline) void Cleanup()            // stand-in body
    {
        UnnamedShutdown_33390();
        FArray_Remove(this, 0, 1, 4);
    }
};
extern FUnnamedGlobal_c8bbe0 GUnnamedGlobal_c8bbe0;

// Object at retail 0x10c8bbf8 (destructor RVA 0x1346b0 and Exec RVA
// 0x134dc0, both with this on the stack).
class FStatGraph
{
public:
    DWORD Field0;
    __declspec(noinline) ~FStatGraph() // stand-in body
    {
        UnnamedShutdown_33390();
        FArray_Remove(this, 0, 0, 4);
    }
    __declspec(noinline) UBOOL Exec(const TCHAR* Cmd, FOutputDevice& Ar) // stand-in body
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
    virtual void Pad70();
    virtual void Pad74();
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
