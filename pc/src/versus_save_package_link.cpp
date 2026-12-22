// versus_save_package_link.cpp -- what saving a package calls, linked in as context
//
// Context for the link, never a unit of its own. The link-time compiler gives each of these functions
// a register convention that follows from its body, so the caller needs the real bodies. They repeat
// the units recorded at the addresses given; class names without a text of the program are ours.

typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;

extern "C" {
__declspec(dllimport) INT __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
__declspec(dllimport) TCHAR __cdecl towupper(TCHAR c);
__declspec(dllimport) void *__cdecl memmove(void *Dest, const void *Src, unsigned int Count);
}

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;
extern DWORD GCRCTable[256];

class FArray {
public:
    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    FArray(INT InNum, INT ElementSize) : ArrayNum(InNum), ArrayMax(InNum)
    {
        if (ArrayMax == 0)
            Data = 0;
        else
            Data = GMalloc->Malloc(ArrayMax * ElementSize, L"Farray::protectedcstor");
    }
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    INT Add(INT Count, INT ElementSize);
    __declspec(noinline) void Remove(INT Index, INT Count, INT ElementSize);

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

// FArray::Remove, 0x119c0
void FArray::Remove(INT Index, INT Count, INT ElementSize)
{
    if (Count) {
        memmove((BYTE *)Data + Index * ElementSize, (BYTE *)Data + (Index + Count) * ElementSize,
                (ArrayNum - Index - Count) * ElementSize);
        ArrayNum -= Count;
        if ((3 * ArrayNum < 2 * ArrayMax || (ArrayMax - ArrayNum) * ElementSize >= 16384)
            && (ArrayMax - ArrayNum > 64 || ArrayNum == 0)) {
            ArrayMax = ArrayNum;
            if (!ArrayNum) {
                GMalloc->Free(Data);
                Data = 0;
            } else
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
        }
    }
}

template <class T> class TArray : public FArray {
public:
    TArray() {}
    __declspec(noinline) TArray(const TArray &Other);
    ~TArray();
    T &operator()(INT Index) { return static_cast<T *>(Data)[Index]; }
    const T &operator()(INT Index) const { return static_cast<const T *>(Data)[Index]; }
    INT Num() const { return ArrayNum; }
};

inline void *operator new(unsigned int, void *Mem) { return Mem; }
template <class T> inline void *operator new(unsigned int Size, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, Size);
    return &Array(Index);
}

// TArray::TArray( const TArray & ), 0x1f1a0 for the export table
template <class T> TArray<T>::TArray(const TArray &Other) : FArray(Other.ArrayNum, sizeof(T))
{
    ArrayNum = 0;
    for (INT i = 0; i < Other.ArrayNum; i++)
        new(*this) T(Other(i));
}

// An exported object, copied as seven words.
struct FObjectExport {
    INT unk_0[7];
};

class FString : public TArray<TCHAR> {
public:
    FString(const TCHAR *In);
    const TCHAR *operator*() const { return ArrayNum ? static_cast<const TCHAR *>(Data) : L""; }
};

inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }

// The hash of a map key, 0xf6b0. Name ours.
__declspec(noinline) DWORD HashMapKey(const TCHAR *Data)
{
    DWORD Hash = 0;
    while (*Data) {
        TCHAR c = towupper(*Data++);
        BYTE B = (BYTE)c;
        Hash = ((Hash >> 8) & 0x00ffffff) ^ GCRCTable[(Hash ^ B) & 0xff];
        B = (BYTE)(c >> 8);
        Hash = ((Hash >> 8) & 0x00ffffff) ^ GCRCTable[(Hash ^ B) & 0xff];
    }
    return Hash;
}

template <class TK, class TI> class TMapBase {
public:
    struct TPair {
        INT HashNext;
        TK Key;
        TI Value;

        TPair(const TCHAR *InKey, const TI &InValue) : Key(InKey), Value(InValue) {}
    };

    TI &Set(const TCHAR *Key, const TI &Value);
    TI *Find(const TK &Key);
    __declspec(noinline) void Rehash();
    __declspec(noinline) TI &Add(const TCHAR *Key, const TI &Value);

    TArray<TPair> Pairs;
    INT *Hash;
    INT HashCount;
};

