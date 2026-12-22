// versus_config_key_search.cpp -- looking through every configuration file for one key
#include "versus_build.h"
#include "unreal_types.h"

extern "C" {
void *__cdecl _alloca(unsigned int Size);
unsigned int __cdecl strlen(const char *Text);
char *__cdecl strcpy(char *Dest, const char *Source);
char *__cdecl strcat(char *Dest, const char *Source);
__declspec(dllimport) INT __stdcall MultiByteToWideChar(unsigned int CodePage, DWORD Flags,
    const ANSICHAR *Source, INT SourceLength, TCHAR *Dest, INT DestLength);
}
#pragma intrinsic(strlen, strcpy, strcat)

// The engine's text conversions: a buffer on the caller's stack, filled by the system.
#define appAlloca(Size) (((Size) == 0) ? 0 : _alloca(((Size) + 7) & ~7))
inline INT winGetSizeUNICODE(const ANSICHAR *Source)
{
    return MultiByteToWideChar(0, 0, Source, -1, 0, 0);
}
inline TCHAR *winToUNICODE(TCHAR *Dest, const ANSICHAR *Source, INT Count)
{
    MultiByteToWideChar(0, 0, Source, -1, Dest, Count);
    return Dest;
}
#define ANSI_TO_TCHAR(Text) winToUNICODE( \
    (TCHAR *)appAlloca(winGetSizeUNICODE(Text) * sizeof(TCHAR)), Text, winGetSizeUNICODE(Text))

ANSICHAR *appToAnsi(const TCHAR *Text, ANSICHAR *Buffer);

// Retail keeps these texts in writable data.
extern const ANSICHAR OpeningQuote[];   // "
extern const ANSICHAR ClosingQuote[];   // " and a space

extern const TCHAR EmptyText[];     // L""

class FArray {
public:
    INT Num() const { return ArrayNum; }

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT Index) { return static_cast<T *>(Data)[Index]; }
};

class FString : public TArray<TCHAR> {
public:
    FString(const TCHAR *In);
    ~FString();
    const TCHAR *operator*() const { return Num() ? static_cast<const TCHAR *>(Data) : EmptyText; }
};

template <class TK, class TI> class TMapBase {
public:
    struct TPair {
        INT HashNext;
        TK Key;
        TI Value;
    };

    // Walks the pairs in the order they were added.
    class TIterator {
    public:
        TIterator(TMapBase *InMap) : Map(InMap), Pairs(&InMap->Pairs), Index(0) {}
        void operator++() { ++Index; }
        operator UBOOL() const { return Index < Pairs->Num(); }
        TK &Key() const { return (*Pairs)(Index).Key; }
        TI &Value() const { return (*Pairs)(Index).Value; }

    private:
        TMapBase *Map;
        TArray<TPair> *Pairs;
        INT Index;
    };

    TI *Find(const TK &Key);

    TArray<TPair> Pairs;
    INT *Hash;
    INT HashCount;
};

class FConfigSection : public TMapBase<FString, FString> {
};

class FConfigFile : public TMapBase<FString, FConfigSection> {
public:
    UBOOL Dirty;
    UBOOL NoSave;
    UBOOL Quotes;
};

class FConfigCache {
public:
    virtual void VirtualSlot0() = 0;
    virtual void FindKeyFiles(ANSICHAR *Section, ANSICHAR *Key, ANSICHAR *Result) = 0;
};

class FConfigCacheIni : public FConfigCache, public TMapBase<FString, FConfigFile> {
public:
    virtual void FindKeyFiles(ANSICHAR *Section, ANSICHAR *Key, ANSICHAR *Result);
};

enum { MAX_ResultLength = 255 };

// FConfigCacheIni::FindKeyFiles: adds to the result the quoted name of every file that has the
// key in the section. The name is invented from that role.
void FConfigCacheIni::FindKeyFiles(ANSICHAR *Section, ANSICHAR *Key, ANSICHAR *Result)
{
    for (TMapBase<FString, FConfigFile>::TIterator File(this); File; ++File) {
        FConfigFile &Config = File.Value();
        FConfigSection *Values = Config.Find(ANSI_TO_TCHAR(Section));
        if (Values && Values->Find(ANSI_TO_TCHAR(Key))) {
            ANSICHAR *FileName = appToAnsi(*File.Key(), 0);
            while (*FileName == ' ' || *FileName == '\t')
                FileName++;
            if (strlen(FileName) + strlen(Result) + 3 < MAX_ResultLength) {
                strcat(Result, OpeningQuote);
                strcat(Result, FileName);
                strcat(Result, ClosingQuote);
            }
        }
    }
}
