// versus_config_file_read.h -- the string class and the string-keyed maps, as the functions that
// read a configuration file use them
//
// The maps' members stay out of line here; versus_config_file_read_link.cpp holds their bodies.
#ifndef VERSUS_CONFIG_FILE_READ_H
#define VERSUS_CONFIG_FILE_READ_H

#include "versus_build.h"
#include "unreal_types.h"

extern "C" {
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) TCHAR *__cdecl wcsstr(const TCHAR *Text, const TCHAR *Find);
}
inline INT appStrlen(const TCHAR *Text) { return (INT)wcslen(Text); }
inline TCHAR *appStrstr(const TCHAR *Text, const TCHAR *Find) { return wcsstr(Text, Find); }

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
    INT ArrayNum;
    INT ArrayMax;
};

class FString : public FArray {
public:
    FString() {}
    FString(const TCHAR *In);
    ~FString();

    const TCHAR *operator*() const { return Num() ? static_cast<const TCHAR *>(Data) : L""; }
};

template <class T> class TArray : public FArray {
public:
    TArray() {}
    ~TArray();
    T &operator()(INT Index) { return static_cast<T *>(Data)[Index]; }
    void Empty(INT Slack = 0);
    void Remove(INT Index, INT Count);
    void Shrink();
};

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
        Pairs.Empty();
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
extern FFileManager *GFileManager;

UBOOL appLoadFileToString(FString &Result, const TCHAR *Filename, FFileManager *FileManager);
INT ExtractNumberMarker_11960(TCHAR *Text);

#endif
