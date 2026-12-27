// uobject_reload_config.cpp -- putting a class's default configuration back

#include "object_iterator.h"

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
    if (GConfigStore->GetSection(Class->GetPathName(), 0, Buffer, 32000, DefaultConfigFile)) {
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

// The constructor follows the unit object-iterator-constructor; noinline stands for the callers
// this link does not have.

// The link reads the functions below as context. Other sources record them.

// FObjectIterator::FObjectIterator
__declspec(noinline) FObjectIterator::FObjectIterator()
    : Objects(&UObject::GObjObjects), Index(-1)
{
    ++*this;
}

// FObjectIterator::~FObjectIterator
// FAKEMATCH: the original destructor is empty (0x4a550). This stand-in keeps the call, `this` on
// the stack, and the caller's store of Index.
void IteratorDestroyed(INT);
__declspec(noinline) __stdcall FObjectIterator::~FObjectIterator()
{
    IteratorDestroyed(0);
    IteratorDestroyed(Index);
}
