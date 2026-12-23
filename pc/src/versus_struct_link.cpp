// versus_struct_link.cpp -- lays out a structure's properties and strings them on their lists

#include "versus_struct_linking.h"

extern "C" int __cdecl memcmp(const void *A, const void *B, unsigned int Count);

enum { CPF_400000 = 0x400000 };     // meaning not known; its properties get a list of their own

class UBoolProperty : public UProperty {
public:
    DWORD BitMask;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UObjectProperty : public UProperty {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UStructProperty : public UProperty {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UArrayProperty : public UProperty {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// A fourth kind of property that owns memory; its class is at 0x10cc8958.
class UnnamedProperty_10cc8958 : public UProperty {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

inline INT Align(INT Value, INT Alignment)
{
    return (Value + Alignment - 1) & ~(Alignment - 1);
}

inline INT appMemcmp(const void *A, const void *B, INT Count)
{
    return memcmp(A, B, Count);
}

inline DWORD GetTypeHash(const UObject *Object)
{
    return Object ? Object->GetIndex() : 0;
}

// The part of an array that gives its memory back.
class FOwnedArray : public FArray {
public:
    FOwnedArray() { Data = 0; ArrayNum = 0; ArrayMax = 0; }
    ~FOwnedArray()
    {
        if (Data)
            GMalloc->Free(Data);
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
};

// The engine's hash map from objects to integers.
class FObjectMap {
public:
    struct FPair {
        INT HashNext;
        UObject *Key;
        INT Value;
        FPair(UObject *const &InKey, const INT &InValue) : Key(InKey), Value(InValue) {}
    };

    // The pairs; the list owns its memory.
    class FPairArray : public FOwnedArray {
    public:
        ~FPairArray() { FArray::Remove(0, ArrayNum, sizeof(FPair)); }
        FPair &operator()(INT Index) { return static_cast<FPair *>(Data)[Index]; }
    };

    FObjectMap() : Hash(0), HashCount(8) { Rehash(); }
    ~FObjectMap()
    {
        if (Hash)
            GMalloc->Free(Hash);
        Hash = 0;
        HashCount = 0;
    }
    INT &Set(UObject *const &InKey, const INT &InValue)
    {
        INT i = Hash[GetTypeHash(InKey) & (HashCount - 1)];
        while (i != -1) {
            FPair &Pair = Pairs(i);
            if (Pair.Key == InKey) {
                Pair.Value = InValue;
                return Pair.Value;
            }
            i = Pair.HashNext;
        }
        return Add(InKey, InValue);
    }
    INT *Find(UObject *const &Key)
    {
        for (INT i = Hash[GetTypeHash(Key) & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext)
            if (Pairs(i).Key == Key)
                return &Pairs(i).Value;
        return 0;
    }
    void Rehash();
    INT &Add(UObject *const &InKey, const INT &InValue);

protected:
    FPairArray Pairs;
    INT *Hash;
    INT HashCount;
};

inline void *operator new(unsigned int, FObjectMap::FPairArray &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(FObjectMap::FPair));
    return &Array(Index);
}

// TMap::Rehash, a unit of its own
__declspec(noinline) void FObjectMap::Rehash()
{
    INT *NewHash = (INT *)GMalloc->Malloc(HashCount * sizeof(INT), L"HashMapHash");
    INT i;
    for (i = 0; i < HashCount; i++)
        NewHash[i] = -1;
    for (i = 0; i < Pairs.Num(); i++) {
        FPair &Pair = Pairs(i);
        INT iHash = GetTypeHash(Pair.Key) & (HashCount - 1);
        Pair.HashNext = NewHash[iHash];
        NewHash[iHash] = i;
    }
    if (Hash)
        GMalloc->Free(Hash);
    Hash = NewHash;
}

// TMap::Add, a unit of its own
__declspec(noinline) INT &FObjectMap::Add(UObject *const &InKey, const INT &InValue)
{
    FPair &Pair = *new(Pairs) FPair(InKey, InValue);
    INT iHash = GetTypeHash(Pair.Key) & (HashCount - 1);
    Pair.HashNext = Hash[iHash];
    Hash[iHash] = Pairs.Num() - 1;
    if (HashCount * 2 + 8 < Pairs.Num()) {
        HashCount *= 2;
        Rehash();
    }
    return Pair.Value;
}

// UStruct::Link
void UStruct::Link(FArchive &Ar, UBOOL bLinkProperties)
{
    if (bLinkProperties) {
        // Give every property its place, after those of the structure this one extends.
        UBOOL bIsClass = IsA(UClass::StaticClass());    // retail tests it and drops the result
        PropertiesSize = 0;
        if (GetInheritanceSuper()) {
            Ar.Preload(GetInheritanceSuper());
            PropertiesSize = Align(GetInheritanceSuper()->GetPropertiesSize(), 4);
        }
        UProperty *Previous = 0;
        for (UField *Field = Children; Field; Field = Field->Next) {
            Ar.Preload(Field);
            if (Field->GetOuter() != this)
                break;
            UProperty *Property = Cast<UProperty>(Field);
            if (Property) {
                Property->Link(Ar, Previous);
                PropertiesSize = Property->Offset + Property->GetSize();
                Previous = Property;
            }
        }
        PropertiesSize = Align(PropertiesSize, 4);
    } else {
        // The places are the compiler's: linking must not move them.
        UProperty *Previous = 0;
        for (UField *Field = Children; Field && Field->GetOuter() == this; Field = Field->Next) {
            UProperty *Property = Cast<UProperty>(Field);
            if (Property) {
                UBoolProperty *BoolProperty = Cast<UBoolProperty>(Property);
                INT SavedOffset = Property->Offset;
                DWORD SavedBitMask = BoolProperty ? BoolProperty->BitMask : 0;
                Property->Link(Ar, Previous);
                Property->Offset = SavedOffset;
                Previous = Property;
                if (BoolProperty)
                    BoolProperty->BitMask = SavedBitMask;
            }
        }
    }

    // The properties whose values own memory.
    UProperty **ConstructorLinkEnd = &ConstructorLink;
    for (TFieldIterator<UProperty, CLASS_IsAUProperty> ItC(this); ItC; ++ItC) {
        if (ItC->IsA(UObjectProperty::StaticClass()) || ItC->IsA(UStructProperty::StaticClass())
            || ItC->IsA(UArrayProperty::StaticClass())
            || ItC->IsA(UnnamedProperty_10cc8958::StaticClass())) {
            *ConstructorLinkEnd = *ItC;
            ConstructorLinkEnd = &(*ItC)->ConstructorLinkNext;
        }
    }
    *ConstructorLinkEnd = 0;

    // The lists of all properties, of configured ones and of those with the flag 0x400000.
    // Replicated properties with the same condition share an owner.
    FObjectMap ConditionEnds;
    UProperty **PropertyLinkEnd = &PropertyLink;
    UProperty **ConfigLinkEnd = &ConfigLink;
    UProperty **unk_64End = &unk_64;
    for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(this); It; ++It) {
        UProperty *Property = *It;
        if (Property->PropertyFlags & CPF_Net) {
            Property->RepOwner = Property;
            FArchive Ar;
            INT Code = Property->RepOffset;
            It->GetOwnerClass()->SerializeExpr(Code, Ar);
            ConditionEnds.Set(Property, Code);
            for (TFieldIterator<UProperty, CLASS_IsAUProperty> Other(this); *Other != Property; ++Other) {
                if ((Other->PropertyFlags & CPF_Net)
                    && Code - Property->RepOffset == *ConditionEnds.Find(*Other) - Other->RepOffset
                    && appMemcmp(&Property->GetOwnerClass()->Script(Property->RepOffset),
                           &Other->GetOwnerClass()->Script(Other->RepOffset),
                           Code - Property->RepOffset) == 0)
                    Other->RepOwner = Property->RepOwner;
            }
        }
        if (Property->PropertyFlags & CPF_400000) {
            *unk_64End = Property;
            unk_64End = &Property->unk_48;
        }
        if (Property->PropertyFlags & CPF_Config) {
            *ConfigLinkEnd = Property;
            ConfigLinkEnd = &Property->ConfigLinkNext;
        }
        *PropertyLinkEnd = Property;
        PropertyLinkEnd = &Property->PropertyLinkNext;
    }
    *PropertyLinkEnd = 0;
    *ConfigLinkEnd = 0;
    *unk_64End = 0;
}

// Scaffolding for the link, not part of the unit.
void *operator new(unsigned int);
void Escape(void *);
void Driver_StructLink()
{
    Escape(&GMalloc);
    Escape(new UStruct);
}
