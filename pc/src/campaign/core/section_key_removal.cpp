// section_key_removal.cpp -- a key that leaves a section of a file of settings
#include "config_maps.h"

// TMapBase<FString, FString>::Rehash is a function of its own here (0x22b80).
template<> void TMapBase<FString, FString>::Rehash();

// Remove (0x3debe0)
template INT TMapBase<FString, FString>::Remove(const FString &InKey);
