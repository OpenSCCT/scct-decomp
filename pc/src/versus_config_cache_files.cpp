// versus_config_cache_files.cpp -- whole files of the configuration cache
#include "versus_config_cache_sections.h"

// FConfigCacheIni::UnloadFile
void FConfigCacheIni::UnloadFile(const TCHAR *Filename)
{
    FConfigFile *File = Find(Filename, 1);
    if (File)
        Remove(Filename);
}

// FConfigCacheIni::Detach
void FConfigCacheIni::Detach(const TCHAR *Filename)
{
    FConfigFile *File = Find(Filename, 1);
    if (File)
        File->NoSave = 1;
}

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Storage) { return Storage; }
inline FConfigCacheIni::FConfigCacheIni(const TCHAR *InSystem, const TCHAR *InUser)
    : SystemIni(InSystem), UserIni(InUser) {}
void Escape(void *);
void Driver_Files(void *Storage, const TCHAR *Text)
{
    Escape(new (Storage) FConfigCacheIni(Text, Text));
}
