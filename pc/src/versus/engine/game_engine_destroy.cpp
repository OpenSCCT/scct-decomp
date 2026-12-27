// game_engine_destroy.cpp -- UGameEngine::ReleaseField34, UGameEngine::Destroy, UGameEngine::Flush
// and more
//
// Scaffolding for the link, not part of the units.
// UGameEngine methods. UGameEngine is identified by the reflected vtable (slots 27 and 30) and by
// the "VER" / "FLUSH" console commands of UGameEngine::Exec. The global is GCache (FMemCache):
// Flush() calls it with the FMemCache::Flush(Id=0, Mask=~0, IgnoreLocked=0) arguments and Exec()
// asks it to handle console commands. Members whose role is not evident are named after their
// offset.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/exec.h"
#include "../core/archive.h"
#include "../core/core_globals.h"
#include "../classes/object_globals.h"
#include "../core/mem_cache.h"
#include "../core/mem_stack.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../object/subsystem.h"
#include "interactions.h"
#include "../object/system_object.h"
#include "../object/object_unmerged.h"
#include "../sound/audio_subsystem.h"
#include "../service/matchmaking_subsystem.h"
#include "../object/subsystem_construct.h"
#include "../core/qword.h"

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

template<class T> inline FArchive& operator<<(FArchive& Ar, T*& Res)
{
    return Ar << *(UObject**)&Res;
}

inline void appFree(void* Original) { GMalloc->Free(Original); }
inline void operator delete(void* Ptr) { appFree(Ptr); }

extern DWORD GLogGate;                             // stand-in use only
struct FLogSettings { DWORD Field0; DWORD Flags; };
struct FLogOwner { unsigned char unk_0[0x930]; FLogSettings* Settings; };
extern FLogOwner* GLogOwner;                // stand-in use only
extern const TCHAR LogParam[];             // stand-in use only
const TCHAR* appStrfind(const TCHAR* Str, const TCHAR* Find);
// ParseParam: stand-in body.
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

// ParseCommand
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
    DWORD unk_28;                                 // 0x28
    UViewport** Viewports;                         // 0x2c (TArray data)
    INT ViewportsNum;
    INT ViewportsMax;
    DWORD Fields38[27];                            // 0x38..0xa4
    class UInteractionMaster* InteractionMaster;   // 0xa4
};

// Client+0xa4.
UBOOL HandleKey(INT Key, INT Unicode);
void NotifyKey(class UInteractionMaster* Master);

// UInteractionMaster::MasterProcessKeyType (versus-vd-10fa00): a body for the link alone
__declspec(noinline) UBOOL UInteractionMaster::MasterProcessKeyType(EInputKey Key, TCHAR Unicode)
{
    NotifyKey(this);
    UBOOL Result = HandleKey(Key, Unicode);
    NotifyKey(this);
    return Result;
}

void FArray_Remove(void* Array, INT Index, INT Count, INT ElementSize);
extern const TCHAR StatCommand[];              // stand-in use only

// FMemCache::CheckState: the recorded unit is versus-mem-cache-check-state. Its body is here for
// the link alone.
__declspec(noinline) void FMemCache::CheckState()
{
    FCacheItem *Item;
    for (Item = CacheItems; Item != LastItem; Item = Item->LinearNext) {
        if (Item->Id != 0) {
            FCacheItem *HashItem;
            for (HashItem = HashItems[GHash((DWORD)Item->Id)]; HashItem; HashItem = HashItem->HashNext)
                ;
        }
    }
    for (Item = UnusedItems; Item; Item = Item->LinearNext)
        ;
    for (INT i = 0; i < HASH_COUNT; i++) {
        for (Item = HashItems[i]; Item; Item = Item->HashNext) {
            for (FCacheItem *Other = Item->HashNext; Other; Other = Other->HashNext)
                ;
        }
    }
}

// FMemCache::Flush(QWORD Id, DWORD Mask, UBOOL IgnoreLocked);
// FAKEMATCH: the original is an ordinary member function; the link passes its
// object on the stack, which __stdcall imitates here.
void __stdcall FMemCache_Flush(FMemCache* This, QWORD Id, DWORD Mask, UBOOL IgnoreLocked);

// TArray<UObject*>.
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
extern FObjectArray GRootObjects;

void ExitURLDefaults();

extern FMemStack GEngineMem;
__declspec(noinline) void FMemStack::Exit()     // stand-in body
{
    ExitURLDefaults();
    FArray_Remove(this, 0, 1, 4);
}

