// versus_object_map_link.cpp -- the object map's Add and Rehash, linked in as context
//
// The bodies are those of the units versus-vd-1f940 and object-value-map-rehash. Never a unit of
// its own; noinline stands for the callers this link does not have.

typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;

class FMalloc
{
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

class UObject
{
public:
    virtual ~UObject();
    INT Index;
    INT GetIndex() const { return Index; }
};
inline DWORD GetTypeHash(const UObject *A) { return A ? A->GetIndex() : 0; }

class FArray
{
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
    INT Add(INT Count, INT ElementSize);   // retail 0x44e0
    INT Num() const { return ArrayNum; }
};
inline void *operator new(unsigned int, void *Mem) { return Mem; }
inline void *operator new[](unsigned int Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }

struct FUnnamedValue_1f940
{
    INT A;
    INT B;
};

struct TPair
{
    INT HashNext;
    UObject *Key;
    FUnnamedValue_1f940 Value;
    TPair(UObject *const &InKey, const FUnnamedValue_1f940 &InValue)
        : Key(InKey), Value(InValue) {}
};

class TObjectMap
{
public:
    FArray Pairs;      // TArray<TPair>
    INT *Hash;
    INT HashCount;

    __declspec(noinline) void Rehash();
    __declspec(noinline) FUnnamedValue_1f940 &Add(UObject *const &InKey, const FUnnamedValue_1f940 &InValue);
    __declspec(noinline) FUnnamedValue_1f940 *Find(UObject *const &InKey);
    TPair *PairData() const { return (TPair *)Pairs.Data; }
};

// TMap::Rehash
void TObjectMap::Rehash()
{
    INT *NewHash = new(L"HashMapHash") INT[HashCount];
    INT i;
    for (i = 0; i < HashCount; i++)
        NewHash[i] = -1;
    for (i = 0; i < Pairs.Num(); i++) {
        TPair &Pair = PairData()[i];
        INT iHash = GetTypeHash(Pair.Key) & (HashCount - 1);
        Pair.HashNext = NewHash[iHash];
        NewHash[iHash] = i;
    }
    if (Hash)
        GMalloc->Free(Hash);
    Hash = NewHash;
}

// TMap::Add
FUnnamedValue_1f940 &TObjectMap::Add(UObject *const &InKey, const FUnnamedValue_1f940 &InValue)
{
    TPair &Pair = *new((TPair *)Pairs.Data + Pairs.Add(1, sizeof(TPair))) TPair(InKey, InValue);
    INT iHash = GetTypeHash(Pair.Key) & (HashCount - 1);
    Pair.HashNext = Hash[iHash];
    Hash[iHash] = Pairs.Num() - 1;
    if (HashCount * 2 + 8 < Pairs.Num()) {
        HashCount *= 2;
        Rehash();
    }
    return Pair.Value;
}

// TMap::Find
FUnnamedValue_1f940 *TObjectMap::Find(UObject *const &InKey)
{
    for (INT i = Hash[GetTypeHash(InKey) & (HashCount - 1)]; i != -1; i = PairData()[i].HashNext)
        if (PairData()[i].Key == InKey)
            return &PairData()[i].Value;
    return 0;
}
