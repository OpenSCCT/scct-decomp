// object_cache_users.cpp -- ordinary callers for the destructors CacheDrivers unwinds
//
// Compiled without link-time code generation, as other retail objects that destroy strings and
// arrays are, so the destructors keep their ordinary convention.
#include "../core/containers.h"

// Scaffolding for the link, not part of any unit.
void DestroyTexts(FArray *Array, TArray<unsigned short> *Characters, TArray<FString> *Texts,
                  FString *Text)
{
    Array->~FArray();
    Characters->~TArray();
    Texts->~TArray();
    Text->~FString();
}
void (*GObjectCacheDestroyTexts)(FArray *, TArray<unsigned short> *, TArray<FString> *,
                                 FString *) = &DestroyTexts;
