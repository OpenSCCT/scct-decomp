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

inline FString::~FString()
{
    ArrayNum = 0;
    if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

template<class T> inline TArray<T>::~TArray() { Remove(0, ArrayNum); }

#include "../core/name_table.h"
#include "../core/file_manager.h"
#include "object.h"
#include "uclass.h"

template <class T> inline void *operator new(unsigned int, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

// The class at 0x10cca9c8; its name is a guess.
class UCommandlet : public UObject {
public:
    static UClass *StaticClass() { return &PrivateStaticClass; }

private:
    static UClass PrivateStaticClass;
};

#include "../core/preferences_info.h"
#include "registry_object_info.h"
#include "system_object.h"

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
