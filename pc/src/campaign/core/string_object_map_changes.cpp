// string_object_map_changes.cpp -- what saving a package needs of the map from texts to objects
#include "config_maps.h"

// Set (0x3dd140)
template UObject *&TMap<FString, UObject *>::Set(const FString &InKey, UObject *const &InValue);
// The pair (0x3dc1e0)
template struct TMapBase<FString, UObject *>::TPair;
