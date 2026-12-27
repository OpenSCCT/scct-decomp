// system_object.h -- USystem, the object that holds the settings of the engine core
//
// The class is registered as Core.System with 0x84 bytes. Its settings have the names under which
// USystem::StaticConstructor registers them (object/property_registrars.cpp).
#ifndef VERSUS_OBJECT_SYSTEM_OBJECT_H
#define VERSUS_OBJECT_SYSTEM_OBJECT_H

#include "../build.h"
#include "subsystem.h"
#include "../core/exec.h"
#include "../core/containers.h"
#include "../core/string_no_init.h"

class USystem : public USubsystem, public FExec {
public:
    USystem();
    void *operator new(unsigned int Size, UObject *Outer, FName Name, DWORD Flags);

    virtual ~USystem();
    virtual UBOOL Exec(const TCHAR *Cmd, class FOutputDevice &Ar);
    void StaticConstructor();

    INT unk_2c;
    INT PurgeCacheDays;             // 0x30
    FStringNoInit SavePath;
    FStringNoInit CachePath;        // 0x40
    FStringNoInit CacheExt;
    UBOOL useAlternateTimer;        // 0x58
    TArrayNoInit<FString> Paths;
    INT Platform;                   // 0x68: the platform whose packages the program uses
    TArrayNoInit<FString> SpecificPackage;      // the packages that differ from platform to platform
    INT CurrentPlatform;            // 0x78: starts as Platform; the name is invented
    INT unk_7c;
    INT PackagePlatform;            // 0x80: 1 PlayStation 2, 2 Xbox, 3 PC, -1 none; the name is invented

    static UClass PrivateStaticClass;
};

extern USystem *GSys;               // 0x10c946cc

#endif
