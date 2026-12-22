// versus_config_map_copy.cpp -- copy the pairs of the configuration cache's maps
//
// The classes are those of versus_config_maps.h, with the array base's constructor and destructor
// spelled out. Retail keeps the members marked noinline out of line.

typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef unsigned char BYTE;
typedef unsigned short _WORD;
typedef unsigned short TCHAR;
typedef char ANSICHAR;

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag) = 0;
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag) = 0;
    virtual void Free(void *Original) = 0;
};
extern FMalloc *GMalloc;

class FArray {
public:
    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    FArray(INT InNum, INT ElementSize) : ArrayNum(InNum), ArrayMax(InNum)
    {
        if (!ArrayMax)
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
    INT AddZeroed(INT ElementSize, INT Count);
    void Insert(INT Index, INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
    void Empty(INT ElementSize, INT Slack);
    INT Num() const { return ArrayNum; }

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

class FString : public FArray {
public:
    FString(const FString &Other);
    FString(const TCHAR *In);
    ~FString();
    FString &operator=(const FString &Other);
    FString &operator=(const TCHAR *Other);
    FString &operator+=(const TCHAR *Str);
    static FString __cdecl Printf(const TCHAR *Format, ...);

    const TCHAR *operator*() const { return ArrayNum ? static_cast<const TCHAR *>(Data) : L""; }
};

inline void *operator new(unsigned int Size, FArray &Array)
{
    INT Index = Array.Add(1, Size);
    return static_cast<BYTE *>(Array.Data) + Index * Size;
}
inline void *operator new[](unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}

DWORD appStrihash(const TCHAR *Text);
inline DWORD GetTypeHash(const FString &Text) { return appStrihash(*Text); }

// A growable array whose elements have constructors and destructors.
template <class T> class TPairArray : public FArray {
public:
    TPairArray() {}
    TPairArray(const TPairArray &Other);
    ~TPairArray();
    T &operator()(INT Index) { return static_cast<T *>(Data)[Index]; }
    const T &operator()(INT Index) const { return static_cast<const T *>(Data)[Index]; }
    void Empty(INT Slack);
    TPairArray &operator=(const TPairArray &Other);
};

template <class T> __declspec(noinline) TPairArray<T>::TPairArray(const TPairArray &Other)
    : FArray(Other.ArrayNum, sizeof(T))
{
    ArrayNum = 0;
    for (INT i = 0; i < Other.ArrayNum; i++)
        new (*this) T(Other(i));
}

template <class T> __declspec(noinline) void TPairArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}

template <class T> __declspec(noinline)
TPairArray<T> &TPairArray<T>::operator=(const TPairArray &Other)
{
    if (this != &Other) {
        Empty(Other.ArrayNum);
        for (INT i = 0; i < Other.ArrayNum; i++)
            new (*this) T(Other(i));
    }
    return *this;
}

template <class TK, class TI> class TMapBase {
public:
    class TPair {
    public:
        __declspec(noinline) TPair(const TPair &Other)
            : HashNext(Other.HashNext), Key(Other.Key), Value(Other.Value) {}

        INT HashNext;
        TK Key;
        TI Value;
    };

    TMapBase() : Hash(0), HashCount(8) { Rehash(); }
    __declspec(noinline) TMapBase(const TMapBase &Other)
        : Pairs(Other.Pairs), Hash(0), HashCount(Other.HashCount)
    {
        Rehash();
    }
    ~TMapBase();
    TMapBase &operator=(const TMapBase &Other)
    {
        Pairs = Other.Pairs;
        HashCount = Other.HashCount;
        Rehash();
        return *this;
    }

    void Rehash();

    TPairArray<TPair> Pairs;
    INT *Hash;
    INT HashCount;
};

template <class TK, class TI> __declspec(noinline) void TMapBase<TK, TI>::Rehash()
{
    INT *NewHash = new (L"HashMapHash") INT[HashCount];
    INT i;
    for (i = 0; i < HashCount; i++)
        NewHash[i] = -1;
    for (i = 0; i < Pairs.Num(); i++) {
        TPair &Pair = Pairs(i);
        INT iHash = GetTypeHash(Pair.Key) & (HashCount - 1);
        Pair.HashNext = NewHash[iHash];
        NewHash[iHash] = i;
    }
    if (Hash)
        GMalloc->Free(Hash);
    Hash = NewHash;
}

typedef TMapBase<FString, FString> FStringMap;

class FConfigSection : public FStringMap {
};


// TPairArray<TMapBase<FString, FString>::TPair>::TPairArray
template class TPairArray<FStringMap::TPair>;
// TPairArray<TMapBase<FString, FConfigSection>::TPair>::TPairArray
template class TPairArray<TMapBase<FString, FConfigSection>::TPair>;

// Scaffolding for the link, not part of the unit.
void Escape(void *Value);
inline void *operator new(unsigned int Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }
void Driver_Copy(const FStringMap &A, const TMapBase<FString, FConfigSection> &B)
{
    Escape(new (L"new") FStringMap(A));
    Escape(new (L"new") FStringMap(A));
    Escape(new (L"new") TMapBase<FString, FConfigSection>(B));
    Escape(new (L"new") TMapBase<FString, FConfigSection>(B));
}
