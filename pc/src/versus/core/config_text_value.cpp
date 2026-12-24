// config_text_value.cpp -- reading the text of one key from the configuration cache

#include "config_maps.h"

// The second argument is not read; its meaning is not known.
class FConfigCacheIni : public FConfigCache, public FConfigFileMap {
public:
    FConfigFile *Find(const TCHAR *InFilename, UBOOL CreateIfNotFound);
    const TCHAR *GetStr(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key,
        const TCHAR *Filename);
};

// FConfigCacheIni::GetStr
const TCHAR *FConfigCacheIni::GetStr(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key,
    const TCHAR *Filename)
{
    FConfigFile *File = Find(Filename, 0);
    if (!File)
        return 0;
    FConfigSection *Values = File->Find(Section);
    if (!Values)
        return 0;
    FString *Value = Values->Find(Key);
    if (!Value)
        return 0;
    return **Value;
}

// They are units of their own.

// The link reads the functions below as context. Other sources record them.

// TMapBase<FString, FConfigSection>::Find
template <> __declspec(noinline)
FConfigSection *TMapBase<FString, FConfigSection>::Find(const FString &Key)
{
    for (INT i = Hash[GetTypeHash(Key) & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext) {
        if (!_wcsicmp(*Pairs(i).Key, *Key))
            return &Pairs(i).Value;
    }
    return 0;
}

// TMapBase<FString, FString>::Find
template <> __declspec(noinline)
FString *TMapBase<FString, FString>::Find(const FString &Key)
{
    for (INT i = Hash[GetTypeHash(Key) & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext) {
        if (!_wcsicmp(*Pairs(i).Key, *Key))
            return &Pairs(i).Value;
    }
    return 0;
}
