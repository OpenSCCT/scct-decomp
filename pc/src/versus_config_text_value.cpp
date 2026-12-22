// versus_config_text_value.cpp -- reading the text of one key from the configuration cache
#include "versus_config_maps.h"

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
