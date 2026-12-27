// config_file_maps.cpp -- the hash maps from section and key names to configuration values

#include "config_maps.h"

// TMapBase<FString, FConfigSection>::Set
template FConfigSection &TMapBase<FString, FConfigSection>::Set(const TCHAR *InKey,
    const FConfigSection &InValue);

// TMapBase<FString, FConfigFile>::Dump
template void FConfigFileMap::Dump(FOutputDevice &Out);

// TMapBase<FString, FString>::Rehash
template void FStringMap::Rehash();
// TMapBase<FString, FConfigSection>::Rehash
template void TMapBase<FString, FConfigSection>::Rehash();
// TMapBase<FString, FConfigFile>::Rehash
template void FConfigFileMap::Rehash();

// Scaffolding for the link, not part of the units.
void Driver_Set(FConfigFile *File, const TCHAR *Key, const FConfigSection &Value)
{
    File->Set(Key, Value);
    File[1].Set(Key + 1, Value);
}

void Driver_Dump(FConfigFileMap *Map, FOutputDevice &Out)
{
    Map->Dump(Out);
    Map[1].Dump(Out);
}

void Driver_Rehash(FStringMap *A, FConfigFile *B, FConfigFileMap *C)
{
    A->Rehash();
    B->Rehash();
    C->Rehash();
}
