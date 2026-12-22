// versus_object_globals.cpp -- the arrays UObject keeps about all objects, constructed at startup
//
// The C runtime reaches the initializer of each array through its table at RVA 0x334770. An
// initializer constructs one array and registers the array's destructor. The names of the arrays
// are those the recorded functions that use them declare.
#include "versus_static_mesh_arrays.h"

class ULinkerLoad;

// Three strings and two words describe one page of preferences.
struct FPreferencesInfo {
    BYTE unk_0[0x2c];
    ~FPreferencesInfo();                                // RVA 0x6200
};

// Five strings describe one class that a package registers.
struct FRegistryObjectInfo {
    BYTE unk_0[0x3c];
    ~FRegistryObjectInfo();                             // RVA 0x1f720
};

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