// Object.
class FStatGraph
{
public:
    DWORD Field0;
    __declspec(noinline) ~FStatGraph() // stand-in body
    {
        ExitURLDefaults();
        FArray_Remove(this, 0, 0, 4);
    }
    __declspec(noinline) UBOOL Exec(const TCHAR* Cmd, FOutputDevice& Ar) // stand-in body
    {
        if (ParseCommand(&Cmd, StatCommand))
        {
            Ar.Log(StatCommand);
            return 1;
        }
        return 0;
    }
};
extern FStatGraph* GStatGraph;

class UGameEngine : public USubsystem, public FExec
{
public:
    UObject*    Cylinder;                          // 0x2c
    UClient*    Client;                            // 0x30
    UAudioSubsystem* Audio;                        // 0x34
    UObject*    unk_38;                           // 0x38
    DWORD       unk_3c;                           // 0x3c
    UMatchmakingSubsystem* Matchmaking;                       // 0x40
    UObject*    Field44;                           // 0x44

    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void Flush(UBOOL AllowPrecache);       // slot 27 (0x6c)
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual UBOOL Key(UViewport* Viewport, INT Key, INT Unicode); // slot 30
    void Destroy();
    UBOOL Exec(const TCHAR* Cmd, FOutputDevice& Ar);
    void ReleaseField34();
    void Serialize(FArchive& Ar);
};

// UGameEngine::ReleaseField34
void UGameEngine::ReleaseField34()
{
    if (Audio)
    {
        delete Audio;
        Audio = 0;
    }
}

// UGameEngine::Destroy
void UGameEngine::Destroy()
{
    GRootObjects.RemoveItem(this);
    Audio = 0;
    Client = 0;
    ExitURLDefaults();
    GEngineMem.Exit();
    GCache.Exit();
    if (GStatGraph)
    {
        delete GStatGraph;
        GStatGraph = 0;
    }
    UObject::Destroy();
}

// UGameEngine::Flush
void UGameEngine::Flush(UBOOL AllowPrecache)
{
    FMemCache_Flush(&GCache, 0, ~0ul, 0);
    if (Client)
        Client->Flush(AllowPrecache);
}

// UGameEngine::Serialize
void UGameEngine::Serialize(FArchive& Ar)
{
    UObject::Serialize(Ar);
    Ar << Cylinder << Client << Audio << unk_38 << Matchmaking << Field44;
}

// UGameEngine::Exec
UBOOL UGameEngine::Exec(const TCHAR* Cmd, FOutputDevice& Ar)
{
    if (GSys && GSys->Exec(Cmd, Ar))
        return 1;
    if (UObject::StaticExec(Cmd, Ar))
        return 1;
    if (GCache.Exec(Cmd, Ar))
        return 1;
    if (GExec && GExec->Exec(Cmd, Ar))
        return 1;
    if (Client && Client->Exec(Cmd, Ar))
        return 1;
    if (Audio && Audio->Exec(Cmd, Ar))
        return 1;
    if (Matchmaking && Matchmaking->Exec(Cmd, Ar))
        return 1;
    if (GStatGraph && GStatGraph->Exec(Cmd, Ar))
        return 1;
    if (ParseCommand(&Cmd, L"VER"))
    {
        if (Client)
        {
            UViewport* Viewport = Client->Viewports[0];
            UBOOL Valid = Viewport != 0;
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
    return 0;
}

// UGameEngine::Key
UBOOL UGameEngine::Key(UViewport* Viewport, INT Key, INT Unicode)
{
    if (!GIsRunning)
        return 0;
    UInteractionMaster* Master = Client->InteractionMaster;
    if (Master)
        return Master->MasterProcessKeyType((EInputKey)Key, Unicode);
    return 0;
}

void Escape(void*);
inline void* operator new(unsigned int, void* Where) { return Where; }
INT Driver_96cb0(UGameEngine* E, const TCHAR* Cmd, FOutputDevice* Ar, UViewport* V, INT K, INT U, void* Mem)
{
    Escape(new (Mem) UGameEngine);                 // emits the vtable
    Escape(&GMalloc);
    Escape(&GRootObjects);
    Escape(&GEngineMem);
    Escape(&GCache);
    Escape(&GStatGraph);
    Escape(&GIsRunning);
    Escape(&GExec);
    Escape(&GSys);
    E->Destroy();
    E->Flush(0);
    INT R = ((FExec*)E)->Exec(Cmd, *Ar);
    return R + E->Key(V, K, U);
}
