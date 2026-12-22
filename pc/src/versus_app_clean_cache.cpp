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
    ~TArray() { Remove(0, ArrayNum); }
    T &operator()(INT Index) { return static_cast<T *>(Data)[Index]; }
    void Remove(INT Index, INT Count = 1);
};

template<class T> void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

// FAKEMATCH: the original is TArray<FString>. Retail expands the destructor of the function's last
// list and calls the same destructor for its first one; this build would call both.
template<class T> class TArrayExpanded : public FArray {
public:
    TArrayExpanded(const TArrayExpanded &Other);
    __forceinline ~TArrayExpanded() { Remove(0, ArrayNum); }
    T &operator()(INT Index) { return static_cast<T *>(Data)[Index]; }
    __forceinline void Remove(INT Index, INT Count)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
};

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
// FAKEMATCH: the original is FFileManager; this one only returns the list type above.
class FFileManagerExpanded {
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
    virtual TArrayExpanded<FString> FindFiles(const TCHAR *Filename, UBOOL Files, UBOOL Directories) = 0;
};
extern FFileManager *GFileManager;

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
    TArrayExpanded<FString> Found =
        ((FFileManagerExpanded *)GFileManager)->FindFiles(*(GSys->CachePath * L"*" + GSys->CacheExt), 1, 0);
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
