// versus_config_cache_text.cpp -- a file of the configuration cache read from and written to a text
#include "versus_config_cache_sections.h"

// The slots are named from what they do; the vtable is the one of the recorded cache class.

// FConfigCacheIni slot 19: replaces a file's values with those of a text
void FConfigCacheIni::ReadText(const TCHAR *Filename, UBOOL CreateIfNotFound, FString &Text)
{
    Find(Filename, CreateIfNotFound)->ProcessInputFileContents(Text);
}

// FConfigCacheIni slot 20: writes a file's values to a text
void FConfigCacheIni::WriteText(const TCHAR *Filename, UBOOL CreateIfNotFound, FString &Text)
{
    Find(Filename, CreateIfNotFound)->WriteToText(Text);
}

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Storage) { return Storage; }
inline FConfigCacheIni::FConfigCacheIni(const TCHAR *InSystem, const TCHAR *InUser)
    : SystemIni(InSystem), UserIni(InUser) {}
void Escape(void *);
void Driver_Text(void *Storage, const TCHAR *Text)
{
    Escape(new (Storage) FConfigCacheIni(Text, Text));
}
