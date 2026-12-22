// versus_object_registry.h -- the lists of drivers and preference pages the engine reads from its
// .int files
#ifndef VERSUS_OBJECT_REGISTRY_H
#define VERSUS_OBJECT_REGISTRY_H

#include "versus_core_text.h"

// A preference page; 0x2c bytes. The member names are guesses from the keys of the .int files.
struct FPreferencesInfo {
    FString Caption;
    FString ParentCaption;
    FString Class;
    FName Category;
    UBOOL Immediate;

    FPreferencesInfo(const FPreferencesInfo &Other);
    ~FPreferencesInfo();
};

// A class that a package registers; 0x3c bytes. The member names are guesses, as above.
struct FRegistryObjectInfo {
    FString Object;
    FString Class;
    FString MetaClass;
    FString Description;
    FString Autodetect;

    FRegistryObjectInfo(const FRegistryObjectInfo &Other);
    ~FRegistryObjectInfo();
};

// An array whose elements have destructors.
template <class T> class TInfoArray : public FArray {
public:
    T &operator()(INT Index) { return static_cast<T *>(Data)[Index]; }
    // Retail calls the copy for FPreferencesInfo, at 0x1f0b0.
    void Empty(INT Slack = 0);
};

template <class T> inline void *operator new(unsigned int, TInfoArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

extern TInfoArray<FPreferencesInfo> GObjPreferences;       // 0x10cc9eb0
extern TInfoArray<FRegistryObjectInfo> GObjDrivers;        // 0x10cc9ebc

// Fills the two lists, again when bForceRefresh is set.
void CacheDrivers(UBOOL bForceRefresh);

inline INT appStricmp(const TCHAR *A, const TCHAR *B)
{
    return _wcsicmp(A, B);
}

#endif
