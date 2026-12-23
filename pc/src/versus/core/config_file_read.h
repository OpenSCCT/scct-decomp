// config_file_read.h -- the string class and the string-keyed maps, as the functions that
// read a configuration file use them
//
// The maps' members stay out of line here; core/config_file_read_link.cpp holds their bodies.
#ifndef VERSUS_CORE_CONFIG_FILE_READ_H
#define VERSUS_CORE_CONFIG_FILE_READ_H

#include "../build.h"
#include "../../unreal_types.h"
#include "memory_allocator.h"
#include "file_manager.h"
#include "containers.h"
#include "array_free.h"

extern "C" {
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) TCHAR *__cdecl wcsstr(const TCHAR *Text, const TCHAR *Find);
}
inline INT appStrlen(const TCHAR *Text) { return (INT)wcslen(Text); }
inline TCHAR *appStrstr(const TCHAR *Text, const TCHAR *Find) { return wcsstr(Text, Find); }

template <class TK, class TI> class TMapBase {
public:
    struct TPair {
        // 0x14f90: out of line in the executable.
        __declspec(noinline) TPair(const TCHAR *InKey, const TCHAR *InValue)
            : Key(InKey), Value(InValue) {}

        INT HashNext;
        TK Key;
        TI Value;
    };

    TMapBase();
    ~TMapBase();
    void Empty()
    {
        Pairs.Empty(0);
        HashCount = 8;
        Rehash();
    }
    void Rehash();
    void Shrink();
    TI *Find(const TK &Key);
    TI &Set(const TCHAR *InKey, const TI &InValue);

    TArray<TPair> Pairs;
    INT *Hash;
    INT HashCount;
};

// 0x14200: the link expands this at one of its two calls and keeps the other.
template <class TK, class TI> TMapBase<TK, TI>::TMapBase() : Hash(0), HashCount(8)
{
    Rehash();
}

// The map of a section's values adds from plain text.
class FConfigSection : public TMapBase<FString, FString> {
public:
    FString &Add(const TCHAR *InKey, const TCHAR *InValue);
};

class FConfigFile : public TMapBase<FString, FConfigSection> {
public:
    void ProcessInputFileContents(FString &Contents);
    void Read(const TCHAR *Filename);
};

class FFileManager;

UBOOL appLoadFileToString(FString &Result, const TCHAR *Filename, FFileManager *FileManager);
INT ExtractNumberMarker_11960(TCHAR *Text);

#endif
