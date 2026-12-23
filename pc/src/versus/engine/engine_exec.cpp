// engine_exec.cpp -- UEngine::Exec, the engine's console commands
//
// The declarations follow engine/game_engine_destroy.cpp, which holds the engine's other functions.
// The other bodies are only here to give the callees the register conventions of the retail link;
// members whose role is not evident are named after their offset.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/exec.h"
#include "../core/archive.h"
#include "../core/core_globals.h"
#include "../classes/object_globals.h"
#include "engine_globals.h"
#include "../core/mem_cache.h"
#include "../object/object.h"

typedef unsigned __int64 QWORD;
extern "C" __declspec(dllimport) unsigned int wcslen(const TCHAR* S);
extern "C" __declspec(dllimport) int _wcsnicmp(const TCHAR* A, const TCHAR* B, unsigned int Count);
inline INT appStrlen(const TCHAR* S) { return (INT)wcslen(S); }
inline INT appStrnicmp(const TCHAR* A, const TCHAR* B, INT Count) { return _wcsnicmp(A, B, Count); }
inline UBOOL appIsAlnum(TCHAR c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
}

template<class T> inline FArchive& operator<<(FArchive& Ar, T*& Res)
{
    return Ar << *(UObject**)&Res;
}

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

UBOOL ParseCommand(const TCHAR** Stream, const TCHAR* Match);

class USubsystem : public UObject, public FExec
{
public:
    virtual void VirtualSlot22();
virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
};

class UViewport : public UObject, public FOutputDevice
{
public:
    virtual void VirtualSlot22();
DWORD Field2C;                                 // 0x2c
    UObject* Actor;                                // 0x30
};

// The client object at UGameEngine+0x30.
class UClient : public UObject
{
public:
    virtual void VirtualSlot22();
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

// FMemCache::Exec: the recorded unit is versus-mem-cache-exec. Its body is here for the link alone.
__declspec(noinline) UBOOL FMemCache::Exec(const TCHAR *Cmd, FOutputDevice &Ar)
{
    if (ParseCommand(&Cmd, L"DUMPCACHE")) {
        for (FCacheItem *Item = CacheItems; Item != LastItem; Item = Item->LinearNext) {
            const TCHAR *State;
            if (Item->Cost >= COST_INFINITE)
                State = L"Locked";
            else if (Item->Id == 0)
                State = L"Empty";
            else
                State = Time - Item->Time >= 1 ? L"Stale" : L"Fresh";
            Ar.Logf(L"%02X [%i]: %s", (BYTE)Item->Id, Item->LinearNext->Data - Item->Data, State);
        }
        return 1;
    }
    return 0;
}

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
    if (ParseCommand(&Cmd, L"VER"))
    {
        if (Client)
        {
            UBOOL Valid = 1;
            UViewport* Viewport = Client->Viewports[0];
            if (!Viewport)
                Valid = 0;
            if (Viewport->Actor && Valid)
                Client->Viewports[0]->Log(FString::Printf(L"Ver: %d", 167));
        }
        return 1;
    }
    else if (ParseCommand(&Cmd, L"FLUSH"))
    {
        Flush(1);
        Ar.Log(L"Flushed engine caches");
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
