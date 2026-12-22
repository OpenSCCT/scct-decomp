// versus_config_text_append.h -- the string class with its append, and the string-keyed maps, as
// the functions that turn a configuration file into text use them
//
// The bodies are visible so that the link can expand them where retail does.
#ifndef VERSUS_CONFIG_TEXT_APPEND_H
#define VERSUS_CONFIG_TEXT_APPEND_H

#include "versus_build.h"
#include "unreal_types.h"

extern "C" {
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
}
inline INT appStrlen(const TCHAR *Text) { return (INT)wcslen(Text); }
inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src) { return wcscpy(Dest, Src); }

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag) = 0;
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag) = 0;
    virtual void Free(void *Original) = 0;
};
extern FMalloc *GMalloc;

// guess: assertions that this build compiles out. They emit nothing, but the link still sees a
// branch that never returns, and that decides which calls after it are expanded. Where they stand
// is inferred from those calls. What each one tests is not known.
__declspec(noreturn) void FailAssert(const char *Expression);
#define check(Expression) { if (0) FailAssert(#Expression); }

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
    inline INT Add(INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    ~TArray() { Remove(0, ArrayNum, sizeof(T)); }
    INT Add(INT Count) { return FArray::Add(Count, sizeof(T)); }
    T &operator()(INT Index) { return static_cast<T *>(Data)[Index]; }
};

class FString : public TArray<TCHAR> {
public:
    FString() {}
    inline ~FString();
    inline FString &operator+=(const TCHAR *Str);
    FString &operator+=(const FString &Str) { return *this += *Str; }
    static FString __cdecl Printf(const TCHAR *Format, ...);

    const TCHAR *operator*() const { return Num() ? static_cast<const TCHAR *>(Data) : L""; }
};

// FArray::Add, 0x44e0
INT FArray::Add(INT Count, INT ElementSize)
{
    INT Index = ArrayNum;
    if ((ArrayNum += Count) > ArrayMax) {
        ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
        if (!Data)
            Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
        else
            Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
    }
    return Index;
}

// FString::~FString, 0x48b0
FString::~FString()
{
    ArrayNum = 0;
    if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

// FString::operator+=, 0x4930
FString &FString::operator+=(const TCHAR *Str)
{
    if (*Str) {
        if (ArrayNum) {
            INT Index = ArrayNum - 1;
            TArray<TCHAR>::Add(appStrlen(Str));
            appStrcpy(&(*this)(Index), Str);
        } else {
            check(ArrayMax == 0);
            TArray<TCHAR>::Add(appStrlen(Str) + 1);
            appStrcpy(&(*this)(0), Str);
        }
    }
    return *this;
}

// A map as the writers see it: a list of pairs in the order they were added.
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
        TIterator(TMapBase &InMap) : Map(InMap), Pairs(InMap.Pairs), Index(0) {}
        void operator++() { ++Index; }
        operator UBOOL() const { return Index < Pairs.Num(); }
        TK &Key() const { return Pairs(Index).Key; }
        TI &Value() const { return Pairs(Index).Value; }

    private:
        TMapBase &Map;
        TArray<TPair> &Pairs;
        INT Index;
    };

    TArray<TPair> Pairs;
    INT *Hash;
    INT HashCount;
};

class FConfigSection : public TMapBase<FString, FString> {
};

class FConfigFile : public TMapBase<FString, FConfigSection> {
public:
    void WriteToText(FString &Text);
    UBOOL Write(const TCHAR *Filename);

    UBOOL Dirty;
    UBOOL NoSave;
    UBOOL Quotes;
};

extern const TCHAR LineTerminator[];        // "\r\n"

#endif
