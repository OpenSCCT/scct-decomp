// versus_level_serialize_layout.h -- the archive, map and level members ULevel::Serialize uses
//
// Offsets come from the function at 0xf5f00. Names without a known origin are invented.
#ifndef VERSUS_LEVEL_SERIALIZE_LAYOUT_H
#define VERSUS_LEVEL_SERIALIZE_LAYOUT_H

typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;
typedef double DOUBLE;

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

class FArray {
public:
    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
    void Empty(INT ElementSize, INT Slack);

    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    TArray() {}
    __forceinline ~TArray() { Remove(0, ArrayNum); }
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    const T &operator()(INT Index) const { return ((T *)Data)[Index]; }
    TArray &operator=(const TArray &Other);
    void Remove(INT Index, INT Count = 1)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
    void Empty(INT Slack);
};

class FString {
public:
    FString(const FString &Other);
    FString(const TCHAR *Text);
    ~FString();
    FString &operator=(const TCHAR *Other);

    INT Num() const { return ArrayNum; }
    const TCHAR *operator*() const { return Num() ? Data : L""; }

    UBOOL operator==(const TCHAR *Other) const { return _wcsicmp(**this, Other) == 0; }

    TCHAR *Data;
    INT    ArrayNum;
    INT    ArrayMax;
};

class UObject;

class FArchive {
public:
    virtual ~FArchive();
    virtual void Serialize(void *V, INT Length);
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void Preload(UObject *Object);
    virtual void CountBytes(INT Num, INT Max);
    virtual FArchive &operator<<(UObject *&Object);

    INT Ver() const { return ArVer; }
    UBOOL IsLoading() const { return ArIsLoading; }
    UBOOL IsTrans() const { return ArIsTrans; }

    INT   ArVer;
    INT   ArNetVer;
    INT   ArLicenseeVer;
    UBOOL ArIsLoading;
    UBOOL ArIsSaving;
    UBOOL ArIsTrans;

    friend FArchive &operator<<(FArchive &Ar, FLOAT &F)
    {
        Ar.Serialize(&F, sizeof(F));
        return Ar;
    }
    friend FArchive &operator<<(FArchive &Ar, UBOOL &B)
    {
        Ar.Serialize(&B, sizeof(B));
        return Ar;
    }
};

template <class T> FArchive &operator<<(FArchive &Ar, TArray<T> &Array);

// A hash map: its pairs in the order they were added, and the chains that index them.
template <class TK, class TI> class TMapBase {
public:
    class TPair {
    public:
        TPair(const TCHAR *InKey, const TCHAR *InValue) : Key(InKey), Value(InValue) {}
        TPair(const TPair &Other)
            : HashNext(Other.HashNext), Key(Other.Key), Value(Other.Value) {}
        __declspec(noinline) ~TPair() {}

        INT HashNext;
        TK  Key;
        TI  Value;
    };

    TMapBase() : Hash(0), HashCount(8) { Rehash(); }
    ~TMapBase();
    TMapBase &operator=(const TMapBase &Other)
    {
        Pairs = Other.Pairs;
        HashCount = Other.HashCount;
        Rehash();
        return *this;
    }
    void Rehash();
    TI &Add(const TCHAR *InKey, const TCHAR *InValue);
    TI &Set(const TCHAR *InKey, const TCHAR *InValue);

    friend FArchive &operator<<(FArchive &Ar, TMapBase &Map)
    {
        Ar << Map.Pairs;
        if (Ar.IsLoading())
            Map.Rehash();
        return Ar;
    }

    TArray<TPair> Pairs;
    INT          *Hash;
    INT           HashCount;
};
typedef TMapBase<FString, FString> FStringMap;

// Retail keeps these two out of line, at 0x14ef0 and 0x14980, for callers the link does not have.
template <> __declspec(noinline) void TArray<FStringMap::TPair>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~TPair();
    FArray::Remove(Index, Count, sizeof(FStringMap::TPair));
}
template <> __declspec(noinline) TArray<FStringMap::TPair>::~TArray()
{
    Remove(0, ArrayNum);
}

// Facts about the machine; the two members are named for what the level does with them.
struct FPlatformInfo {
    BYTE unk_0[0x68];
    INT  bCooking;                  // +0x68, name invented
    BYTE unk_6c[0x78 - 0x6c];
    INT  TargetPlatform;            // +0x78, name invented
};
extern FPlatformInfo *GPlatformInfo;

class UObject {
public:
    virtual ~UObject();

    BYTE unk_4[0x28 - 0x4];
};

class UModel;
class AActor;

class FGeometricIndex {
public:
    friend FArchive &operator<<(FArchive &Ar, FGeometricIndex &Index);

    BYTE unk_0[0x3a4c - 0x39e8];
};

class ULevelBase : public UObject {
public:
    virtual void Serialize(FArchive &Ar);

    BYTE unk_28[0x13c - 0x28];
};

class ULevel : public ULevelBase {
public:
    virtual void Serialize(FArchive &Ar);

    UModel         *Model;              // +0x13c
    UBOOL           bPCModel;           // +0x140, this name and the next three are invented
    UModel         *PCModel;            // +0x144
    UBOOL           bConsoleModel;      // +0x148
    UModel         *ConsoleModel;       // +0x14c
    UObject        *unk_150[16];
    DOUBLE          TimeSeconds;        // +0x190
    FStringMap      TravelInfo;         // +0x198
    BYTE            unk_1ac[0x39e8 - 0x1ac];
    FGeometricIndex GeometricIndex;     // +0x39e8
    AActor         *FirstDeleted;       // +0x3a4c
};

#endif // VERSUS_LEVEL_SERIALIZE_LAYOUT_H
