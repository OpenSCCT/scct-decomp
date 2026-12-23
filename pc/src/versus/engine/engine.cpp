// Work item 0341: Versus RVA 0x96830, UEngine::InitAudio (UE2 UnEngine.cpp).
// LTCG object: `this` arrives in EBX. Loads the configured audio subsystem
// class unless sound is disabled, constructs it and drops it if Init fails.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../core/core_globals.h"
#include "../core/output_device.h"
#include "../object/stock_class_objects.h"
#include "../object/object.h"

class FOutputDevice;
class UClass;

class UClass : public UObject
{
public:
    BYTE unk_28[0x104 - 0x28];
    void (*ClassConstructor)(void *); // 0x104
};

class UAudioSubsystem : public UObject
{
public:
    virtual void GetVoiceChatVolume();
    virtual UBOOL Init(); // 0x5c
};

extern UObject *GTransientPackage;  // inlined UObject::GetTransientPackage()

extern UClass UClass_PrivateStaticClass; // UClass::StaticClass()
// Retail 0x1afe0: SCCT's object loader (neutral parameter names).
// Retail 0x1b390: SCCT's class loader. A /GL unit; this stand-in only gives
// the link the same register convention (Extra1 in EDX, Extra2 in ECX).
#pragma auto_inline(off)
UClass *UObject::StaticLoadClass(UClass *BaseClass, UObject *InOuter, FName PackageName, FName GroupName,
                                  FName ObjectName, const TCHAR *Filename, DWORD LoadFlags, UPackageMap *Sandbox)
{
    try
    {
        return (UClass *)StaticLoadObject(&UClass_PrivateStaticClass, InOuter, PackageName, GroupName, ObjectName,
                                          Filename, LoadFlags | 8, Sandbox);
    }
    catch (...)
    {
        return 0;
    }
}
#pragma auto_inline(on)
// Retail 0x1d380.
UObject *StaticConstructObject(UClass *Class, UObject *InOuter, FName Name, DWORD SetFlags,
                               UObject *Template, FOutputDevice *Error, UObject *SubobjectRoot,
                               UObject *InstanceGraph);

inline const TCHAR *appCmdLine() { return GCmdLine; }
const TCHAR *appStrfind(const TCHAR *Str, const TCHAR *Find);

// UE2 ParseParam (retail 0x121c0: Stream in EDI, Param in ESI). Defined here
// so the link gives it the retail register convention.
#pragma auto_inline(off)
UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param)
{
    const TCHAR *Start = Stream;
    if (*Stream)
    {
        while ((Start = appStrfind(Start + 1, Param)) != 0)
        {
            if (Start > Stream && (Start[-1] == '-' || Start[-1] == '/'))
                return 1;
        }
    }
    return 0;
}
#pragma auto_inline(on)

template <class T> inline T *ConstructObject(UClass *Class, UObject *Outer, FName Name = NAME_None, DWORD SetFlags = 0)
{
    T *Result = (T *)StaticConstructObject(Class, Outer, Name, SetFlags, 0, GError, 0, 0);
    if (Result)
        Class->ClassConstructor(Result);
    return Result;
}

class UEngine : public UObject
{
public:
    BYTE unk_28[0x34 - 0x28];
    UAudioSubsystem *Audio;   // 0x34
    unsigned char unk_38[0x6c];
    DWORD UseSound : 1;       // 0xa4
    void InitAudio();
};

// 0x96830
void UEngine::InitAudio()
{
    if (UseSound && GIsClient && !ParseParam(appCmdLine(), L"nosound"))
    {
        UClass *AudioClass = StaticLoadClass(&UAudioSubsystem_PrivateStaticClass, 0, NAME_UNIAudio, NAME_None, NAME_UNIAudioSubsystem, 0, 1, 0);
        Audio = ConstructObject<UAudioSubsystem>(AudioClass, GTransientPackage);
        if (!Audio->Init())
        {
            delete Audio;
            Audio = 0;
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_96830(UEngine *E) { Escape(&GIsClient); Escape(&GTransientPackage); Escape(&GError); E->InitAudio(); }
