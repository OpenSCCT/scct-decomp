// platform_init.cpp -- starting the core: directories, command line, processor and clock

#include "../build.h"
#include "memory_allocator.h"
#include "config_cache.h"
#include "file_manager.h"
#include "../classes/object_globals.h"
#include "core_globals.h"
#include "containers.h"
#include "array_shrink.h"
#include "../../unreal_types.h"

extern "C" __declspec(dllimport) void __stdcall PostQuitMessage(INT ExitCode);

// guess: asks the program to quit, once, when its console is closed
INT __stdcall ConsoleControlHandler(DWORD Type)
{
    if (!GIsRequestingExit) {
        PostQuitMessage(0);
        GIsRequestingExit = 1;
    }
    return 1;
}

void ExitSharedStrings();
void ExitNames();

// UnnamedShutdown_140e0
void UnnamedShutdown_140e0()
{
    ExitSharedStrings();
    if (GConfig) {
        GConfig->Exit();
        delete GConfig;
        GConfig = 0;
    }
    GFileManager->Shutdown();
    ExitNames();
}

// Rotating static string buffers (appStaticString1024 style).

inline TCHAR *appStaticString1024()
{
    TCHAR *Result = GStaticStrings[GStaticStringIndex++ & 0xff];
    Result[0] = 0;
    return Result;
}

// appToAnsi: TCHAR -> ANSI, non-Latin-1 characters become 0x7f.
ANSICHAR *appToAnsi(const TCHAR *Str, ANSICHAR *ACh)
{
    if (!Str)
        return 0;
    ANSICHAR *UserBuffer = ACh;
    if (!ACh)
        ACh = (ANSICHAR *)appStaticString1024();
    INT i;
    for (i = 0; (UserBuffer || i < 1023) && Str[i]; i++)
        ACh[i] = (ANSICHAR)(Str[i] < 0x100 ? Str[i] : 0x7f);
    ACh[i] = 0;
    return ACh;
}

// appFromAnsi: ANSI -> TCHAR.
TCHAR *appFromAnsi(const ANSICHAR *Str, TCHAR *UCh)
{
    if (!Str)
        return 0;
    TCHAR *UserBuffer = UCh;
    if (!UCh)
        UCh = appStaticString1024();
    INT i;
    for (i = 0; (UserBuffer || i < 1023) && Str[i]; i++)
        UCh[i] = (unsigned char)Str[i];
    UCh[i] = 0;
    return UCh;
}

extern "C" __declspec(dllimport) INT __cdecl _wcsicmp(const TCHAR *, const TCHAR *);
DWORD appStrihash(const TCHAR *Data);

struct TPair
{
    INT HashNext;
    FString Key;
    FString Value;
};

class FStringMap
{
public:
    FArray Pairs;      // TArray<TPair>
    INT *Hash;
    INT HashCount;

    FStringMap();
    void Rehash();
    void Shrink();
    FString *Find(const FString &Key);
    TPair *PairData() const { return (TPair *)Pairs.Data; }
};

// FStringMap::FStringMap
FStringMap::FStringMap()
    : Hash(0), HashCount(8)
{
    Rehash();
}

// FStringMap::Shrink
void FStringMap::Shrink()
{
    Pairs.Shrink(sizeof(TPair));
    while (HashCount > Pairs.Num() * 2 + 8)
        HashCount /= 2;
    Rehash();
}

// FStringMap::Find
FString *FStringMap::Find(const FString &Key)
{
    for (INT i = Hash[appStrihash(*Key) & (HashCount - 1)]; i != -1; i = PairData()[i].HashNext) {
        const FString &PairKey = PairData()[i].Key;
        if (_wcsicmp(*PairKey, *Key) == 0)
            return &PairData()[i].Value;
    }
    return 0;
}

// Scaffolding for the link, not part of the units.
TCHAR appToUpper(TCHAR c);
DWORD appStrihash(const TCHAR *Data)
{
    DWORD Hash = 0;
    while (*Data) {
        TCHAR Ch = appToUpper(*Data++);
        Hash = ((Hash >> 8) & 0x00FFFFFF) ^ GCRCTable[(Hash ^ (Ch & 0xff)) & 0xff];
        Hash = ((Hash >> 8) & 0x00FFFFFF) ^ GCRCTable[(Hash ^ (Ch >> 8)) & 0xff];
    }
    return Hash;
}
void FStringMap::Rehash()
{
    INT *NewHash = (INT *)GMalloc->Malloc(HashCount * sizeof(INT), L"HashMapHash");
    INT i;
    for (i = 0; i < HashCount; i++)
        NewHash[i] = -1;
    for (i = 0; i < Pairs.Num(); i++) {
        TPair &Pair = PairData()[i];
        INT iHash = appStrihash(*Pair.Key) & (HashCount - 1);
        Pair.HashNext = NewHash[iHash];
        NewHash[iHash] = i;
    }
    if (Hash)
        GMalloc->Free(Hash);
    Hash = NewHash;
}

void Escape(void *);
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Driver_141a0(const ANSICHAR *S, TCHAR *U) { Escape(&GStaticStringIndex); Escape(appFromAnsi(S, U)); }
void Driver_14200(void *Mem) { Escape(new(Mem) FStringMap); }
void Driver_14250(FStringMap *M) { Escape(&GMalloc); M->Shrink(); }
void Driver_142b0(FStringMap *M, const FString *K) { Escape(M->Find(*K)); }
void Driver_14120(const TCHAR *S, ANSICHAR *A) { Escape(&GStaticStringIndex); Escape((void *)&appToAnsi); Escape(appToAnsi(S, A)); }
