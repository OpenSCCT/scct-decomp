// uclass.h -- UClass, a class that scripts and the package files know
#ifndef VERSUS_OBJECT_UCLASS_H
#define VERSUS_OBJECT_UCLASS_H

#include "../core/containers.h"
#include "../core/guid.h"
#include "rep_record.h"
#include "state.h"

class AActor;

typedef void (UObject::*StaticConstructorType)();

// Another class that a class was compiled against.
struct FDependency {
    UClass *Class;
    UBOOL   Deep;
    DWORD   ScriptTextCRC;
};

#pragma pack(push, 4)
class UClass : public UState {
public:
    DWORD                 ClassFlags;
    UClass               *ClassWithin;              // what its objects have to lie inside
    FName                 ClassConfigName;
    TArray<FRepRecord>    ClassReps;                // the properties that go over the network
    TArray<UField *>      NetFields;
    TArray<BYTE>          Defaults;                 // the default object
    FGuid                 ClassGuid;
    FString               DefaultPropText;
    TArray<FDependency>   Dependencies;
    TArray<FName>         PackageImports;
    TArray<FName>         HideCategories;
    TArray<FName>         unk_f8;                   // four-byte elements
    void                (*ClassConstructor)(void *);
    StaticConstructorType ClassStaticConstructor;
    // A class divides the product of every class that extends it (0x3d750). The names are invented.
    DWORD                 Prime;
    DWORD                 PrimeProduct;

    UClass() : ClassWithin(&UObject::PrivateStaticClass) {}
    // How the static class objects start, before their package registers them. What the argument is for
    // is unknown: retail passes 0 (0x2d9bb0).
    explicit UClass(INT);
    UClass(ENativeConstructor, DWORD Size, DWORD Flags, UClass *InBaseClass, UClass *InWithinClass, FGuid InGuid,
        FName InName, FName InPackageName, FName InConfigName, DWORD InObjectFlags,
        void (*InConstructor)(void *), StaticConstructorType InStaticConstructor);
    void InitNative(ENativeConstructor, DWORD Size, DWORD Flags, UClass *InBaseClass, UClass *InWithinClass,
        FGuid InGuid, FName InName, FName InPackageName, FName InConfigName, DWORD InObjectFlags,
        void (*InConstructor)(void *), StaticConstructorType InStaticConstructor);
    static void InternalConstructor(void *Mem);

    virtual ~UClass();
    virtual void PostLoad();
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);
    virtual void Register();
    virtual void Bind();
    virtual void Link(FArchive &Ar, UBOOL LinkProperties);
    virtual const TCHAR *GetNameCPP();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UClass *GetSuperClass() const { return static_cast<UClass *>(SuperField); }
    // Both are in uclass_defaults.h.
    UObject *GetDefaultObject();
    AActor *GetDefaultActor();          // of a class of actors
    void AssignPrime();
    static void AssignAllPrimes();
};
#pragma pack(pop)

#endif // VERSUS_OBJECT_UCLASS_H
