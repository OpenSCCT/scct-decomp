// versus_system_object.h -- USystem, the object that holds the engine core's settings
//
// The class is registered as Core.System with 0x84 bytes. Its string members are named by the
// settings of the same name; a member nothing identifies keeps its offset.
#ifndef VERSUS_SYSTEM_OBJECT_H
#define VERSUS_SYSTEM_OBJECT_H

#include "versus_build.h"
#include "versus_unreal_subsystem.h"
#include "versus_core_exec.h"

class FString {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
    ~FString();
#ifdef SYSTEM_OBJECT_COPIES           // only the console commands need these
    FString(const FString &Other);
#endif
};

template<class T> class TArray {
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;
    ~TArray();
};

class USystem : public USubsystem, public FExec {
public:
    virtual ~USystem();
    virtual UBOOL Exec(const TCHAR *Cmd, class FOutputDevice &Ar);

    INT unk_2c;
    INT PurgeCacheDays;
    FString SavePath;
    FString CachePath;
    FString CacheExt;
    INT unk_58;
    TArray<FString> Paths;
    INT unk_68;
    TArray<FString> unk_6c;
    INT unk_78[3];
};

#endif
