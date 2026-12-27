// net_connection_types.h -- one end of a network game: the connection, its driver, its
// channels and the bunches they exchange
//
// Offsets come from the retail code at 0x10c760-0x10eef6. Class names are the engine's own
// registrations; member names follow the role the code gives each of them.
#ifndef VERSUS_NET_NET_CONNECTION_TYPES_H
#define VERSUS_NET_NET_CONNECTION_TYPES_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/integer_types.h"

#include "../core/app_memzero.h"
#include "../core/memory_allocator.h"
#include "../core/guid.h"
#include "../core/unknown.h"
#include "../core/exec.h"
#include "../core/name.h"
#include "../core/archive.h"
#include "../service/travel_globals.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_add_item.h"
#include "../core/array_remove.h"
#include "../core/array_clear.h"

enum { INDEX_NONE = -1 };

extern "C" __declspec(dllimport) TCHAR *__cdecl wcsstr(const TCHAR *S, const TCHAR *Find);
extern "C" __declspec(dllimport) int __cdecl rand(void);

inline void *operator new(unsigned int, void *Mem) { return Mem; }

double appSeconds();
INT appSprintf(TCHAR *Dest, const TCHAR *Format, ...);
BYTE appCeilLogTwo(DWORD Arg);

#include "../core/name_table.h"
#include "../core/output_device.h"
#include "../object/object.h"
#include "../engine/url.h"
#include "network_notify.h"
#include "bunch_destroy.h"
#include "net_driver.h"
#include "channels.h"
#include "../object/uclass.h"

class UFunction;


// The object that holds the default values of a class.
template <class T> inline T *GetDefault() { return (T *)&T::StaticClass()->Defaults(0); }

inline UObject *UObject::StaticConstructObject(UClass *InClass, UObject *InOuter, FName InName,
                                               DWORD SetFlags, UObject *Template,
                                               FOutputDevice *Error, UObject *SubobjectRoot)
{
    UObject *Result = StaticAllocateObject(InClass, InOuter, InName, SetFlags, Template, Error, 0,
                                           SubobjectRoot);
    if (Result)
        (*InClass->ClassConstructor)(Result);
    return Result;
}

// A hash map; retail builds and destroys these out of line.
template <class TK, class TV> class TMap {
public:
    TMap();
    ~TMap();

    BYTE unk_00[0x14];
};

// One package that both ends agreed on: 0x44 bytes.
struct FPackageInfo {
    FString  URL;
    UObject *Linker;
    UObject *Parent;                    // +0x10
    FGuid    Guid;
    INT      FileSize;                  // +0x24
    BYTE     unk_28[0x38 - 0x28];
    INT      LocalGeneration;           // +0x38
    INT      RemoteGeneration;
    DWORD    PackageFlags;              // +0x40
};

// The numbering of objects and names that both ends share: 0x70 bytes.
class UPackageMap : public UObject {
public:
    UPackageMap();
    virtual ~UPackageMap();

    TArray<FPackageInfo> List;          // +0x28
    TMap<UObject *, void *> ClassFieldIndices;      // +0x34
    TMap<UObject *, INT> LinkerMap;                 // +0x48
    TArray<INT>          NameIndices;               // +0x5c
    BYTE                 unk_68[0x70 - 0x68];
};

template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }


class AActor;

extern INT GMovementCount;               // name invented


#pragma pack(push, 4)

// Told when the player is taken elsewhere.
class ULANErrorHandler : public UObject {
public:
    void eventUnknown1411(BYTE A);      // name index 0x1411, not recovered
};

class APlayerController : public UObject {
public:
    void eventUnknown83f93(INT A);      // name index 0x83f93, not recovered
};

// The package map of a connection: 0x74 bytes.
class UPackageMapLevel : public UPackageMap {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UPackageMapLevel(UNetConnection *InConnection) : Connection(InConnection) {}
    void *operator new(unsigned int, UObject *InOuter, FName InName = NAME_None, DWORD Flags = 0)
    {
        return StaticAllocateObject(StaticClass(), InOuter, InName, Flags, 0, GError, 0, 0);
    }

    UNetConnection *Connection;         // +0x70
};

extern void **GMovementSources;         // name invented

#pragma pack(pop)

#endif // VERSUS_NET_CONNECTION_TYPES_H
