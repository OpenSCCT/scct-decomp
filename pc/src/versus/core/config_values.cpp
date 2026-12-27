// config_values.cpp -- typed values of the configuration cache, and whole files of it, read and
// written as text

#include "config_cache_sections.h"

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

// The link reads the functions below as context. Other sources record them.

DWORD appStrihash(const TCHAR *Text);

// TMapBase<FString, FConfigSection>::Find
template <> __declspec(noinline)
FConfigSection *TMapBase<FString, FConfigSection>::Find(const FString &Key)
{
    for (INT i = Hash[appStrihash(*Key) & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext) {
        if (!_wcsicmp(*Pairs(i).Key, *Key))
            return &Pairs(i).Value;
    }
    return 0;
}

// TMapBase<FString, FString>::Find
template <> __declspec(noinline)
FString *TMapBase<FString, FString>::Find(const FString &Key)
{
    for (INT i = Hash[appStrihash(*Key) & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext) {
        if (!_wcsicmp(*Pairs(i).Key, *Key))
            return &Pairs(i).Value;
    }
    return 0;
}

extern "C" __declspec(dllimport) double __cdecl atof(const char *Text);
inline INT appAtoi(const TCHAR *Text) { return _wtoi(Text); }
ANSICHAR *appToAnsi(const TCHAR *Text, ANSICHAR *Buffer);
inline FLOAT appAtof(const TCHAR *Text) { return (FLOAT)atof(appToAnsi(Text, 0)); }

// FConfigCacheIni::GetInt
UBOOL FConfigCacheIni::GetInt(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key, INT &Value,
    const TCHAR *Filename)
{
    const TCHAR *Text = GetStr(Section, bUnknown, Key, Filename);
    if (Text) {
        Value = appAtoi(Text);
        return 1;
    }
    return 0;
}

// FConfigCacheIni::GetFloat
UBOOL FConfigCacheIni::GetFloat(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key,
    FLOAT &Value, const TCHAR *Filename)
{
    const TCHAR *Text = GetStr(Section, bUnknown, Key, Filename);
    if (Text) {
        Value = appAtof(Text);
        return 1;
    }
    return 0;
}

// FConfigCacheIni::GetBool
UBOOL FConfigCacheIni::GetBool(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key,
    UBOOL &Value, const TCHAR *Filename)
{
    const TCHAR *Text = GetStr(Section, bUnknown, Key, Filename);
    if (Text) {
        if (!appStricmp(Text, L"True"))
            Value = 1;
        else
            Value = appAtoi(Text) == 1;
        return 1;
    }
    return 0;
}

// FConfigCacheIni::SetInt
void FConfigCacheIni::SetInt(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key, INT Value,
    const TCHAR *Filename)
{
    TCHAR Text[30];
    appSprintf(Text, L"%i", Value);
    SetString(Section, bUnknown, Key, Text, Filename);
}

// FConfigCacheIni::SetFloat
void FConfigCacheIni::SetFloat(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key,
    FLOAT Value, const TCHAR *Filename)
{
    TCHAR Text[30];
    appSprintf(Text, L"%f", Value);
    SetString(Section, bUnknown, Key, Text, Filename);
}

// FConfigCacheIni::SetBool
void FConfigCacheIni::SetBool(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key, UBOOL Value,
    const TCHAR *Filename)
{
    SetString(Section, bUnknown, Key, Value ? L"True" : L"False", Filename);
}

// FConfigCacheIni::ReadText: replaces a file's values with those of a text
void FConfigCacheIni::ReadText(const TCHAR *Filename, UBOOL CreateIfNotFound, FString &Text)
{
    Find(Filename, CreateIfNotFound)->ProcessInputFileContents(Text);
}

// FConfigCacheIni::WriteText: writes a file's values to a text
void FConfigCacheIni::WriteText(const TCHAR *Filename, UBOOL CreateIfNotFound, FString &Text)
{
    Find(Filename, CreateIfNotFound)->WriteToText(Text);
}

// Scaffolding for the link, not part of the units.
inline void *operator new(unsigned int, void *Storage) { return Storage; }
inline FConfigCacheIni::FConfigCacheIni(const TCHAR *InSystem, const TCHAR *InUser)
    : SystemIni(InSystem), UserIni(InUser) {}
void Escape(void *);
void Driver_Text(void *Storage, const TCHAR *Text)
{
    Escape(new (Storage) FConfigCacheIni(Text, Text));
}
