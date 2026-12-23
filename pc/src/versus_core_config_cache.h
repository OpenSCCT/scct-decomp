// versus_core_config_cache.h -- FConfigCache, the settings read from the .ini files
#ifndef VERSUS_CORE_CONFIG_CACHE_H
#define VERSUS_CORE_CONFIG_CACHE_H

#include "versus_build.h"
#include "unreal_types.h"

class FConfigSection;
class FOutputDevice;
class FString;

// The virtual functions are in the order of the table of FConfigCacheIni at 0x10c0d2a0. A Filename
// of 0 stands for the system file. No caller shows what the second parameter of most of them means.
class FConfigCache {
public:
    virtual UBOOL GetBool(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key, UBOOL &Value,
        const TCHAR *Filename = 0) = 0;
    virtual UBOOL GetInt(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key, INT &Value,
        const TCHAR *Filename = 0) = 0;
    virtual UBOOL GetFloat(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key, FLOAT &Value,
        const TCHAR *Filename = 0) = 0;
    virtual const TCHAR *GetStr(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key,
        const TCHAR *Filename = 0) = 0;
    virtual UBOOL GetSection(const TCHAR *Section, UBOOL bUnknown, TCHAR *Result, INT Size,
        const TCHAR *Filename = 0) = 0;
    virtual FConfigSection *GetSectionPrivate(const TCHAR *Section, UBOOL bUnknown, UBOOL Force,
        UBOOL Const, const TCHAR *Filename = 0) = 0;
    virtual void EmptySection(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Filename = 0) = 0;
    virtual void SetBool(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key, UBOOL Value,
        const TCHAR *Filename = 0) = 0;
    virtual void SetInt(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key, INT Value,
        const TCHAR *Filename = 0) = 0;
    virtual void SetFloat(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key, FLOAT Value,
        const TCHAR *Filename = 0) = 0;
    virtual void SetString(const TCHAR *Section, UBOOL bUnknown, const TCHAR *Key,
        const TCHAR *Value, const TCHAR *Filename = 0) = 0;
    virtual void Flush(UBOOL Read, const TCHAR *Filename = 0) = 0;
    virtual void UnloadFile(const TCHAR *Filename) = 0;
    virtual void Detach(const TCHAR *Filename) = 0;
    virtual void Init(const TCHAR *InSystem, const TCHAR *InUser, UBOOL bUnknown) = 0;
    virtual void Exit() = 0;                    // writes every file: Flush(1, 0)
    virtual void Dump(FOutputDevice &Ar) = 0;
    virtual void FindKeyFiles(ANSICHAR *Section, ANSICHAR *Key, ANSICHAR *Result) = 0;
    virtual void FindNextKey(ANSICHAR *Section, ANSICHAR *Command, ANSICHAR *Result) = 0;
    virtual void ReadText(const TCHAR *Filename, UBOOL CreateIfNotFound, FString &Text) = 0;
    virtual void WriteText(const TCHAR *Filename, UBOOL CreateIfNotFound, FString &Text) = 0;
    virtual ~FConfigCache() {}
};

extern FConfigCache *GConfig;

#endif // VERSUS_CORE_CONFIG_CACHE_H
