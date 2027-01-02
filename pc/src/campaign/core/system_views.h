// system_views.h -- USystem with its own functions, and the classes of its settings as the file of USystem saw them
#ifndef CAMPAIGN_CORE_SYSTEM_VIEWS_H
#define CAMPAIGN_CORE_SYSTEM_VIEWS_H

#include "containers.h"
#include "../object/class.h"
#include "../object/object.h"
#include "../object/property.h"

// VIEW: UProperty whose empty constructor is a call (0x3e9f70), to be joined with object/property.h
class USettingProperty : public UField {
public:
    USettingProperty();
    USettingProperty(ECppProperty, INT InOffset, const TCHAR *InCategory, DWORD InFlags, const TCHAR *Text5 = 0);
    virtual ~USettingProperty();

    BYTE unk_34[0x54 - 0x34];       // the members of UProperty
};

// VIEW: UStrProperty, to be joined with object/property.h
class UStrSettingProperty : public USettingProperty {
public:
    UStrSettingProperty() {}
    UStrSettingProperty(ECppProperty, INT InOffset, const TCHAR *InCategory, DWORD InFlags)
        : USettingProperty(EC_CppProperty, InOffset, InCategory, InFlags) {}

    DECLARE_LAZY_CLASS_IN(UStrSettingProperty, L"Core")
};

// VIEW: UNameProperty, to be joined with object/property.h
class UNameSettingProperty : public USettingProperty {
public:
    UNameSettingProperty() {}

    DECLARE_LAZY_CLASS_IN(UNameSettingProperty, L"Core")
};

// VIEW: UArrayProperty with the constructor for a member of a class, to be joined with object/property.h
class UArraySettingProperty : public USettingProperty {
public:
    UArraySettingProperty(ECppProperty, INT InOffset, const TCHAR *InCategory, DWORD InFlags)
        : USettingProperty(EC_CppProperty, InOffset, InCategory, InFlags) {}

    USettingProperty *Inner;        // the property of one element

    DECLARE_LAZY_CLASS_IN(UArraySettingProperty, L"Core")
};

// An object that executes console commands.
class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar) = 0;
};

// VIEW: USubsystem with its destructor, to be joined with object/subsystem.h
class USubsystem : public UObject, public FExec {
public:
    USubsystem() {}
    virtual ~USubsystem() { ConditionalDestroy(); }
    virtual void Tick(FLOAT DeltaTime);
};

// VIEW: USystem with its own functions, to be joined with object/system_object.h
class USystem : public USubsystem {
public:
    USystem() : unk_2c(1) {}
    virtual ~USystem() { ConditionalDestroy(); }
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
    void StaticConstructor();

    INT unk_2c;
    INT PurgeCacheDays;             // 0x30
    FStringNoInit SavePath;         // 0x34, a folder in the folder of each profile
    FStringNoInit CachePath;        // 0x40
    FStringNoInit CacheExt;         // 0x4c
    FStringNoInit ProfilePath;      // 0x58
    FStringNoInit unk_64;
    TArrayNoInit<FString> Paths;    // 0x70
    TArrayNoInit<FName> Suppress;   // 0x7c
    INT unk_88;

    DECLARE_LAZY_CLASS_IN(USystem, L"Core")
};

#endif // CAMPAIGN_CORE_SYSTEM_VIEWS_H
