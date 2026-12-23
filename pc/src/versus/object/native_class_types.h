#ifndef VERSUS_OBJECT_NATIVE_CLASS_TYPES_H
#define VERSUS_OBJECT_NATIVE_CLASS_TYPES_H

#include "../core/name.h"
#include "../core/registration_arrays.h"
#include "../core/output_device.h"
#include "field.h"

class FArchive;
class FOutputDevice;
struct FFrame;
class UClass;
class UProperty;
class UStruct;
class UFunction;
class ULinkerLoad;
struct FStateFrame;
struct FScriptDelegate;

class UPackageMap;

struct FGuid {
    DWORD A, B, C, D;

    FGuid() {}
    FGuid(DWORD InA, DWORD InB, DWORD InC, DWORD InD)
        : A(InA), B(InB), C(InC), D(InD) {}
};

typedef void (UObject::*StaticConstructorType)();

// The package registrar initializes live stock objects before they join the object table.
extern UObject *GAutoRegister;

// Script bytecode uses FSArray, whose allocation and growth are tagged by name.
struct FSArray {
    BYTE *Data;
    INT Num;

    FSArray() : Data(0), Num(0) {}
    INT Add(INT Count, INT ElementSize);
    INT __stdcall AddZeroed(INT ElementSize, INT Count);
    void Empty()
    {
        Num = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
    }
};

class UStruct : public UField {
public:
    virtual ~UStruct();
    virtual UStruct *GetInheritanceSuper();
    virtual void Link(FArchive &Ar, UBOOL Props);
    virtual void SerializeBin(FArchive &Ar, BYTE *Data, INT MaxReadBytes);
    virtual void SerializeTaggedProperties(FArchive &Ar, BYTE *Data, UClass *DefaultsClass);
    virtual void DestroyStructData(BYTE *Data);
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();

    UField *Children;
    INT PropertiesSize;
    FName FriendlyName;
    FSArray Script;
    class UTextBuffer *ScriptText;
    UTextBuffer *CppText;
    INT unk_4c;
    INT unk_50;
    UProperty *unk_54;
    UProperty *PropertyLink;
    UProperty *unk_5c;
    UProperty *unk_60;
    UProperty *ConstructorLink;

    static UClass PrivateStaticClass;

    void *operator new(unsigned int, UObject *InOuter, FName InName, DWORD Flags = 0)
    {
        return StaticAllocateObject(&PrivateStaticClass, InOuter, InName, Flags);
    }
    UStruct(UStruct *InSuper)
        : UField(InSuper), PropertiesSize(InSuper ? InSuper->GetPropertiesSize() : 0),
          FriendlyName(GetFName()), PropertyLink(0) {}

    void InitNative(ENativeConstructor Ctor, DWORD Size, FName InName,
                    FName InPackage, DWORD Flags, UStruct *Super);
};

struct FFieldHashEntry {
    UField *Field;
    INT Next;
};

struct FFieldHash {
    INT HashCount;
    FFieldHashEntry *Entries;
};

#pragma pack(push, 4)
class UState : public UStruct {
public:
    virtual ~UState();

    unsigned __int64 ProbeMask;
    unsigned __int64 IgnoreMask;
    DWORD StateFlags;
    _WORD LabelTableOffset;
    FFieldHash FieldHash;

    void InitNative(ENativeConstructor Ctor, DWORD Size, FName InName,
                    FName InPackage, DWORD Flags, UStruct *Super);
};

// The array destructors establish the element widths even where their names are open.
struct UnkType_4;
struct UnkType_8;
struct UnkType_C;

class UClass : public UState {
public:
    virtual ~UClass();
    // Native class storage is constructed with a zero word before package registration.
    // The original type of that unused constructor argument is unknown.
    explicit UClass(INT);

    DWORD ClassFlags;
    UClass *ClassWithin;
    FName ClassConfigName;
    TArray<UnkType_8> unk_94;
    TArray<UnkType_4> NetFields;
    TArray<BYTE> Defaults;
    UObject *GetDefaultObject() { return (UObject *)&Defaults(0); }
    FGuid ClassGuid;
    FString DefaultPropText;
    TArray<UnkType_C> Dependencies;
    TArray<UnkType_4> PackageImports;
    TArray<FName> HideCategories;
    TArray<UnkType_4> unk_f8;
    void (*ClassConstructor)(void *);
    StaticConstructorType ClassStaticConstructor;
    BYTE unk_10c[8];
    static UClass PrivateStaticClass;

    void InitNative(ENativeConstructor Ctor, DWORD Size, DWORD Flags, UClass *InBaseClass,
                    UClass *InWithinClass, FGuid InGuid, FName InName, FName InPackage,
                    FName InConfigName, DWORD InObjectFlags, void (*InConstructor)(void *),
                    StaticConstructorType InStaticConstructor);
};
#pragma pack(pop)

#endif
