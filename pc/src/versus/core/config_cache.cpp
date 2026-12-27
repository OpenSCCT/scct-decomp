// config_cache.cpp -- whole sections of the configuration cache

#include "config_cache_sections.h"
#include "array_free.h"

// FConfigCacheIni::GetSection: every value of a section as a list of texts, ended by an empty one
UBOOL FConfigCacheIni::GetSection(const TCHAR *Section, UBOOL bUnknown, TCHAR *Result, INT Size,
    const TCHAR *Filename)
{
    *Result = 0;
    FConfigFile *File = Find(Filename, 0);
    if (!File)
        return 0;
    FConfigSection *Values = File->Find(Section);
    if (!Values)
        return 0;
    TCHAR *End = Result;
    for (FConfigSection::TIterator It(*Values);
         It && End - Result + appStrlen(*It.Key()) + 1 < Size; ++It)
        End += appSprintf(End, L"%s=%s", *It.Key(), *It.Value()) + 1;
    *End = 0;
    return 1;
}

// FConfigCacheIni::GetSectionPrivate: a section's values; Force creates the section
FConfigSection *FConfigCacheIni::GetSectionPrivate(const TCHAR *Section, UBOOL bUnknown,
    UBOOL Force, UBOOL Const, const TCHAR *Filename)
{
    FConfigFile *File = Find(Filename, Force);
    if (!File)
        return 0;
    FConfigSection *Values = File->Find(Section);
    if (!Values && Force)
        Values = &File->Set(Section, FConfigSection());
    if (Values && (Force || !Const))
        File->Dirty = 1;
    return Values;
}

// FConfigCacheIni::SetString
void FConfigCacheIni::SetString(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key,
    const TCHAR *Value, const TCHAR *Filename)
{
    FConfigFile *File = Find(Filename, 1);
    FConfigSection *Values = File->Find(Section);
    if (!Values)
        Values = &File->Set(Section, FConfigSection());
    FString *Text = Values->Find(Key);
    if (!Text) {
        Values->Add(Key, Value);
        File->Dirty = 1;
    } else if (appStricmp(**Text, Value) != 0) {
        File->Dirty = appStrcmp(**Text, Value) != 0;
        *Text = Value;
    }
}

// FConfigCacheIni::EmptySection
void FConfigCacheIni::EmptySection(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Filename)
{
    FConfigFile *File = Find(Filename, 0);
    if (File) {
        FConfigSection *Values = File->Find(Section);
        if (Values && Values->Num() > 0) {
            Values->Empty();
            File->Dirty = 1;
        }
    }
}

// FConfigCacheIni::Init: the names of the system and user files
void FConfigCacheIni::Init(const TCHAR *InSystem, const TCHAR *InUser, UBOOL bUnknown)
{
    SystemIni = InSystem;
    UserIni = InUser;
}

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

// FConfigCacheIni's slot 15, between Init and Dump.
void FConfigCacheIni::Virtual15()
{
    Flush(1, 0);
}

// Scaffolding for the link, not part of the units.
inline void *operator new(unsigned int, void *Storage) { return Storage; }
inline FConfigCacheIni::FConfigCacheIni(const TCHAR *InSystem, const TCHAR *InUser)
    : SystemIni(InSystem), UserIni(InUser) {}
void Escape(void *);
void Driver_Sections(void *Storage, const TCHAR *Text)
{
    Escape(new (Storage) FConfigCacheIni(Text, Text));
}

void Driver_Files(void *Storage, const TCHAR *Text)
{
    Escape(new (Storage) FConfigCacheIni(Text, Text));
}

void Driver_ConfigFiles(FConfigFile *A, FConfigFile *B)
{
    A->~FConfigFile();
    B->~FConfigFile();
}
