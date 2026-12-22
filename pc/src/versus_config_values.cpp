// versus_config_values.cpp -- typed values of the configuration cache, read and written as text
#include "versus_core_misc.h"
#include "versus_config_maps.h"

typedef float FLOAT;
extern "C" __declspec(dllimport) double __cdecl atof(const char *Text);
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }
inline INT appAtoi(const TCHAR *Text) { return _wtoi(Text); }
ANSICHAR *appToAnsi(const TCHAR *Text, ANSICHAR *Buffer);
inline FLOAT appAtof(const TCHAR *Text) { return (FLOAT)atof(appToAnsi(Text, 0)); }

// Literals that retail keeps in writable data.
extern const TCHAR IntegerFormatText[];     // "%i"
extern const TCHAR FloatFormatText[];       // "%f"

// The second argument of every member is not read here; its meaning is not known.
class FConfigCacheBase {
public:
    virtual UBOOL GetBool(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key, UBOOL &Value,
        const TCHAR *Filename) = 0;
    virtual UBOOL GetInt(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key, INT &Value,
        const TCHAR *Filename) = 0;
    virtual UBOOL GetFloat(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key, FLOAT &Value,
        const TCHAR *Filename) = 0;
    virtual const TCHAR *GetStr(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key,
        const TCHAR *Filename) = 0;
    virtual void VirtualSlot4() = 0;
    virtual void VirtualSlot5() = 0;
    virtual void VirtualSlot6() = 0;
    virtual void SetBool(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key, UBOOL Value,
        const TCHAR *Filename) = 0;
    virtual void SetInt(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key, INT Value,
        const TCHAR *Filename) = 0;
    virtual void SetFloat(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key, FLOAT Value,
        const TCHAR *Filename) = 0;
    virtual void SetString(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key,
        const TCHAR *Value, const TCHAR *Filename) = 0;
};

class FConfigCacheIni : public FConfigCacheBase, public FConfigFileMap {
public:
    UBOOL GetBool(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key, UBOOL &Value,
        const TCHAR *Filename);
    UBOOL GetInt(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key, INT &Value,
        const TCHAR *Filename);
    UBOOL GetFloat(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key, FLOAT &Value,
        const TCHAR *Filename);
    const TCHAR *GetStr(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key,
        const TCHAR *Filename);
    void SetBool(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key, UBOOL Value,
        const TCHAR *Filename);
    void SetInt(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key, INT Value,
        const TCHAR *Filename);
    void SetFloat(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key, FLOAT Value,
        const TCHAR *Filename);
};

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
    appSprintf(Text, IntegerFormatText, Value);
    SetString(Section, bUnknown, Key, Text, Filename);
}

// FConfigCacheIni::SetFloat
void FConfigCacheIni::SetFloat(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key,
    FLOAT Value, const TCHAR *Filename)
{
    TCHAR Text[30];
    appSprintf(Text, FloatFormatText, Value);
    SetString(Section, bUnknown, Key, Text, Filename);
}

// FConfigCacheIni::SetBool
void FConfigCacheIni::SetBool(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key, UBOOL Value,
    const TCHAR *Filename)
{
    SetString(Section, bUnknown, Key, Value ? L"True" : L"False", Filename);
}
