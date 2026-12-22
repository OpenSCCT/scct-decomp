// versus_file_manager_delete.cpp -- deleting a directory with everything below it
#include "versus_build.h"

typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef unsigned short TCHAR;

#define TEXT(s) L##s

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
inline INT appStrlen(const TCHAR *Text) { return wcslen(Text); }

// guess: assertions that this build compiles out. They emit nothing, but the link still sees a
// branch that never returns, and that decides which calls after it are expanded: retail expands
// the list's destructor at two of its four sites. What each one tests is not known.
__declspec(noreturn) void FailAssert(const char *Expression);
#define check(Expression) { if (0) FailAssert(#Expression); }

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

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
    void Empty(INT ElementSize, INT Slack);
    void Remove(INT Index, INT Count, INT ElementSize);
};

template<class T> class TArray : public FArray {
public:
    TArray() {}
    TArray(const TArray &Other);
    ~TArray()
    {
        check(ArrayNum >= 0);
        Remove(0, ArrayNum);
    }
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    const T &operator()(INT Index) const { return ((T *)Data)[Index]; }
    inline void Remove(INT Index, INT Count = 1);
    void Empty(INT Slack = 0);
    TArray &operator=(const TArray &Other)
    {
        if (this != &Other) {
            Empty(Other.ArrayNum);
            for (INT i = 0; i < Other.ArrayNum; i++)
                new (*this) T(Other(i));
        }
        return *this;
    }
};

template<class T> void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

template<class T> void TArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}

template<class T> inline void *operator new(unsigned int Size, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

class FString {
public:
    TCHAR *Data;
    INT ArrayNum;
    INT ArrayMax;

    FString(const FString &Other);
    FString(const TCHAR *In);
    ~FString();
    const TCHAR *operator*() const { return ArrayNum ? Data : TEXT(""); }
    FString &operator+=(const TCHAR *Text);
    FString &operator*=(const TCHAR *Text)
    {
        if (ArrayNum > 1 && Data[ArrayNum - 2] != '\\')
            *this += TEXT("\\");
        return *this += Text;
    }
    FString operator*(const TCHAR *Text) const;
    FString operator*(const FString &Text) const;
};

// The path join operators, recorded from versus_string_path_join.cpp.
FString FString::operator*(const TCHAR *Text) const
{
    return FString(*this) *= Text;
}

FString FString::operator*(const FString &Text) const
{
    return operator*(*Text);
}

class FFileManagerGeneric {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual UBOOL Delete(const TCHAR *Filename, UBOOL RequireExists, UBOOL EvenReadOnly);
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual UBOOL MakeDirectory(const TCHAR *Path, UBOOL Tree);
    virtual UBOOL DeleteDirectory(const TCHAR *Path, UBOOL RequireExists, UBOOL Tree);
    virtual TArray<FString> FindFiles(const TCHAR *Filename, UBOOL Files, UBOOL Directories);
};

extern const TCHAR AllFilesText[]; // "*"

// FFileManagerGeneric::DeleteDirectory: deletes a directory's files and directories, then itself.
// FAKEMATCH: the original's reason for these expansions is not known. The checks here emit nothing,
// their tests are invented, and they stand where they make the link expand the calls retail does.
UBOOL FFileManagerGeneric::DeleteDirectory(const TCHAR *Path, UBOOL RequireExists, UBOOL Tree)
{
    check(Path);
    if (!appStrlen(Path))
        return 0;
    FString Spec = FString(Path) * AllFilesText;
    TArray<FString> List = FindFiles(*Spec, 1, 0);
    check(List.Num() >= 0);
    for (INT i = 0; i < List.Num(); i++)
        if (!Delete(*(FString(Path) * List(i)), 1, 1))
            return 0;
    List = FindFiles(*Spec, 0, 1);
    for (i = 0; i < List.Num(); i++)
        if (!DeleteDirectory(*(FString(Path) * List(i)), 1, 1))
            return 0;
    return DeleteDirectory(Path, RequireExists, 0);
}

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Memory) { return Memory; }
void Escape(void *);
void MayThrow(void *);
TArray<FString> MakeList();
FFileManagerGeneric *Driver_9210(void *Memory, TArray<FString> &Dest, FString *Out,
                                 const FString &A, const FString &B)
{
    Escape(&GMalloc);
    FFileManagerGeneric *Manager = new (Memory) FFileManagerGeneric;
    Escape(Manager);
    Dest = MakeList();
    TArray<FString> Lists[2];
    MayThrow(Lists);
    Out[0] += *(A * B);
    Out[1] += *(B * A);
    return Manager;
}
