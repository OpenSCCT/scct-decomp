// remote_function.h -- what an actor uses to send a script function call over the network
//
// Offsets and vtable slots come from the retail code at 0x129530-0x129aa2; the members of actors,
// controllers and level information carry the names the retail script packages record. Virtual
// functions are numbered where the retail code does not show what they do.
#ifndef VERSUS_NET_REMOTE_FUNCTION_H
#define VERSUS_NET_REMOTE_FUNCTION_H

#include "../build.h"
#include "../core/archive_bytes.h"
#include "../core/memory_allocator.h"
#include "../core/app_memzero.h"
#include "../object/field_iterator.h"
#include "../core/output_device.h"
#include "../object/field.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "bunch_destroy.h"
#include "channels.h"
#include "net_driver.h"
#include "../object/property_base.h"
#include "../object/ufunction.h"
#include "../object/uclass.h"

class UPackageMap;
class AActor;
class ULevel;


enum { INDEX_NONE = -1 };

void appMemcpy(void *Dest, const void *Src, INT Count);

enum { CPF_Param = 0x80, CPF_ReturnParam = 0x400 };

// How a function runs. The names of all but the second are invented.
enum {
    FUNC_LocalCopy = 0x500,         // either bit: the function also runs where it is called
    FUNC_Net = 0x40,                // it is replicated
    FUNC_Reliable = 0x80,           // its call is sent again until it arrives
    FUNC_NoObject = 0x2000,         // it is called without an object
    FUNC_AllClients = 0x1000000     // the server sends its call to every client
};

// The number under which a class sends one of its fields.
struct FFieldNetCache {
    UObject *Field;
    short    FieldNetIndex;
};

inline DWORD GetTypeHash(const UObject *Object) { return Object ? Object->Index : 0; }

// Finds the entry of a field by the field.
struct FFieldNetMap {
    struct FPair {
        INT             HashNext;
        UObject        *Key;
        FFieldNetCache *Value;
    };
    FFieldNetCache *FindRef(UObject *Key) const
    {
        for (INT i = Hash[GetTypeHash(Key) & (HashCount - 1)]; i != INDEX_NONE;) {
            FPair *Pair = &Pairs[i];
            if (Pair->Key == Key)
                return Pair->Value;
            i = Pair->HashNext;
        }
        return 0;
    }

    FPair *Pairs;
    INT    PairNum;
    INT    PairMax;
    INT   *Hash;
    INT    HashCount;
};

// The fields a class replicates. Its layout is that of the two functions of 0xe1b50 and 0xe1be0.
class FClassNetCache {
public:
    FFieldNetCache *GetFromField(UObject *Field);
    INT GetMaxIndex() const { return FieldsBase + FieldCount; }

    short           FieldsBase;
    FClassNetCache *Super;
    BYTE            unk_8[0x10 - 0x8];
    INT             FieldCount;
    BYTE            unk_14[0x18 - 0x14];
    FFieldNetMap    FieldMap;
};

class UPackageMap : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void SerializeObject();
    virtual void SerializeName();
    virtual INT ObjectToIndex(UObject *Object);
    virtual void PairToObject();
    virtual void AddLinker();
    virtual void Compute();
    virtual void VirtualSlot29();
    virtual FClassNetCache *GetClassNetCache(UClass *Class);
};

// Retail emits each copy on its own and calls it.
template <class T> T *Cast(UObject *Object);

enum { ROLE_None, ROLE_DumbProxy, ROLE_SimulatedProxy, ROLE_AutonomousProxy, ROLE_Authority };
enum { NM_Standalone, NM_DedicatedServer, NM_ListenServer, NM_Client };

class ALevelInfo;

class APlayerController;

class AActor : public UObject {
public:
    virtual UBOOL ProcessRemoteFunction(UFunction *Function, void *Parms, FFrame *Stack);

    APlayerController *GetTopOwner();                           // name invented
    UActorChannel *FindChannel(UNetConnection *Connection);     // name invented
    ULevel *GetLevel() const { return XLevel; }

    BYTE        unk_28[0x104 - 0x28];
    AActor     *Owner;
    BYTE        unk_108[0x1a0 - 0x108];
    ALevelInfo *Level;
    ULevel     *XLevel;
    BYTE        unk_1a8[0x2de - 0x1a8];
    BYTE        Role;
    BYTE        unk_2df[0x2e8 - 0x2df];
    DWORD       bMustInitNetChannels : 1;
    DWORD       unk_2e8 : 14;
    DWORD       bDeleteMe : 1;
    BYTE        unk_2ec[0x2f4 - 0x2ec];
    DWORD       unk_2f4 : 16;
    DWORD       bIsAPlayerController : 1;
};

class ALevelInfo : public AActor {
public:
    BYTE unk_2f8[0x4a8 - 0x2f8];
    BYTE NetMode;
};

class APlayerController : public AActor {
public:
    static UClass PrivateStaticClass;

    BYTE     unk_2f8[0x4a4 - 0x2f8];
    UPlayer *Player;
};

// The player controller that owns the actor, 0xe1c10. Retail emits it on its own and calls it.
__declspec(noinline) inline APlayerController *AActor::GetTopOwner()
{
    AActor *Top = this;
    while (Top->Owner)
        Top = Top->Owner;
    if (Top->bIsAPlayerController)
        for (UStruct *Type = Top->Class; Type; Type = static_cast<UStruct *>(Type->SuperField))
            if (Type == &APlayerController::PrivateStaticClass)
                return static_cast<APlayerController *>(Top);
    return 0;
}

class ULevel : public UObject {
public:
    BYTE        unk_28[0xec - 0x28];
    UNetDriver *NetDriver;
};

#endif
