// config_cache_flush.cpp -- FConfigCacheIni::Flush
// This is FConfigCacheIni::Find(const TCHAR* InFilename, UBOOL CreateIfNotFound) with SCCT's
// platform subdirectory lookup (PSX2\, XBOX\, _PC_\); FConfigCacheIni derives from FConfigCache
// (vtable at +0) and TMap<FString,FConfigFile> (at +4). TMapBase::Find and appStrihash also match
// as written.
// Earlier notes cite UE2, FConfigCache.h.

#include "../build.h"
#include "../../unreal_types.h"
#include "memory_allocator.h"
#include "config_cache.h"
#include "file_manager.h"
#include "../classes/object_globals.h"
#include "containers.h"
#include "string_compare.h"
#include "array_free.h"

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *, const TCHAR *);

// UE2 appStrihash (case-insensitive CRC of a string).
inline TCHAR appToUpper(TCHAR c) { return (c < 'a' || c > 'z') ? c : (TCHAR)(c + 'A' - 'a'); }
__declspec(noinline) DWORD appStrihash(const TCHAR *Data)
{
    DWORD Hash = 0;
    while (*Data)
    {
        TCHAR Ch = appToUpper(*Data++);
        unsigned char B = (unsigned char)Ch;
        Hash = ((Hash >> 8) & 0x00FFFFFF) ^ GCRCTable[(Hash ^ B) & 0x000000FF];
        B = (unsigned char)(Ch >> 8);
        Hash = ((Hash >> 8) & 0x00FFFFFF) ^ GCRCTable[(Hash ^ B) & 0x000000FF];
    }
    return Hash;
}

void ConstructPair(void *Dest, const TCHAR *Key, const void *Value);
void RehashSectionTable(void *Section);
UBOOL ConfigFileLoad(void *File, const FString &Name);
void ConfigFileSave(void *File, const FString &Name);
INT MapRemoveKey(void *Map, const FString &Key);

// TMultiMap<FString,FString>::TPair (0x24 bytes; the value part at +0x10 is
// an SCCT type copied out of unit).
struct FSectionValue
{
    FSectionValue(const FSectionValue &Other);
    ~FSectionValue();
    char unk_0[0x14];
};
struct FSectionPair
{
    INT HashNext;
    FString Key;
    FSectionValue Value;
    __declspec(noinline) FSectionPair(const FSectionPair &Other)
        : HashNext(Other.HashNext), Key(Other.Key), Value(Other.Value)
    {
    }
    __declspec(noinline) ~FSectionPair() {}
};
inline void *operator new(unsigned int, void *Mem) { return Mem; }

// TArray<FSectionPair>.
class FSectionPairs : public FArray
{
public:
    void Remove(INT Index, INT Count, INT ElementSize); // 0x4550 (Empty's storage reset)
    __declspec(noinline) void Empty(INT Slack)
    {
        for (INT i = 0; i < ArrayNum; i++)
            (&((FSectionPair *)Data)[i])->~FSectionPair();
        Reset(sizeof(FSectionPair), Slack);
    }
    void Reset(INT ElementSize, INT Slack);
    __declspec(noinline) FSectionPairs &operator=(const FSectionPairs &Other)
    {
        if (this != &Other)
        {
            Empty(Other.ArrayNum);
            for (INT i = 0; i < Other.ArrayNum; i++)
                new ((FSectionPair *)Data + FArray::Add(1, sizeof(FSectionPair))) FSectionPair(((FSectionPair *)Other.Data)[i]);
        }
        return *this;
    }
};

// TMultiMap<FString,FString>: pair array, hash table, hash size.
class FConfigSection
{
public:
    __declspec(noinline) FConfigSection() : Hash(0), HashCount(8) { Rehash(); }
    __declspec(noinline) ~FConfigSection()
    {
        if (Hash)
            GMalloc->Free(Hash);
        Hash = 0;
        HashCount = 0;
    }
    FConfigSection &operator=(const FConfigSection &Other)
    {
        Pairs = Other.Pairs;
        HashCount = Other.HashCount;
        Rehash();
        return *this;
    }
    __declspec(noinline) void Rehash() { RehashSectionTable(this); }
    FSectionPairs Pairs;
    INT *Hash;
    INT HashCount;
};

