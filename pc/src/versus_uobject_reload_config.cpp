// versus_uobject_reload_config.cpp -- putting a class's default configuration back
#include "versus_object_iterator.h"

// The configuration files, with the calls that read and write whole sections.
class FConfigStore {
public:
    virtual void Virtual0() = 0;
    virtual void Virtual1() = 0;
    virtual void Virtual2() = 0;
    virtual void Virtual3() = 0;
    virtual UBOOL GetSection(const TCHAR *Section, INT unk_1, TCHAR *Result, INT Size,
        const TCHAR *Filename) = 0;
    virtual void Virtual5() = 0;
    virtual void Virtual6() = 0;
    virtual void Virtual7() = 0;
    virtual void Virtual8() = 0;
    virtual void Virtual9() = 0;
    virtual void SetString(const TCHAR *Section, INT unk_1, const TCHAR *Key, const TCHAR *Value,
        const TCHAR *Filename) = 0;
};
extern FConfigStore *GConfigStore;

// The registered name that stands for the system's configuration file.
const INT NAME_System = 0x256;

// Retail keeps these texts in writable data, apart from the pooled literals.
TCHAR DefaultConfigFile[] = L"Default.ini";
TCHAR KeyValueSeparator[] = L"=";

inline UBOOL IsChildOf(UClass *Class, UClass *Base)
{
    for (; Class; Class = Class->GetSuperClass())
        if (Class == Base)
            return 1;
    return 0;
}

// ResetConfig: only for classes kept in the system's configuration file. Copies the class's section
// of Default.ini over the current one, then reloads the class's defaults and its live objects.
// The function's name is invented from that role.
__declspec(noinline) void ResetConfig(UClass *Class)
{
    if (Class->ClassConfigName.Index != NAME_System)
        return;

    TCHAR Buffer[32000];
    // FAKEMATCH: an ordinary GetPathName() call. Passing the null text through a variable keeps
    // the link from inlining this call, which retail does not inline either.
    TCHAR *NoText = 0;
    if (GConfigStore->GetSection(Class->GetPathName(0, NoText), 0, Buffer, 32000, DefaultConfigFile)) {
        TCHAR *Next;
        for (TCHAR *Key = Buffer; *Key; Key = Next) {
            Next = Key + wcslen(Key) + 1;
            TCHAR *Value = wcsstr(Key, KeyValueSeparator);
            if (Value) {
                *Value++ = 0;
                GConfigStore->SetString(Class->GetPathName(), 0, Key, Value,
                    *Class->ClassConfigName);
            }
        }
    }

    TObjectIterator<UClass> ItClass;
    for (; ItClass; ++ItClass)
        if (IsChildOf(*ItClass, Class))
            ((UObject *)&ItClass->Defaults(0))->LoadConfig(1);
    FObjectIterator It;
    for (; It; ++It)
        if (It->IsA(Class)) {
            It->LoadConfig(1);
            It->PostEditChange();
        }
}

// Scaffolding for the link, not part of the unit.
void Driver_ResetConfig(UClass *Class)
{
    ResetConfig(Class);
    ResetConfig(Class + 1);
}