// TMapBase::Rehash, 0x1f9c0
template <class TK, class TI> void TMapBase<TK, TI>::Rehash()
{
    INT *NewHash = (INT *)GMalloc->Malloc(HashCount * sizeof(INT), L"HashMapHash");
    for (INT i = 0; i < HashCount; i++)
        NewHash[i] = -1;
    for (INT i = 0; i < Pairs.Num(); i++) {
        TPair &Pair = Pairs(i);
        INT HashIndex = HashMapKey(*Pair.Key) & (HashCount - 1);
        Pair.HashNext = NewHash[HashIndex];
        NewHash[HashIndex] = i;
    }
    if (Hash)
        GMalloc->Free(Hash);
    Hash = NewHash;
}

// TMapBase::Add, 0x1fa70
template <class TK, class TI> TI &TMapBase<TK, TI>::Add(const TCHAR *Key, const TI &Value)
{
    TPair &Pair = *new(Pairs) TPair(Key, Value);
    INT HashIndex = HashMapKey(*Pair.Key) & (HashCount - 1);
    Pair.HashNext = Hash[HashIndex];
    Hash[HashIndex] = Pairs.Num() - 1;
    if (HashCount * 2 + 8 < Pairs.Num()) {
        HashCount *= 2;
        Rehash();
    }
    return Pair.Value;
}

// TMapBase::Set, 0x1f620
template <class TK, class TI> TI &TMapBase<TK, TI>::Set(const TCHAR *Key, const TI &Value)
{
    for (INT i = Hash[HashMapKey(Key) & (HashCount - 1)]; i != -1;) {
        TPair &Pair = Pairs(i);
        if (appStricmp(*Pair.Key, Key) == 0) {
            Pair.Value = Value;
            return Pair.Value;
        }
        i = Pair.HashNext;
    }
    return Add(Key, Value);
}

// TMapBase::Find, 0x1f690
template <class TK, class TI> TI *TMapBase<TK, TI>::Find(const TK &Key)
{
    for (INT i = Hash[HashMapKey(*Key) & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext)
        if (appStricmp(*Pairs(i).Key, *Key) == 0)
            return &Pairs(i).Value;
    return 0;
}

class FArchive {
public:
    FArchive()
        : ArVer(175), ArNetVer(2000), ArLicenseeVer(0), ArIsLoading(0), ArIsSaving(0),
          ArIsTrans(0), ArIsPersistent(0), ArForEdit(1), ArForClient(1), ArForServer(1),
          ArIsError(0), ArIsCriticalError(0), unk_34(3), unk_38(0), ArMaxSerializeSize(-1)
    {
    }
    virtual ~FArchive() {}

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
    INT ArMaxSerializeSize;
};

class UObject {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual ~UObject();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void PostLoad();
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);
};

class FReferenceCountArchive : public FArchive {
public:
    FReferenceCountArchive(UObject *InTarget, UObject *Source);

    UObject *Target;
    INT Count;
};

// FReferenceCountArchive::FReferenceCountArchive, 0x18280
FReferenceCountArchive::FReferenceCountArchive(UObject *InTarget, UObject *Source)
    : Target(InTarget), Count(0)
{
    Source->Serialize(*this);
}

// Callers, so that the link keeps every body above. Names and bodies are ours.
void KeepMapFunctions(TMapBase<FString, INT> &Map, const FString &Key, INT Value)
{
    Map.Rehash();
    Map.Set(*Key, Value);
    Map.Find(Key);
}
void KeepObjectFunctions(void *Mem, UObject *Target, UObject *Source,
                            const TArray<FObjectExport> &Exports)
{
    new(Mem) FReferenceCountArchive(Target, Source);
    new(Mem) TArray<FObjectExport>(Exports);
}
