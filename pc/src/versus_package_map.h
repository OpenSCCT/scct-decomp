// versus_package_map.h -- the object and name numbering that both ends of a connection share
//
// Offsets come from the retail code at 0x5a0a0-0x5b05b. UPackageMap is the engine's registered
// class; the other names follow the role the code gives each member.
#ifndef VERSUS_PACKAGE_MAP_H
#define VERSUS_PACKAGE_MAP_H

#include "versus_linker_tables.h"

inline void *operator new(unsigned int Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }
inline void *operator new[](unsigned int Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }
inline void operator delete(void *Ptr) { GMalloc->Free(Ptr); }
inline void operator delete[](void *Ptr) { GMalloc->Free(Ptr); }
inline void operator delete(void *Ptr, const TCHAR *) { GMalloc->Free(Ptr); }

inline INT Min(INT A, INT B) { return A <= B ? A : B; }

inline DWORD GetTypeHash(const UObject *Object) { return Object ? Object->Index : 0; }

inline FArchive &operator<<(FArchive &Ar, ULinkerLoad *&Linker) { return Ar << (UObject *&)Linker; }

// An array that runs its items' destructors and can be read, written and copied.
template<class T> class TItemArray : public TArray<T> {
public:
    // Drops the items and the memory.
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
    void Empty(INT Slack)
    {
        for (INT i = 0; i < ArrayNum; i++)
            (&(*this)(i))->~T();
        FArray::Empty(sizeof(T), Slack);
    }
    void Shrink()
    {
        if (ArrayMax != ArrayNum) {
            ArrayMax = ArrayNum;
            Data = GMalloc->Realloc(Data, ArrayMax * sizeof(T), L"FArray");
        }
    }
    TItemArray &operator=(const TItemArray &Other)
    {
        if (this != &Other) {
            Empty(Other.ArrayNum);
            for (INT i = 0; i < Other.ArrayNum; i++)
                new(*this) T(Other(i));
        }
        return *this;
    }
    friend FArchive &operator<<(FArchive &Ar, TItemArray &Array)
    {
        Ar.CountBytes(Array.ArrayNum * sizeof(T), Array.ArrayMax * sizeof(T));
        if (Ar.IsLoading()) {
            INT NewNum;
            Ar << CompactIndex(NewNum);
            Array.Empty(NewNum);
            for (INT i = 0; i < NewNum; i++)
                Ar << *new(Array) T;
        } else {
            Ar << CompactIndex(Array.ArrayNum);
            for (INT i = 0; i < Array.ArrayNum; i++)
                Ar << Array(i);
        }
        return Ar;
    }
};

// A hash map. Retail keeps Add, Set, Rehash and Shrink out of line for these keys.
template<class TK, class TV> class TMap {
public:
    struct FPair {
        INT HashNext;
        TK Key;
        TV Value;

        FPair() {}
        FPair(const TK &InKey, const TV &InValue) : Key(InKey), Value(InValue) {}
        friend FArchive &operator<<(FArchive &Ar, FPair &Pair) { return Ar << Pair.Key << Pair.Value; }
    };

    TItemArray<FPair> Pairs;
    INT *Hash;
    INT HashCount;

    // Walks the pairs in the order they were added.
    class TIterator {
    public:
        TIterator(TMap &InMap) : Map(InMap), Pairs(InMap.Pairs), Index(0) {}
        void operator++() { ++Index; }
        operator UBOOL() const { return Index < Pairs.Num(); }
        TK &Key() const { return Pairs(Index).Key; }
        TV &Value() const { return Pairs(Index).Value; }

    private:
        TMap &Map;
        TItemArray<FPair> &Pairs;
        INT Index;
    };

    TMap();
    ~TMap()
    {
        if (Hash)
            delete[] Hash;
        Hash = 0;
        HashCount = 0;
    }
    void Empty()
    {
        Pairs.Empty();
        HashCount = 8;
        Rehash();
    }
    void Rehash();
    TV &Add(const TK &InKey, const TV &InValue);
    TV &Set(const TK &InKey, const TV &InValue);
    TV FindRef(const TK &Key) const;
    void Shrink();
};

template<class TK, class TV> __declspec(noinline) TMap<TK, TV>::TMap() : Hash(0), HashCount(8)
{
    Rehash();
}

template<class TK, class TV> inline TV &TMap<TK, TV>::Set(const TK &InKey, const TV &InValue)
{
    for (INT i = Hash[GetTypeHash(InKey) & (HashCount - 1)]; i != -1; ) {
        FPair &Pair = Pairs(i);
        if (Pair.Key == InKey) {
            Pair.Value = InValue;
            return Pair.Value;
        }
        i = Pair.HashNext;
    }
    return Add(InKey, InValue);
}

