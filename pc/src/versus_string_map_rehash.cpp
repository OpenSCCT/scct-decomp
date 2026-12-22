// versus_string_map_rehash.cpp -- the hash rebuild of a map from strings to 4-byte values
//
// A pair is 0x14 bytes: the hash link, the FString key and the value. The hash table is allocated
// with the tag L"HashMapHash" (retail code at 0x1f9c0).

typedef unsigned short TCHAR;
typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

inline void *operator new[](unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}

extern DWORD GCRCTable[256];

inline TCHAR appToUpper(TCHAR c) { return (c < 'a' || c > 'z') ? c : (TCHAR)(c + 'A' - 'a'); }

// appStrihash
DWORD appStrihash(const TCHAR *Data)
{
    DWORD Hash = 0;
    while (*Data) {
        TCHAR Ch = appToUpper(*Data++);
        BYTE B = (BYTE)Ch;
        Hash = ((Hash >> 8) & 0x00FFFFFF) ^ GCRCTable[(Hash ^ B) & 0x000000FF];
        B = (BYTE)(Ch >> 8);
        Hash = ((Hash >> 8) & 0x00FFFFFF) ^ GCRCTable[(Hash ^ B) & 0x000000FF];
    }
    return Hash;
}

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
};

template<class T> class TArray : public FArray {
public:
    T &operator()(INT i) { return ((T *)Data)[i]; }
};

class FString : public TArray<TCHAR> {
public:
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
};

inline DWORD GetTypeHash(const FString &S) { return appStrihash(*S); }

template<class TK, class TI> class TMapBase {
public:
    struct TPair {
        INT HashNext;
        TK Key;
        TI Value;
    };

    TArray<TPair> Pairs;
    INT *Hash;
    INT HashCount;

    void Rehash();
};

// TMapBase<FString, DWORD>::Rehash
template<class TK, class TI> void TMapBase<TK, TI>::Rehash()
{
    INT *NewHash = new(L"HashMapHash") INT[HashCount];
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

template class TMapBase<FString, DWORD>;

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_Rehash(TMapBase<FString, DWORD> *M, TMapBase<FString, DWORD> *N, const TCHAR *S)
{
    Escape((void *)appStrihash(S));
    Escape((void *)appStrihash(S + 1));
    M->Rehash();
    N->Rehash();
}
