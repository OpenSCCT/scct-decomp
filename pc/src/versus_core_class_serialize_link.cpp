// versus_core_class_serialize_link.cpp -- what UClass::Serialize calls, linked in as context
//
// Never a unit of its own, only ltcg_context: the link takes the register conventions from these
// bodies. The array serializers follow the units at RVA 0x3e260 and 0x1fd80; InitProperties
// follows RVA 0x177e0 as far as its parameters are read.
#include "versus_core_class_serialize.h"

void appMemcpy(void *Dest, const void *Src, INT Count);

// A count or an index that takes one to five bytes in the file.
struct FCompactIndex {
    INT Value;
};
#define AR_INDEX(Value) (*(FCompactIndex *)&(Value))

inline FArchive &operator<<(FArchive &Ar, BYTE &Value)
{
    Ar.Serialize(&Value, 1);
    return Ar;
}

__declspec(noinline) FArchive &operator<<(FArchive &Ar, FCompactIndex &Index)
{
    if (!Ar.IsLoading() && !Ar.IsSaving()) {
        Ar.Serialize(&Index.Value, 4);
        return Ar;
    }
    INT Original = Index.Value;
    DWORD V = Original >= 0 ? Original : -Original;
    BYTE B0 = (Original >= 0 ? 0 : 0x80) + (V < 0x40 ? V : (V & 0x3f) + 0x40);
    Index.Value = 0;
    Ar << B0;
    if (B0 & 0x40) {
        V >>= 6;
        BYTE B1 = V < 0x80 ? V : (V & 0x7f) + 0x80;
        Ar << B1;
        Index.Value = B1;
    }
    Index.Value = (Index.Value << 6) + (B0 & 0x3f);
    if (B0 & 0x80)
        Index.Value = -Index.Value;
    return Ar;
}

inline FArchive &operator<<(FArchive &Ar, FDependency &Dependency)
{
    return Ar << *(UObject **)&Dependency.Class << Dependency.Deep << Dependency.ScriptTextCRC;
}

#define SERIALIZE_ARRAY(T)                                                                       \
    __declspec(noinline) FArchive &operator<<(FArchive &Ar, TArray<T> &Array)                    \
    {                                                                                            \
        Array.CountBytes(Ar);                                                                    \
        if (Ar.IsLoading()) {                                                                    \
            INT NewNum;                                                                          \
            Ar << AR_INDEX(NewNum);                                                              \
            Array.Empty(NewNum);                                                                 \
            for (INT i = 0; i < NewNum; i++)                                                     \
                Ar << Array(Array.Add(1));                                                       \
        } else {                                                                                 \
            Ar << AR_INDEX(Array.ArrayNum);                                                      \
            for (INT i = 0; i < Array.ArrayNum; i++)                                             \
                Ar << Array(i);                                                                  \
        }                                                                                        \
        return Ar;                                                                               \
    }
SERIALIZE_ARRAY(FDependency)
SERIALIZE_ARRAY(FName)

class UField : public UObject {
public:
    virtual UStruct *GetInheritanceSuper();

    UField *SuperField;
    UField *Next;
};

class UProperty : public UField {
public:
    virtual void VirtualSlot3();
    virtual void CopySingleValue(void *Dest, void *Src, UObject *SuperObject);
    virtual void CopyCompleteValue(void *Dest, void *Src, UObject *SuperObject);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    INT GetSize() const { return ArrayDim * ElementSize; }

    short      ArrayDim;
    short      ElementSize;
    DWORD      PropertyFlags;
    INT        unk_38;
    INT        Offset;
    INT        unk_40[2];
    UProperty *ConstructorLinkNext;
};

class UBoolProperty : public UProperty {
public:
    static UClass PrivateStaticClass;
};

enum { CPF_Transient = 0x2000 };

inline UBOOL IsA(UObject *Object, UClass *Base)
{
    for (UClass *Test = Object->Class; Test; Test = Test->GetSuperClass())
        if (Test == Base)
            return 1;
    return 0;
}

struct FStructLinks {
    BYTE       unk_0[0x30];
    UField    *Children;                    // +0x30
    BYTE       unk_34[0x64 - 0x34];
    UProperty *ConstructorLink;             // +0x64
};
#define GetLinks(Struct) ((FStructLinks *)(Struct))

template<class T> class TFieldIterator {
public:
    TFieldIterator(UStruct *InStruct)
        : Struct(InStruct), Field(InStruct ? GetLinks(InStruct)->Children : 0)
    {
        IterateToNext();
    }
    operator UBOOL() { return Field != 0; }
    void operator++()
    {
        Field = Field->Next;
        IterateToNext();
    }
    T *operator*() { return (T *)Field; }
    T *operator->() { return (T *)Field; }
    __declspec(noinline) void IterateToNext()
    {
        while (Struct) {
            while (Field) {
                if (IsA(Field, T::StaticClass()))
                    return;
                Field = Field->Next;
            }
            Struct = ((UField *)Struct)->GetInheritanceSuper();
            if (Struct)
                Field = GetLinks(Struct)->Children;
        }
    }

    UStruct *Struct;
    UField  *Field;
};

// UObject::InitProperties
__declspec(noinline) void UObject::InitProperties(BYTE *Data, INT DataCount,
                                                  UClass *DefaultsClass, BYTE *Defaults,
                                                  INT DefaultsCount, UObject *DestObject,
                                                  UObject *SuperObject)
{
    INT Inited = sizeof(UObject);
    if (!Defaults && DefaultsClass && DefaultsClass->Defaults.Num()) {
        Defaults = &DefaultsClass->Defaults(0);
        DefaultsCount = DefaultsClass->Defaults.Num();
    }
    if (Defaults) {
        appMemcpy(Data + Inited, Defaults + Inited, DefaultsCount - Inited);
        Inited = DefaultsCount;
    }
    if (Inited < DataCount)
        appMemzero(Data + Inited, DataCount - Inited);
    if (SuperObject) {
        BYTE *ClassDefaults = &DefaultsClass->Defaults(0);
        for (TFieldIterator<UProperty> It(DestObject->Class); It; ++It) {
            if (It->PropertyFlags & CPF_Transient) {
                if (IsA(*It, &UBoolProperty::PrivateStaticClass))
                    It->CopySingleValue(Data + It->Offset, ClassDefaults + It->Offset, 0);
                else
                    appMemcpy(Data + It->Offset, ClassDefaults + It->Offset, It->GetSize());
            }
        }
    }
    if (DefaultsClass) {
        for (UProperty *It = GetLinks(DefaultsClass)->ConstructorLink; It;
             It = It->ConstructorLinkNext) {
            if (It->Offset < DefaultsCount) {
                appMemzero(Data + It->Offset, It->GetSize());
                It->CopyCompleteValue(Data + It->Offset, Defaults + It->Offset,
                                      SuperObject ? SuperObject : DestObject);
            }
        }
    }
}

const TCHAR *GetLocalizedPackageName(FName Package);
void appLoadLocalized(const TCHAR *Section, FName Name, UObject *Object);

// UObject::LoadLocalized, as far as it reads the object
__declspec(noinline) void UObject::LoadLocalized()
{
    if (!(Class->ClassFlags & 0x20))
        return;
    const TCHAR *Section = GetLocalizedPackageName(Index == INDEX_NONE ? Class->Name : Name);
    appLoadLocalized(Section, Index == INDEX_NONE ? Class->Name : Name, this);
}
