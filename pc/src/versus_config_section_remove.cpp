// versus_config_section_remove.cpp -- removes every entry of a configuration section with one key

#include "versus_string_pair_map.h"

inline INT appStricmp(const TCHAR *A, const TCHAR *B)
{
    return _wcsicmp(A, B);
}

// TMultiMap<FString, FString>::Remove

INT TStringMap::Remove(const TCHAR *InKey)
{
    INT Count = 0;
    for (INT i = Pairs.Num() - 1; i >= 0; i--)
        if (appStricmp(*Pair(i).Key, InKey) == 0) {
            RemovePairs(i, 1);
            Count++;
        }
    if (Count)
        Relax();
    return Count;
}

// Scaffolding for the link, not part of the unit.
void Driver_SectionRemove(TStringMap *Maps, const TCHAR *Key)
{
    Maps[0].Remove(Key);
    Maps[1].Remove(Key + 1);
}
