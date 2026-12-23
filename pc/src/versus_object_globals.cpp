// versus_object_globals.cpp -- the arrays UObject keeps about all objects, constructed at startup
//
// The C runtime reaches the initializer of each array through its table at RVA 0x334770. An
// initializer constructs one array and registers the array's destructor. The names of the arrays
// are those the recorded functions that use them declare.
#include "versus_core_names.h"
#include "versus_stats_arrays.h"

class ULinkerLoad;

#include "versus_core_preferences_info.h"
#include "versus_core_registry_object_info.h"

class UObject {
public:
    static TArray<UObject *>     GObjLoaded;            // RVA 0x3c9e74
    static TArray<UObject *>     GObjObjects;           // RVA 0x3c9e80
    static TArray<ULinkerLoad *> GObjLoaders;           // RVA 0x3c9e98
    static TArray<UObject *>     GObjRoot;              // RVA 0x3c9ea4
    static TArray<UObject *>     GObjRegistrants;       // RVA 0x3c9ec8
};

TArray<UObject *>           UObject::GObjLoaded;
TArray<UObject *>           UObject::GObjObjects;
TArray<ULinkerLoad *>       UObject::GObjLoaders;
TArray<UObject *>           UObject::GObjRoot;
TArray<FPreferencesInfo>    GObjPreferences;            // RVA 0x3c9eb0
TArray<FRegistryObjectInfo> GObjDrivers;                // RVA 0x3c9ebc
TArray<UObject *>           UObject::GObjRegistrants;
