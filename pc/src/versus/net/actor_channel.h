// actor_channel.h -- actor channels: the network side of one replicated actor
//
// Offsets come from the code of the channel functions. Member names that the script packages do
// not record are descriptive.
#ifndef VERSUS_NET_ACTOR_CHANNEL_H
#define VERSUS_NET_ACTOR_CHANNEL_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/integer_types.h"
#include "../core/memory_allocator.h"
#include "../object/field_hash.h"
#include "../core/name.h"
#include "../core/feedback_context.h"
#include "../math/core_math.h"
#include "../object/rep_record.h"
#include "../object/field.h"
#include "../core/containers.h"
#include "bit_reader_read_bit.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"
#include "../core/array_clear.h"
#include "../core/array_remove.h"
#include "../core/array_add_item.h"
#include "../actor/net_role.h"
#include "../actor/actor_types.h"
#include "net_driver.h"
#include "channels.h"
#include "../object/property_base.h"
#include "../object/ufunction.h"
#include "../object/uclass.h"

#define SLOT(n) virtual void VirtualSlot##n();

enum ENetMode { NM_Standalone, NM_DedicatedServer, NM_ListenServer, NM_Client };

class ULevel;

template <class T> inline void *operator new(unsigned int Size, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

enum { CPF_Param = 0x80, CPF_ReturnParm = 0x400, CPF_NeedCtorLink = 0x400000 };
enum { CASTCLASS_UProperty = 0x8000, CASTCLASS_UBoolProperty = 0x20000,
       CASTCLASS_UFunction = 0x80000 };                          // names invented

UObject *__stdcall FindFieldInHash(UState *Struct, FFieldHash *Hash, FName InName);

// The object as a T if its class has the flags of T.
inline UProperty *CastToProperty(UObject *Object)
{
    return Object && (Object->GetClass()->ClassFlags & CASTCLASS_UProperty)
               ? (UProperty *)Object : 0;
}

inline UFunction *CastToFunction(UObject *Object)
{
    return Object && (Object->GetClass()->ClassFlags & CASTCLASS_UFunction)
               ? (UFunction *)Object : 0;
}

template <class T> T *Cast(UObject *Object);

// The function by its name, from the current state or else from the class.
// The field of an object, looked up in its state before its class.
inline UObject *UObject::FindObjectField(FName InName, UBOOL)
{
    if (StateFrame && StateFrame->StateNode) {
        UObject *Field = FindFieldInHash(StateFrame->StateNode, &StateFrame->StateNode->FieldHash, InName);
        if (Field)
            return Field;
    }
    return FindFieldInHash(Class, &Class->FieldHash, InName);
}

inline UFunction *UObject::FindFunction(FName InName, UBOOL)
{
    return CastToFunction(FindObjectField(InName));
}

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    if (!SomeBase)
        return 1;
    for (UStruct *Test = Class; Test; Test = Test->GetSuperStruct())
        if (Test == SomeBase)
            return 1;
    return 0;
}

// Goes through the properties of a structure and of its parents.
class TPropertyIterator {
public:
    TPropertyIterator(UStruct *InStruct)
        : Struct(InStruct), Field(InStruct ? InStruct->Children : 0)
    {
        IterateToNext();
    }
    operator UBOOL() const { return Field != 0; }
    UProperty *operator*() const { return (UProperty *)Field; }
    void operator++()
    {
        Field = Field->Next;
        IterateToNext();
    }
    void IterateToNext();

private:
    UStruct *Struct;
    UField  *Field;
};

// The replicated fields of one class by network index. A chain runs to the parent classes.
struct FFieldNetCache {
    UField *Field;
    SWORD   FieldNetIndex;
};

// A hash from a field to its entry in the cache.
struct FFieldNetPair {
    INT             HashNext;
    UObject        *Key;
    FFieldNetCache *Value;
};

struct FFieldNetHash {
    FFieldNetPair *Pairs;
    INT            PairNum;
    INT            PairMax;
    INT           *Hash;
    INT            HashCount;

    FFieldNetCache *FindRef(UObject *Key)
    {
        for (INT i = Hash[(Key ? Key->Index : 0) & (HashCount - 1)]; i != -1;) {
            FFieldNetPair *Pair = &Pairs[i];
            if (Pair->Key == Key)
                return Pair->Value;
            i = Pair->HashNext;
        }
        return 0;
    }
};

class FClassNetCache {
public:
    SWORD                  FieldsBase;
    FClassNetCache        *Super;
    UClass                *Class;
    TArray<FFieldNetCache> Fields;         // 0x0c

    FFieldNetHash          Map;            // 0x18, finds a field's entry
    FFieldNetCache *GetFromField(UObject *Field);
    INT GetMaxIndex() const { return Fields.Num() + FieldsBase; }
    FFieldNetCache *GetFromIndex(INT Index)
    {
        for (FClassNetCache *Cache = this; Cache; Cache = Cache->Super)
            if (Index >= Cache->FieldsBase && Index < Cache->FieldsBase + Cache->Fields.Num())
                return &Cache->Fields(Index - Cache->FieldsBase);
        return 0;
    }
};

