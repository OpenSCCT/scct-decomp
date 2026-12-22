// versus_script_object_types.h -- names, objects, fields and classes, as the actor headers need them
#ifndef VERSUS_SCRIPT_OBJECT_TYPES_H
#define VERSUS_SCRIPT_OBJECT_TYPES_H

#include "versus_build.h"
#include "unreal_types.h"
#include "unreal_math.h"
#include "unreal_containers.h"

enum EName {
#define REGISTER_NAME(symbol, index, flags, text) NAME_##symbol = index,
#include "versus_hardcoded_names.inl"
#undef REGISTER_NAME
};

class FName {
public:
    INT Index;
    FName() {}
    FName(EName Name) : Index(Name) {}
    INT GetIndex() const { return Index; }
    UBOOL operator==(const FName &Other) const { return Index == Other.Index; }
    UBOOL operator!=(const FName &Other) const { return Index != Other.Index; }
};

struct FBox {
    FVector Min;
    FVector Max;
};

struct FMatrix {
    FMatrix operator*(const FMatrix &Other) const;

    FLOAT M[4][4];
};

struct FPointRegion {
    class AZoneInfo *Zone;
    INT iLeaf;
    INT ZoneNumber;
};

class FArchive;
class FOutputDevice;
class UClass;
class UFunction;
class UProperty;
class UPackageMap;
class UActorChannel;
struct FFrame;
struct FGuid;
struct FPropertyRetirement;

class FUnknown {
public:
    virtual DWORD __stdcall QueryInterface(const FGuid &RefIID, void **InterfacePtr);
    virtual DWORD __stdcall AddRef();
    virtual DWORD __stdcall Release();
};

#pragma pack(push, 4)
struct FStateFrame {
    BYTE unk_0[0x1c];
    unsigned __int64 ProbeMask;
};
#pragma pack(pop)

// Core.Object: 0x28 bytes
class UObject : public FUnknown {
public:
    virtual ~UObject();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);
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

    static UObject *StaticFindObject(UClass *ObjectClass, UObject *InOuter, FName Package,
                                     FName Group, FName ObjectName, UBOOL ExactClass);
    static UObject *StaticAllocateObject(UClass *ObjectClass, UObject *InOuter, FName InName,
                                         DWORD SetFlags, UObject *Template, FOutputDevice *Error,
                                         UObject *Ptr, UObject *SubobjectRoot);
    static UObject *StaticLoadObject(UClass *ObjectClass, UObject *InOuter, FName PackageName,
                                     FName GroupName, FName ObjectName, const TCHAR *Filename,
                                     DWORD LoadFlags, UPackageMap *Sandbox);
    UFunction *FindFunctionChecked(FName InName, UBOOL Global = 0);
    UBOOL IsA(UClass *SomeBase) const;
    UBOOL IsValid();
    UBOOL IsProbing(FName ProbeName) const
    {
        return ProbeName.GetIndex() < 300 || ProbeName.GetIndex() >= 364 || !StateFrame
            || (StateFrame->ProbeMask
                & ((unsigned __int64)1 << (ProbeName.GetIndex() - 300)));
    }

    INT Index;
    UObject *HashNext;
    FStateFrame *StateFrame;
    UObject *Linker;            // the package file the object came from
    INT LinkerIndex;
    UObject *Outer;
    DWORD ObjectFlags;
    FName Name;
    UClass *Class;
};

class UField : public UObject {
public:
    virtual ~UField();
    virtual void AddCppProperty(UProperty *Property);
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual INT GetPropertiesSize();

    UField *SuperField;
    UField *Next;
};

// Core.Class: 0x114 bytes
class UClass : public UField {
public:
    BYTE unk_30[0xac - 0x30];
    TArray<BYTE> Defaults;
    BYTE unk_b8[0x104 - 0xb8];
    void (*ClassConstructor)(void *Memory);     // +0x104
    BYTE unk_108[0x114 - 0x108];
};

#include "versus_property.h"

#endif
