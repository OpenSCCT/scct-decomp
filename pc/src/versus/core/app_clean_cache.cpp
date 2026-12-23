// app_clean_cache.cpp -- clearing old files out of the package cache
#include "../build.h"
#include "../../unreal_types.h"
#include "memory_allocator.h"
#include "file_manager.h"
#include "containers.h"
#include "array_free.h"

// guess: assertions that this build compiles out. They emit nothing, but the link still sees a
// branch that never returns, and that decides which calls after it are expanded: retail expands
// the destructor of the function's last list and calls it for the first. What each one tests is
// not known.
__declspec(noreturn) void FailAssert(const char *Expression);
#define check(Expression) { if (0) FailAssert(#Expression); }

template<class T> inline TArray<T>::~TArray()
{
    check(ArrayNum >= 0);
    Remove(0, ArrayNum);
}

template<class T> void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

// The engine's settings object; object/system_object.h has all of it.
class USystem {
public:
    INT unk_0[12];
    INT PurgeCacheDays;
    INT unk_34[3];
    FString CachePath;
    FString CacheExt;
};
extern USystem *GSys;

INT GetFileAgeDays(const TCHAR *Filename);

// appCleanFileCache: deletes the temporary files and the cached packages past their age.
void appCleanFileCache()
{
    {
        FString Temp = FString::Printf(L"%s\\*.tmp", *GSys->CachePath);
        TArray<FString> Found = GFileManager->FindFiles(*Temp, 1, 0);
        for (INT i = 0; i < Found.Num(); i++) {
            Temp = FString::Printf(L"%s\\%s", *GSys->CachePath, *Found(i));
            GFileManager->Delete(*Temp);
        }
    }
    TArray<FString> Found =
        GFileManager->FindFiles(*(GSys->CachePath * L"*" + GSys->CacheExt), 1, 0);
    if (GSys->PurgeCacheDays) {
        for (INT i = 0; i < Found.Num(); i++) {
            FString Temp = FString::Printf(L"%s\\%s", *GSys->CachePath, *Found(i));
            if (GetFileAgeDays(*Temp) > GSys->PurgeCacheDays)
                GFileManager->Delete(*Temp);
        }
    }
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void MayThrow(void *);
TArray<FString> MakeList();
void Driver_e080()
{
    Escape(&GMalloc);
    TArray<FString> List = MakeList();
    MayThrow(&List);
    appCleanFileCache();
}
