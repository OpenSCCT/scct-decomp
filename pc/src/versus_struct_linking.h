// versus_struct_linking.h -- structures, states and classes, as their linking lays them out
//
// Offsets and vtable slots come from the retail code at 0x3bf80-0x3d390. Virtual functions are
// numbered where the retail code does not show what they do.
#ifndef VERSUS_STRUCT_LINKING_H
#define VERSUS_STRUCT_LINKING_H

#include "versus_core_base.h"
#include "versus_core_field_hash.h"

typedef unsigned __int64 QWORD;

enum { CPF_Net = 0x20, CPF_Config = 0x4000 };
enum { FUNC_Net = 0x40 };
enum {
    CLASS_Inherit = 0x4f86ec    // the flags a class takes from the one it extends
};

void appMemcpy(void *Dest, const void *Src, INT Count);

class UClass;
class UStruct;

class FArchive {
public:
    virtual ~FArchive() {}
    virtual void Serialize(void *Data, INT Length) {}
    virtual void SerializeBits(void *Data, INT LengthBits) {}
    virtual void SerializeInt(DWORD &Value, DWORD Max) {}
    virtual void Preload(class UObject *Object) {}
    virtual void CountBytes(DWORD Count, DWORD Max) {}
    // The compiler lays out these two in reverse.
    virtual FArchive &operator<<(FName &Name) { return *this; }
    virtual FArchive &operator<<(class UObject *&Object) { return *this; }
    virtual void Virtual08() {}
    virtual void Virtual09() {}
    virtual INT Tell() { return -1; }
    virtual void Virtual11() {}
    virtual void Virtual12() {}
    virtual void Virtual13() {}
    virtual void Virtual14() {}
    virtual void Seek(INT Position) {}

    FArchive()
        : ArVer(175), ArNetVer(2000), ArLicenseeVer(0), ArIsLoading(0), ArIsSaving(0),
          ArIsTrans(0), ArIsPersistent(0), ArForEdit(1), ArForClient(1), ArForServer(1),
          ArIsError(0), ArIsCriticalError(0), unk_34(3), unk_38(0), unk_3c(-1)
    {
    }
    INT Ver() const { return ArVer; }
    UBOOL IsLoading() const { return ArIsLoading; }
    UBOOL IsSaving() const { return ArIsSaving; }
    UBOOL IsTrans() const { return ArIsTrans; }
    UBOOL IsPersistent() const { return ArIsPersistent; }

protected:
    INT ArVer;
    INT ArNetVer;
    INT ArLicenseeVer;
    UBOOL ArIsLoading;
    UBOOL ArIsSaving;
    UBOOL ArIsTrans;
    UBOOL ArIsPersistent;
    UBOOL ArForEdit;
    UBOOL ArForClient;
    UBOOL ArForServer;
    UBOOL ArIsError;
    UBOOL ArIsCriticalError;
    INT unk_34;
    INT unk_38;
    INT unk_3c;
};

class UObject {
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual ~UObject();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);
    virtual void Virtual11();
    virtual void Virtual12();
    virtual void Virtual13();
    virtual void Virtual14();
    virtual void Virtual15();
    virtual void Virtual16();
    virtual void Virtual17();
    virtual void Virtual18();
    virtual void Register();
    virtual void Virtual20();
    virtual void Virtual21();
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();

    INT GetIndex() const { return Index; }
    FName GetFName() const { return Name; }
    const TCHAR *GetName() const { return *Name; }
    UObject *GetOuter() const { return Outer; }
    UClass *GetClass() const { return Class; }
    UBOOL IsA(const UClass *Base) const;
    // The copy of IsA that retail keeps out of line, at 0x4bc0. It also accepts a missing class.
    UBOOL IsKindOf(const UClass *Base) const;
    void ConditionalRegister();
    void LoadConfig(UBOOL bPropagate = 0, UClass *Class = 0, const TCHAR *Filename = 0);
    void LoadLocalized();
    void AddObject(INT InIndex);
    static UObject *StaticFindObject(UClass *ObjectClass, UObject *InOuter, FName PackageName,
        FName GroupName, FName ObjectName, UBOOL ExactClass);
    static UObject *StaticAllocateObject(UClass *ObjectClass, UObject *InOuter, FName InName,
        DWORD SetFlags, UObject *Template, FOutputDevice *Error, UObject *Ptr,
        UObject *SuperObject);
    static void InitProperties(BYTE *Data, INT DataCount, UClass *DefaultsClass, BYTE *Defaults,
        INT DefaultsCount, UObject *DestObject, UObject *SuperObject);

    INT Index;
    UObject *HashNext;
    void *StateFrame;
    void *_Linker;
    INT _LinkerIndex;
    UObject *Outer;
    DWORD ObjectFlags;
    FName Name;
    UClass *Class;

    static TArray<UObject *> GObjObjects;
    static TArray<INT> GObjAvailable;
    static UObject *GObjHash[4096];
};

class UField : public UObject {
public:
    virtual UClass *GetOwnerClass();
    virtual INT GetPropertiesSize();
    virtual UStruct *GetInheritanceSuper();

    UField *SuperField;
    UField *Next;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UProperty : public UField {
public:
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

// A property that is replicated, or one element of it.
struct FRepRecord {
    UProperty *Property;
    INT Index;
    FRepRecord(UProperty *InProperty, INT InIndex) : Property(InProperty), Index(InIndex) {}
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

inline UBOOL UObject::IsA(const UClass *Base) const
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

// Walks the fields of class T in a structure and the structures it inherits from.
template <class T> class TFieldIterator {
public:
    TFieldIterator(UStruct *InStruct)
        : Struct(InStruct), Field(InStruct ? InStruct->Children : 0)
    {
        IterateToNext();
    }
    operator UBOOL() { return Field != 0; }
    void operator++()
    {
        Field = Field->Next;
        IterateToNext();
    }
    T *operator*() { return static_cast<T *>(Field); }
    T *operator->() { return static_cast<T *>(Field); }
    __declspec(noinline) void IterateToNext()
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

protected:
    UStruct *Struct;
    UField *Field;
};

#endif