class FConfigFile : public FConfigSection
{
public:
    UBOOL Dirty;
    UBOOL NoSave;
    UBOOL Quotes;
    FConfigFile() : Dirty(0), NoSave(0), Quotes(0) {}
    __declspec(noinline) UBOOL Read(const TCHAR *Filename)
    {
        FString Name(Filename);
        return ConfigFileLoad(this, Name);
    }
    __declspec(noinline) void Write(const TCHAR *Filename)
    {
        FString Name(Filename);
        ConfigFileSave(this, Name);
    }
};

struct TPair
{
    INT HashNext;
    FString Key;
    FConfigFile Value;
    __declspec(noinline) ~TPair() {}
};

class TMapBase
{
public:
    TPair *Data;
    INT ArrayNum;
    INT ArrayMax;
    INT *Hash;
    INT HashCount;

    __declspec(noinline) FConfigFile *Find(const FString &Key)
    {
        for (INT i = Hash[appStrihash(*Key) & (HashCount - 1)]; i != -1; i = Data[i].HashNext)
            if (Data[i].Key == Key)
                return &Data[i].Value;
        return 0;
    }
    __declspec(noinline) FConfigFile &Add(const TCHAR *Key, const FConfigFile &Value)
    {
        TPair *Pair = (TPair *)((FArray *)this)->Add(1, sizeof(TPair));
        Pair = &Data[(INT)Pair];
        if (Pair)
        {
            ConstructPair(Pair, Key, &Value);
        }
        INT iHash = appStrihash(*Pair->Key) & (HashCount - 1);
        Pair->HashNext = Hash[iHash];
        Hash[iHash] = ArrayNum - 1;
        if (HashCount * 2 + 8 < ArrayNum)
        {
            HashCount *= 2;
            Rehash();
        }
        return Pair->Value;
    }
    __declspec(noinline) FConfigFile &Set(const TCHAR *Key, const FConfigFile &Value)
    {
        for (INT i = Hash[appStrihash(Key) & (HashCount - 1)]; i != -1; i = Data[i].HashNext)
            if (Data[i].Key == Key)
            {
                Data[i].Value = Value;
                return Data[i].Value;
            }
        return Add(Key, Value);
    }
    __declspec(noinline) void Rehash()
    {
        INT *NewHash = (INT *)GMalloc->Malloc(HashCount * sizeof(INT), 0);
        for (INT i = 0; i < HashCount; i++)
            NewHash[i] = -1;
        if (Hash)
            GMalloc->Free(Hash);
        Hash = NewHash;
    }
    __declspec(noinline) INT Remove(const TCHAR *Key)
    {
        FString K(Key);
        return MapRemoveKey(this, K);
    }
    __forceinline void Empty()
    {
        for (INT i = 0; i < ArrayNum; i++)
            (&Data[i])->~TPair();
        ArrayNum = 0;
        if (Data)
        {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
        HashCount = 8;
        Rehash();
    }

    class TIterator
    {
    public:
        TIterator(TMapBase &InMap) : Map(InMap), Index(0) {}
        operator UBOOL() const { return Index < Map.ArrayNum; }
        void operator++() { ++Index; }
        FString &Key() const { return Map.Data[Index].Key; }
        FConfigFile &Value() const { return Map.Data[Index].Value; }
    private:
        TMapBase &Map;
        INT Index;
    };
};

class FConfigCacheIni : public FConfigCache, public TMapBase
{
public:
    FString SystemIni; // 0x18
    FString UserIni;   // 0x24
    FConfigFile *Find(const TCHAR *InFilename, UBOOL CreateIfNotFound);
    void Flush(UBOOL Read, const TCHAR *Filename);
    ~FConfigCacheIni();
};

void FConfigCacheIni::Flush(UBOOL Read, const TCHAR *Filename)
{
    for (TIterator It(*(TMapBase *)this); It; ++It)
    {
        FString &Key = It.Key();
        if (!Filename || _wcsicmp(*Key, Filename) == 0)
        {
            FConfigFile &File = It.Value();
            File.Write(*Key);
        }
    }
    if (Read)
    {
        if (Filename)
            Remove(Filename);
        else
            Empty();
    }
}

// Scaffolding for the link, not part of the unit.
// FConfigCacheIni::~FConfigCacheIni
FConfigCacheIni::~FConfigCacheIni()
{
    Flush(1, 0);
}
void Escape(void *);
void Driver_10770()
{
    Escape(&GMalloc);
    // Retail reaches Flush through the table too, which the destructor refers to.
    static_cast<FConfigCacheIni *>(GConfig)->FConfigCacheIni::~FConfigCacheIni();
}
