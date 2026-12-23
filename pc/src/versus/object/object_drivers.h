// object_drivers.h -- what the reader of the packages' .int files works with
//
// Its arrays and strings carry the destructors that retail's code shows.
#ifndef VERSUS_OBJECT_OBJECT_DRIVERS_H
#define VERSUS_OBJECT_OBJECT_DRIVERS_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/config_cache.h"
#include "../core/name.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_add.h"
#include "../core/array_remove.h"

extern "C" {
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) TCHAR *__cdecl wcsstr(const TCHAR *Text, const TCHAR *Find);
__declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
}

inline INT appStrlen(const TCHAR *Text) { return (INT)wcslen(Text); }
inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src) { return wcscpy(Dest, Src); }
inline TCHAR *appStrcat(TCHAR *Dest, const TCHAR *Src) { return wcscat(Dest, Src); }
inline TCHAR *appStrstr(const TCHAR *Text, const TCHAR *Find) { return wcsstr(Text, Find); }
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }

#define ARRAY_COUNT(Array) (sizeof(Array) / sizeof((Array)[0]))

// FAKEMATCH: the original is FArray::Add (0x44e0). This second name stands where the link calls it.
class FArrayCall : public FArray {
public:
    INT AddCall(INT Count, INT ElementSize);
};

// FAKEMATCH: the original is the destructor of FString, which the link expands here.
template<class T> inline void EmptyInline(TArray<T> &Array)
{
    for (INT i = 0; i < Array.ArrayNum; i++)
        (&Array(i))->~T();
    Array.ArrayNum = 0;
    if (Array.Data) {
        GMalloc->Free(Array.Data);
        Array.Data = 0;
        Array.ArrayMax = 0;
    }
}

template<class T> __forceinline TArray<T>::~TArray() { Remove(0, ArrayNum); }

#include "../core/name_table.h"
#include "../core/file_manager.h"
#include "object.h"

template <class T> inline void *operator new(unsigned int, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

class UClass : public UObject {
};
// The class at 0x10cca9c8; its name is a guess.
class UCommandlet : public UObject {
public:
    static UClass *StaticClass() { return &PrivateStaticClass; }

private:
    static UClass PrivateStaticClass;
};

#include "../core/preferences_info.h"
#include "registry_object_info.h"

inline FPreferencesInfo::FPreferencesInfo() : Category(NAME_None), Immediate(0) {}
inline FPreferencesInfo::FPreferencesInfo(const FPreferencesInfo &Other)
    : Caption(Other.Caption), ParentCaption(Other.ParentCaption), Class(Other.Class),
      Category(Other.Category), Immediate(Other.Immediate)
{
}
inline FPreferencesInfo::~FPreferencesInfo() {}
inline FRegistryObjectInfo::FRegistryObjectInfo() {}
inline FRegistryObjectInfo::FRegistryObjectInfo(const FRegistryObjectInfo &Other)
    : Object(Other.Object), Class(Other.Class), MetaClass(Other.MetaClass),
      Description(Other.Description), Autodetect(Other.Autodetect)
{
}
inline FRegistryObjectInfo::~FRegistryObjectInfo() {}

extern TArray<FPreferencesInfo> GObjPreferences;    // 0x10cc9eb0
extern TArray<FRegistryObjectInfo> GObjDrivers;     // 0x10cc9ebc

struct FPlatformInfo {
    BYTE unk_0[0x5c];
    TArray<FString> Paths;
};
extern FPlatformInfo *GPlatformInfo;

extern TCHAR GLanguage[];                           // 0x10c6f868
extern TCHAR GCachedLanguage[];                     // 0x10c925b8; the language last read

const TCHAR *appBaseDir();
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, TCHAR *Value, INT MaxLen);
INT ExtractNumberMarker_11960(TCHAR *Text);

UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FString &Value);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FName &Name);
UBOOL ParseUBOOL(const TCHAR *Stream, const TCHAR *Match, UBOOL &Value);

#endif
