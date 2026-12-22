// versus_property_core.h -- the core's types as the property windows use them
//
// Takes the place of versus_core_base.h when included first: its arrays empty, search and destroy
// themselves in line, as the window code does, and the configuration cache shows its setters.
#ifndef VERSUS_CORE_BASE_H
#define VERSUS_CORE_BASE_H

typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef unsigned char BYTE;
typedef unsigned short _WORD;
typedef unsigned short TCHAR;
typedef char ANSICHAR;

extern "C" {
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) TCHAR *__cdecl wcsstr(const TCHAR *Text, const TCHAR *Find);
__declspec(dllimport) TCHAR *__cdecl wcschr(const TCHAR *Text, TCHAR Find);
__declspec(dllimport) unsigned long __cdecl wcstoul(const TCHAR *Text, TCHAR **End, int Base);
__declspec(dllimport) int __cdecl _wtoi(const TCHAR *Text);
__declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
__declspec(dllimport) void *__cdecl memmove(void *Dest, const void *Src, unsigned int Count);
}

enum EName { NAME_None = 0, NAME_Color = 90, NAME_InitialState = 526, NAME_Log = 588 };

struct FNameEntry {
    INT Index;
    DWORD Flags;
    FNameEntry *HashNext;
    TCHAR Name[64];
};

enum { RF_Suppress = 0x1000 };

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag) = 0;
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag) = 0;
    virtual void Free(void *Original) = 0;
};
extern FMalloc *GMalloc;

template <class T> inline T Clamp(const T Value, const T Low, const T High)
{
    return Value < Low ? Low : Value < High ? Value : High;
}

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

template <class T> class TArray : public FArray {
public:
    TArray() {}
    ~TArray() { Remove(0, ArrayNum); }
    T &operator()(INT Index) { return static_cast<T *>(Data)[Index]; }
    const T &operator()(INT Index) const { return static_cast<const T *>(Data)[Index]; }
    T &Last() { return static_cast<T *>(Data)[ArrayNum - 1]; }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    using FArray::Remove;
    void Remove(INT Index, INT Count)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
    INT AddItem(const T &Item)
    {
        INT Index = Add();
        (*this)(Index) = Item;
        return Index;
    }
    INT AddUniqueItem(const T &Item);
    UBOOL FindItem(const T &Item, INT &Index) const
    {
        for (Index = 0; Index < ArrayNum; Index++)
            if ((*this)(Index) == Item)
                return 1;
        return 0;
    }
    INT FindItemIndex(const T &Item) const
    {
        for (INT Index = 0; Index < ArrayNum; Index++)
            if ((*this)(Index) == Item)
                return Index;
        return -1;
    }
    INT RemoveItem(const T &Item);
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
};

// What an empty FString reads as: the pooled L"" of the whole program. The window code's own
// literals are not pooled, so its units cannot spell this one as a literal.
// FAKEMATCH: the original is the literal L""; this name is invented.
extern const TCHAR EmptyFStringText[];

class FString : public TArray<TCHAR> {
public:
    FString() {}
    FString(const FString &Other);
    FString(INT InCount, const TCHAR *InSrc);
    FString(const TCHAR *In);
    ~FString();
    FString &operator=(const FString &Other);
    FString &operator=(const TCHAR *Other);
    FString &operator+=(const TCHAR *Str);
    FString operator+(const TCHAR *Str) const;
    FString operator+(const FString &Str) const;
    static FString __cdecl Printf(const TCHAR *Format, ...);

    const TCHAR *operator*() const { return Num() ? static_cast<const TCHAR *>(Data) : EmptyFStringText; }
    INT Len() const { return Num() ? Num() - 1 : 0; }
    UBOOL operator==(const TCHAR *Other) const { return _wcsicmp(**this, Other) == 0; }
    FString Left(INT Count) const;
    FString Mid(INT Start, INT Count = 0x7fffffff) const;
    INT InStr(const TCHAR *Find, UBOOL bRight = 0) const;
    UBOOL Split(const FString &Separator, FString *LeftPart, FString *RightPart,
        UBOOL bRight = 0) const;
};

enum EFindName { FNAME_Find, FNAME_Add, FNAME_Intrinsic };

class FName {
public:
    FName() {}
    FName(EName Name) : Index(Name) {}
    FName(const TCHAR *Name, EFindName FindType = FNAME_Add);
    const TCHAR *operator*() const { return Names(Index)->Name; }
    UBOOL operator==(const FName &Other) const { return Index == Other.Index; }
    UBOOL operator!=(const FName &Other) const { return Index != Other.Index; }

    static DWORD Initialized;
    static TArray<FNameEntry *> Names;
    static UBOOL SafeSuppressed(EName Event)
    {
        return Initialized && (Names(Event)->Flags & RF_Suppress);
    }

    INT Index;
};

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, EName Event) = 0;
    virtual void Flush() = 0;

    void Log(EName Event, const TCHAR *Text);
    void Log(const TCHAR *Text);
    void Log(const FString &Text);
    void Logf(EName Event, const TCHAR *Format, ...);
    void Logf(const TCHAR *Format, ...);
};
extern FOutputDevice *GNull;

// One section of a configuration file: its keys may repeat.
class TMultiMap_FString {
public:
    void MultiFind(const FString &Key, TArray<FString> &Values);
};
class FConfigSection : public TMultiMap_FString {
};

class FConfigCache {
public:
    virtual void Virtual0() = 0;
    virtual void Virtual1() = 0;
    virtual void Virtual2() = 0;
    virtual const TCHAR *GetStr(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key,
        const TCHAR *Filename) = 0;
    virtual void Virtual4() = 0;
    virtual FConfigSection *GetSection(const TCHAR *Section, INT unk_1, UBOOL bForce,
        UBOOL bConst, const TCHAR *Filename) = 0;
    virtual void Virtual6() = 0;
    virtual void Virtual7() = 0;
    virtual void SetInt(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key, INT Value,
        const TCHAR *Filename) = 0;
    virtual void Virtual9() = 0;
    virtual void SetString(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key,
        const TCHAR *Value, const TCHAR *Filename) = 0;
};
extern FConfigCache *GConfig;

extern TCHAR GCmdLine[];
UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, TCHAR *Value, INT MaxLen);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FString &Value);
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);
void __cdecl appMemcpy(void *Dest, const void *Src, INT Count);

#endif
