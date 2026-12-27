// config_command_search.cpp -- looking through every configuration file for a key, or for the keys
// whose value holds a command

#include "../build.h"
#include "../../unreal_types.h"
#include "config_cache.h"
#include "../lib/crt/kept_text.h"
#include "containers.h"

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
ANSICHAR *appStrfindAnsi(ANSICHAR *Text, const ANSICHAR *Find);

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
        ~TIterator() {}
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

class FConfigCacheIni : public FConfigCache, public TMapBase<FString, FConfigFile> {
public:
    virtual void GetInt(ANSICHAR *Section, ANSICHAR *Key, ANSICHAR *Result);
    virtual void GetFloat(ANSICHAR *Section, ANSICHAR *Command, ANSICHAR *Result);
};

typedef TMapBase<FString, FConfigFile>::TIterator FFileIterator;
typedef FConfigSection::TIterator FValueIterator;

enum { MAX_ResultLength = 253 };

// FConfigCacheIni::FindNextKey: each call answers the next key of the section whose value holds
// the command, as "section key file". The search starts over after the last one.
void FConfigCacheIni::GetFloat(ANSICHAR *Section, ANSICHAR *Command, ANSICHAR *Result)
{
    static FFileIterator File(this);
    UBOOL SectionChanged = 0;
    for (; File; ++File) {
        FConfigFile &Config = File.Value();
        static FConfigSection *Values = Config.Find(ANSI_TO_TCHAR(Section));
        FConfigSection *Found = Config.Find(ANSI_TO_TCHAR(Section));
        if (Values != Found) {
            SectionChanged = 1;
            Values = Found;
        }
        if (Values) {
            static FValueIterator Value(Values);
            if (SectionChanged)
                Value = FValueIterator(Values);
            for (; Value; ++Value) {
                ANSICHAR *Text = appToAnsi(*Value.Value(), 0);
                while (*Text == ' ')
                    Text++;
                if (appStrfindAnsi(Text, Command)) {
                    ANSICHAR *FileName = appToAnsi(*File.Key(), 0);
                    while (*FileName == ' ' || *FileName == '\t')
                        FileName++;
                    ANSICHAR *Key = appToAnsi(*Value.Key(), 0);
                    if (strlen(FileName) + strlen(Section) + strlen(Key) < MAX_ResultLength) {
                        strcpy(Result, Section);
                        strcat(Result, SpaceText);
                        strcat(Result, Key);
                        strcat(Result, SpaceText);
                        strcat(Result, FileName);
                    }
                    ++Value;
                    return;
                }
            }
        }
    }
    File = FFileIterator(this);
}

#define ANSI_TO_TCHAR(Text) winToUNICODE( \
    (TCHAR *)appAlloca(winGetSizeUNICODE(Text) * sizeof(TCHAR)), Text, winGetSizeUNICODE(Text))

enum { MAX_FileListLength = 255 };

// FConfigCacheIni::FindKeyFiles: adds to the result the quoted name of every file that has the
// key in the section. The name is invented from that role.
void FConfigCacheIni::GetInt(ANSICHAR *Section, ANSICHAR *Key, ANSICHAR *Result)
{
    for (TMapBase<FString, FConfigFile>::TIterator File(this); File; ++File) {
        FConfigFile &Config = File.Value();
        FConfigSection *Values = Config.Find(ANSI_TO_TCHAR(Section));
        if (Values && Values->Find(ANSI_TO_TCHAR(Key))) {
            ANSICHAR *FileName = appToAnsi(*File.Key(), 0);
            while (*FileName == ' ' || *FileName == '\t')
                FileName++;
            if (strlen(FileName) + strlen(Result) + 3 < MAX_FileListLength) {
                strcat(Result, "\"");
                strcat(Result, FileName);
                strcat(Result, "\" ");
            }
        }
    }
}
