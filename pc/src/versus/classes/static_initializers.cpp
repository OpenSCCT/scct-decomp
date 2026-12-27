// static_initializers.cpp -- the arrays UObject keeps about all objects, constructed at startup
//
// The C runtime reaches the initializer of each array through its table. An
// initializer constructs one array and registers the array's destructor. The names of the arrays
// are those the recorded functions that use them declare.
#include "../core/name.h"
#include "../engine/stats_arrays.h"

class ULinkerLoad;

#include "../core/preferences_info.h"
#include "../object/registry_object_info.h"
#include "../object/object.h"

TArray<UObject *>           UObject::GObjLoaded;
TArray<UObject *>           UObject::GObjObjects;
TArray<INT>                 UObject::GObjAvailable;
TArray<ULinkerLoad *>       UObject::GObjLoaders;
TArray<UObject *>           UObject::GObjRoot;
TArray<FPreferencesInfo>    GObjPreferences;
TArray<FRegistryObjectInfo> GObjDrivers;
TArray<UObject *>           UObject::GObjRegistrants;
