// struct_linking.h -- structures, states and classes, as their linking lays them out
//
// Offsets and vtable slots come from the retail code at 0x3bf80-0x3d390. Virtual functions are
// numbered where the retail code does not show what they do.
#ifndef VERSUS_OBJECT_STRUCT_LINKING_H
#define VERSUS_OBJECT_STRUCT_LINKING_H

#include "../core/base.h"
#include "field_hash.h"
#include "../core/archive.h"
#include "field_iterator.h"
#include "rep_record.h"
#include "field.h"

typedef unsigned __int64 QWORD;

enum { CPF_Net = 0x20, CPF_Config = 0x4000 };
enum { FUNC_Net = 0x40 };
enum {
    CLASS_Inherit = 0x4f86ec    // the flags a class takes from the one it extends
};

void appMemcpy(void *Dest, const void *Src, INT Count);

class UClass;
class UStruct;

class UProperty : public UField {
public:
    virtual UStruct *GetInheritanceSuper();
virtual void Link(FArchive &Ar, UProperty *Previous);
    virtual UBOOL Identical(const void *A, const void *B) const;
    virtual void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const;
    virtual void Virtual31();
    virtual void Virtual32();
    virtual void Virtual33();
    virtual void Virtual34();
    virtual void Virtual35();
    virtual void Virtual36();
    virtual void Virtual37();
    virtual void Virtual38();
    virtual BYTE GetID() const;

    // Whether one element is the same in two objects; a missing object holds zeros.
    UBOOL Matches(const BYTE *A, const BYTE *B, INT Index) const
    {
        INT Place = Offset + Index * ElementSize;
        return Identical(A + Place, B ? B + Place : 0);
    }
    INT GetSize() const { return ArrayDim * ElementSize; }

    short ArrayDim;
    short ElementSize;
    DWORD PropertyFlags;
    INT unk_38;
    INT Offset;
    UProperty *PropertyLinkNext;
    UProperty *ConfigLinkNext;
    UProperty *unk_48;
    UProperty *ConstructorLinkNext;
    UProperty *RepOwner;
    _WORD RepOffset;
    _WORD RepIndex;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// A structure's code; the engine's array without a capacity.
class TScript {
public:
    BYTE &operator()(INT Index) { return Data[Index]; }

protected:
    BYTE *Data;
    INT ArrayNum;
};

class UStruct : public UField {
public:
    virtual UStruct *GetInheritanceSuper();
virtual void Link(FArchive &Ar, UBOOL bLinkProperties);
    virtual void Virtual29();
    virtual void SerializeTaggedProperties(FArchive &Ar, BYTE *Data, UClass *DefaultsClass);
    virtual void DestroyStructData(BYTE *Data);
    virtual void SerializeExpr(INT &Code, FArchive &Ar);

    UStruct *GetSuperStruct() const { return static_cast<UStruct *>(SuperField); }

    UField *Children;
    INT PropertiesSize;
    FName FriendlyName;
    TScript Script;
    INT unk_44[5];
    UProperty *ConstructorLink;
    UProperty *PropertyLink;
    UProperty *ConfigLink;
    UProperty *unk_64;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UFunction : public UStruct {
public:
    UFunction *GetSuperFunction() const { return static_cast<UFunction *>(SuperField); }

    DWORD FunctionFlags;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// One field in a state's table from names to fields.
struct FFieldHashEntry {
    UField *Field;
    INT Next;           // the next entry with the same hash, or 0
};

class UState : public UStruct {
public:
    virtual void Link(FArchive &Ar, UBOOL bLinkProperties);

    QWORD ProbeMask;
    QWORD IgnoreMask;
    DWORD StateFlags;
    _WORD LabelTableOffset;
    FFieldHash FieldHash;
};

// The list of fields that are replicated; it owns its memory.
template <> class TArray<UField *> : public FArray {
public:
    UField *&operator()(INT Index) { return static_cast<UField **>(Data)[Index]; }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(UField *)); }
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
    void Shrink()
    {
        if (ArrayMax != ArrayNum) {
            ArrayMax = ArrayNum;
            Data = GMalloc->Realloc(Data, ArrayMax * sizeof(UField *), L"FArray");
        }
    }
};

// The list of them; it owns its memory.
template <> class TArray<FRepRecord> : public FArray {
public:
    TArray() { Data = 0; ArrayNum = 0; ArrayMax = 0; }
    ~TArray();
    TArray &operator=(const TArray &Other)
    {
        if (this != &Other) {
            FArray::Empty(sizeof(FRepRecord), Other.Num());
            appMemcpy(Data, Other.Data, Other.Num() * sizeof(FRepRecord));
            ArrayNum = Other.ArrayNum;
        }
        return *this;
    }
    FRepRecord &operator()(INT Index) { return static_cast<FRepRecord *>(Data)[Index]; }
};

inline void *operator new(unsigned int, TArray<FRepRecord> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(FRepRecord));
    return &Array(Index);
}

class UClass : public UState {
public:
    virtual void Register();
    virtual void Link(FArchive &Ar, UBOOL bLinkProperties);

    UClass *GetSuperClass() const { return static_cast<UClass *>(SuperField); }
    UObject *GetDefaultObject() { return reinterpret_cast<UObject *>(&Defaults(0)); }

    DWORD ClassFlags;
    UClass *ClassWithin;
    FName ClassConfigName;
    TArray<FRepRecord> ClassReps;
    TArray<UField *> NetFields;
    TArray<BYTE> Defaults;
    INT unk_b8[19];
    void (*ClassConstructor)(void *);
    void (UObject::*ClassStaticConstructor)();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

inline UBOOL UObject::IsA(UClass *Base) const
{
    for (const UClass *Type = Class; Type; Type = Type->GetSuperClass())
        if (Type == Base)
            return 1;
    return 0;
}

template <class T> inline T *Cast(UObject *Object)
{
    return Object && Object->IsA(T::StaticClass()) ? static_cast<T *>(Object) : 0;
}

template <class T, DWORD ClassFlag>
__declspec(noinline) void TFieldIterator<T, ClassFlag>::IterateToNext()
{
    while (Struct) {
        while (Field) {
            if (Field->IsA(T::StaticClass()))
                return;
            Field = Field->Next;
        }
        Struct = Struct->GetInheritanceSuper();
        if (Struct)
            Field = Struct->Children;
    }
}

#endif