class UPackageMap : public UObject {
public:
    SLOT(22) SLOT(23) SLOT(24)
    virtual INT ObjectToIndex(UObject *Object);
    SLOT(26) SLOT(27) SLOT(28) SLOT(29)
    virtual FClassNetCache *GetClassNetCache(UClass *Class);
};

class ALevelInfo : public UObject {
public:
    BYTE unk_28[0x4a8 - 0x28];
    BYTE NetMode;               // 0x4a8
};

class APlayerController;

class AActor : public UObject {
public:
    static UClass PrivateStaticClass;

    SLOT(22)
    virtual INT *GetOptimizedRepList(BYTE *Recent, struct FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29) SLOT(30) SLOT(31) SLOT(32) SLOT(33)
    SLOT(34)
    virtual void PreNetReceive(void *Saved);        // the actor's state before and after
    virtual void PostNetReceive(void *Saved);

    BYTE             unk_28[0x80 - 0x28];
    FVector          Location;              // 0x80
    BYTE             unk_8c[0xe0 - 0x8c];
    FRotator         Rotation;              // 0xe0
    BYTE             unk_ec[0x18];
    AActor          *Owner;                 // 0x104
    BYTE             unk_108[0x4];
    FActorNetChannel ActorNetChannels[4];   // 0x10c
    BYTE             unk_12c[0x194 - 0x12c];
    AActor          *Instigator;            // 0x194
    BYTE             unk_198[0x8];
    ALevelInfo      *Level;                 // 0x1a0
    ULevel          *XLevel;
    BYTE             unk_1a8[0x2dd - 0x1a8];
    BYTE             RemoteRole;            // 0x2dd
    BYTE             Role;
    BYTE             unk_2df[0x9];
    DWORD            bMustInitNetChannels : 1; // 0x2e8
    DWORD            unk_2e8_1 : 10;
    DWORD            bStatic : 1;
    DWORD            unk_2e8_12 : 2;
    DWORD            bNoDelete : 1;
    DWORD            unk_2e8_15 : 17;
    DWORD            bNetTemporary : 1;     // 0x2ec
    DWORD            bOnlyRelevantToOwner : 1;
    DWORD            bNetDirty : 1;
    DWORD            unk_2ec_3 : 5;
    DWORD            bTearOff : 1;
    DWORD            unk_2ec_9 : 2;
    DWORD            bNetInitialRotation : 1;
    DWORD            unk_2ec_12 : 20;
    DWORD            unk_2f0 : 31;
    DWORD            bNetInitial : 1;
    DWORD            bNetOwner : 1;         // 0x2f4
    DWORD            unk_2f4_1 : 15;
    DWORD            bIsAPlayerController : 1;
    DWORD            unk_2f4_17 : 15;

    void SetPair(UNetConnection *Connection, UActorChannel *Channel);
    void ClearPair(UNetConnection *Connection);
    APlayerController *GetTopPlayerOwner();
    void eventPostNetBeginPlay()
    {
        ProcessEvent(FindFunctionChecked(NAME_PostNetBeginPlay), 0);
    }
    void eventTornOff() { ProcessEvent(FindFunctionChecked(NAME_TornOff), 0); }
};

class APlayerController : public AActor {
public:
    static UClass PrivateStaticClass;
    void eventReadyOnClient();

    BYTE     unk_2f8[0x4a4 - 0x2f8];
    UPlayer *Player;            // 0x4a4
};

// The actor as a player controller, zero if it is none.
inline APlayerController *CastToPlayerController(AActor *Actor)
{
    if (Actor->bIsAPlayerController)
        for (UStruct *C = Actor->Class; C; C = C->GetSuperStruct())
            if (C == &APlayerController::PrivateStaticClass)
                return (APlayerController *)Actor;
    return 0;
}

// The player controller that owns the actor in the end, zero if there is none.
inline APlayerController *AActor::GetTopPlayerOwner()
{
    AActor *Test = this;
    while (Test->Owner)
        Test = Test->Owner;
    return CastToPlayerController(Test);
}

class ULevel : public UObject {
public:
    AActor *SpawnActor(UClass *Class, FName InName, const FVector &Location,
                       const FRotator &Rotation, AActor *Template, UBOOL bNoCollisionFail,
                       UBOOL bRemoteOwned, AActor *Owner, class APawn *Instigator);
};

#pragma pack(push, 4)
#pragma pack(pop)

class UViewport : public UPlayer {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

#pragma pack(push, 4)

#pragma pack(pop)

void SerializeCompressedVector(FArchive &Ar, FVector &V);
void SerializeCompressedRotator(FArchive &Ar, FRotator &R);
void SerializeInitialMovement(FArchive &Ar, UActorChannel *Channel, FVector &Location,
                              FRotator &Rotation, UBOOL bRotation);

#endif