template<class TK, class TV> __declspec(noinline) void TMap<TK, TV>::Rehash()
{
    INT *NewHash = new(L"HashMapHash") INT[HashCount];
    INT i;
    for (i = 0; i < HashCount; i++)
        NewHash[i] = -1;
    for (i = 0; i < Pairs.Num(); i++) {
        FPair &Pair = Pairs(i);
        INT HashIndex = GetTypeHash(Pair.Key) & (HashCount - 1);
        Pair.HashNext = NewHash[HashIndex];
        NewHash[HashIndex] = i;
    }
    if (Hash)
        delete[] Hash;
    Hash = NewHash;
}

template<class TK, class TV> __declspec(noinline)
TV &TMap<TK, TV>::Add(const TK &InKey, const TV &InValue)
{
    FPair &Pair = *new(Pairs) FPair(InKey, InValue);
    INT HashIndex = GetTypeHash(Pair.Key) & (HashCount - 1);
    Pair.HashNext = Hash[HashIndex];
    Hash[HashIndex] = Pairs.Num() - 1;
    if (HashCount * 2 + 8 < Pairs.Num()) {
        HashCount *= 2;
        Rehash();
    }
    return Pair.Value;
}

template<class TK, class TV> __declspec(noinline) TV TMap<TK, TV>::FindRef(const TK &Key) const
{
    TK K = Key;
    for (INT i = Hash[GetTypeHash(K) & (HashCount - 1)]; i != -1; ) {
        const FPair &Pair = Pairs(i);
        if (Pair.Key == K)
            return Pair.Value;
        i = Pair.HashNext;
    }
    return 0;
}

template<class TK, class TV> __declspec(noinline) void TMap<TK, TV>::Shrink()
{
    Pairs.Shrink();
    while (HashCount > Pairs.Num() * 2 + 8)
        HashCount /= 2;
    Rehash();
}

template<class TK, class TV> inline FArchive &operator<<(FArchive &Ar, TMap<TK, TV> &Map)
{
    Ar << Map.Pairs;
    if (Ar.IsLoading())
        Map.Rehash();
    return Ar;
}

// One package that both ends agreed on: 0x44 bytes.
struct FPackageInfo {
    FString URL;
    ULinkerLoad *Linker;
    UObject *Parent;
    FGuid Guid;
    INT FileSize;
    INT ObjectBase;
    INT ObjectCount;
    INT NameBase;
    INT NameCount;
    INT LocalGeneration;
    INT RemoteGeneration;
    DWORD PackageFlags;

    FPackageInfo(ULinkerLoad *InLinker = 0);
    friend FArchive &operator<<(FArchive &Ar, FPackageInfo &Info)
    {
        return Ar << Info.Parent << Info.Linker;
    }
};

template<> __declspec(noinline) inline void TItemArray<FPackageInfo>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~FPackageInfo();
    FArray::Empty(sizeof(FPackageInfo), Slack);
}

// A replicated field and its number within its class.
struct FFieldNetCache {
    UField *Field;
    SWORD FieldNetIndex;

    FFieldNetCache(UField *InField, INT InFieldNetIndex)
        : Field(InField), FieldNetIndex(InFieldNetIndex)
    {
    }
};

// The numbered fields of a class; those of its super class come first.
struct FClassNetCache {
    SWORD FieldsBase;
    FClassNetCache *Super;
    UClass *Class;
    TItemArray<FFieldNetCache> Fields;
    TMap<UObject *, FFieldNetCache *> FieldMap;

    FClassNetCache(UClass *InClass);
    INT GetMaxIndex() const { return FieldsBase + Fields.Num(); }
};

inline FArchive &operator<<(FArchive &Ar, FClassNetCache *&) { return Ar; }
inline FArchive &operator<<(FArchive &Ar, INT &Value)
{
    Ar.Serialize(&Value, sizeof(Value));
    return Ar;
}

class UPackageMap : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual UBOOL SerializeName(FArchive &Ar, FName &Name);
    virtual INT ObjectToIndex(UObject *Object);
    virtual UObject *IndexToObject(INT Index, UBOOL Load);
    virtual INT AddLinker(ULinkerLoad *Linker);
    virtual void Compute();
    virtual INT GetMaxObjectIndex();
    virtual FClassNetCache *GetClassNetCache(UClass *Class);
    virtual UBOOL SupportsPackage(UObject *InOuter);
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);

    TItemArray<FPackageInfo> List;
    TMap<UObject *, FClassNetCache *> ClassFieldIndices;
    TMap<ULinkerLoad *, INT> LinkerMap;
    TArray<INT> NameIndices;
    DWORD MaxNameIndex;
    INT MaxObjectIndex;
};

extern INT GObjBeginLoadCount;

#endif // VERSUS_PACKAGE_MAP_H
