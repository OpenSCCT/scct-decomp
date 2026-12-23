// file_manager_delete.cpp -- deleting a directory with everything below it
#include "../build.h"
#include "../../unreal_types.h"
#include "memory_allocator.h"
#include "windows_file_manager.h"
#include "containers.h"
#include "array_free.h"
#include "array_assign.h"

#define TEXT(s) L##s

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
inline INT appStrlen(const TCHAR *Text) { return wcslen(Text); }

// guess: assertions that this build compiles out. They emit nothing, but the link still sees a
// branch that never returns, and that decides which calls after it are expanded: retail expands
// the list's destructor at two of its four sites. What each one tests is not known.
__declspec(noreturn) void FailAssert(const char *Expression);
#define check(Expression) { if (0) FailAssert(#Expression); }

inline FString &FString::operator*=(const TCHAR *Str)
{
    if (ArrayNum > 1 && (*this)(ArrayNum - 2) != '\\')
        *this += TEXT("\\");
    return *this += Str;
}

template<class T> inline TArray<T>::~TArray()
{
    check(ArrayNum >= 0);
    Remove(0, ArrayNum);
}

template<class T> inline void TArray<T>::Remove(INT Index, INT Count)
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

// The path join operators, recorded from core/string_path_join.cpp.
FString FString::operator*(const TCHAR *Text) const
{
    return FString(*this) *= Text;
}

FString FString::operator*(const FString &Text) const
{
    return operator*(*Text);
}

// FFileManagerGeneric::DeleteDirectory: deletes a directory's files and directories, then itself.
UBOOL FFileManagerGeneric::DeleteDirectory(const TCHAR *Path, UBOOL RequireExists, UBOOL Tree)
{
    if (!appStrlen(Path))
        return 0;
    FString Spec = FString(Path) * TEXT("*");
    TArray<FString> List = FindFiles(*Spec, 1, 0);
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
#include "file_manager_scaffold.h"
inline void *operator new(unsigned int, void *Memory) { return Memory; }
void Escape(void *);
void MayThrow(void *);
TArray<FString> MakeList();
FFileManagerGeneric *Driver_9210(void *Memory, TArray<FString> &Dest, FString *Out,
                                 const FString &A, const FString &B)
{
    Escape(&GMalloc);
    FFileManagerGeneric *Manager = new (Memory) FScaffoldFileManager;
    Escape(Manager);
    Dest = MakeList();
    TArray<FString> Lists[2];
    MayThrow(Lists);
    Out[0] += *(A * B);
    Out[1] += *(B * A);
    return Manager;
}
