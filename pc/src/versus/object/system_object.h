// system_object.h -- USystem, the object that holds the engine core's settings
//
// The class is registered as Core.System with 0x84 bytes. Its string members are named by the
// settings of the same name; a member nothing identifies keeps its offset.
#ifndef VERSUS_OBJECT_SYSTEM_OBJECT_H
#define VERSUS_OBJECT_SYSTEM_OBJECT_H

#include "../build.h"
#include "subsystem_includes.h"
#include "../core/exec.h"
#include "../core/containers.h"
#include "../core/string_no_init.h"

class USystem : public USubsystem, public FExec {
public:
    virtual ~USystem();
    virtual UBOOL Exec(const TCHAR *Cmd, class FOutputDevice &Ar);

    INT unk_2c;
    INT PurgeCacheDays;
    FStringNoInit SavePath;
    FStringNoInit CachePath;
    FStringNoInit CacheExt;
    INT unk_58;
    TArrayNoInit<FString> Paths;
    INT unk_68;
    TArrayNoInit<FString> unk_6c;
    INT unk_78[3];
};

#endif
