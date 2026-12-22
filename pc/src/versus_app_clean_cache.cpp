// versus_app_clean_cache.cpp -- clearing old files out of the package cache
#include "versus_build.h"
#include "unreal_types.h"

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag) = 0;
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag) = 0;
    virtual void Free(void *Original) = 0;
};
extern FMalloc *GMalloc;

// guess: assertions that this build compiles out. They emit nothing, but the link still sees a
// branch that never returns, and that decides which calls after it are expanded: retail expands
// the destructor of the function's last list and calls it for the first. What each one tests is
// not known.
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
    void Remove(INT Index, INT Count, INT ElementSize);

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template<class T> class TArray : public FArray {
public:
    TArray(const TArray &Other);
    ~TArray()
    {
        check(ArrayNum >= 0);
        Remove(0, ArrayNum);
    }
    T &operator()(INT Index) { return static_cast<T *>(Data)[Index]; }
    inline void Remove(INT Index, INT Count = 1);
};

template<class T> void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

class FString {
public:
    FString(const FString &Other);
    ~FString();
    FString &operator=(const FString &Other);
    FString operator+(const FString &Str) const;
    FString operator*(const TCHAR *Str) const;
    static FString __cdecl Printf(const TCHAR *Format, ...);

    INT Num() const { return ArrayNum; }
    const TCHAR *operator*() const { return Num() ? Data : L""; }

    TCHAR *Data;
    INT ArrayNum;
    INT ArrayMax;
};

// The engine's settings object; versus_system_object.h has all of it.
class USystem {
public:
    INT unk_0[12];
    INT PurgeCacheDays;
    INT unk_34[3];
    FString CachePath;
    FString CacheExt;
};
extern USystem *GSys;

class FFileManager {
public:
    virtual void VirtualSlot0() = 0;
    virtual void VirtualSlot1() = 0;
    virtual void VirtualSlot2() = 0;
    virtual void VirtualSlot3() = 0;
    virtual void VirtualSlot4() = 0;
    virtual UBOOL Delete(const TCHAR *Filename, UBOOL RequireExists = 0,
        UBOOL EvenReadOnly = 0) = 0;
    virtual void VirtualSlot6() = 0;
    virtual void VirtualSlot7() = 0;
    virtual void VirtualSlot8() = 0;
    virtual void VirtualSlot9() = 0;
    virtual void VirtualSlot10() = 0;
    virtual void VirtualSlot11() = 0;
    virtual TArray<FString> FindFiles(const TCHAR *Filename, UBOOL Files, UBOOL Directories) = 0;
};
extern FFileManager *GFileManager;

INT GetFileAgeDays(const TCHAR *Filename);

// appCleanFileCache: deletes the temporary files and the cached packages past their age.
// FAKEMATCH: the original's reason for these expansions is not known. The checks here emit nothing,
// their tests are invented, and they stand where they make the link expand the calls retail does.
void appCleanFileCache()
{
    check(GSys);
    check(GFileManager);
    check(GSys->PurgeCacheDays >= 0);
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

// Scaffolding for the link, not part of the unit.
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
