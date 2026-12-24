// config_cache.h -- FConfigCache, the settings read from the .ini files
//
// The virtual functions are in the order of the table of FConfigCacheIni at 0x110bbe48. A Filename
// of 0 stands for the system file. Method names come from the guard texts of the shipped Versus
// editor.
#ifndef CAMPAIGN_CORE_CONFIG_CACHE_H
#define CAMPAIGN_CORE_CONFIG_CACHE_H

#include "containers.h"

class FConfigSection;
class FOutputDevice;

class FConfigCache {
public:
    virtual UBOOL GetBool(const TCHAR *Section, const TCHAR *Key, UBOOL &Value,
                          const TCHAR *Filename = 0) = 0;
    virtual UBOOL GetInt(const TCHAR *Section, const TCHAR *Key, INT &Value,
                         const TCHAR *Filename = 0) = 0;
    virtual UBOOL GetFloat(const TCHAR *Section, const TCHAR *Key, FLOAT &Value,
                           const TCHAR *Filename = 0) = 0;
    // The compiler lists overloads in reverse: the FString form (slot 3) is declared last.
    virtual UBOOL GetString(const TCHAR *Section, const TCHAR *Key, TCHAR *Value, INT Size,
                            const TCHAR *Filename = 0) = 0;                         // slot 4
    virtual UBOOL GetString(const TCHAR *Section, const TCHAR *Key, FString &Value,
                            const TCHAR *Filename = 0) = 0;                         // slot 3
    virtual const TCHAR *GetStr(const TCHAR *Section, const TCHAR *Key, const TCHAR *Filename = 0) = 0;
    virtual UBOOL GetSection(const TCHAR *Section, TCHAR *Result, INT Size,
                             const TCHAR *Filename = 0) = 0;
    virtual FConfigSection *GetSectionPrivate(const TCHAR *Section, UBOOL Force, UBOOL Const,
                                              const TCHAR *Filename = 0) = 0;
    virtual void EmptySection(const TCHAR *Section, const TCHAR *Filename = 0) = 0;
    virtual void SetBool(const TCHAR *Section, const TCHAR *Key, UBOOL Value,
                         const TCHAR *Filename = 0) = 0;
    virtual void SetInt(const TCHAR *Section, const TCHAR *Key, INT Value,
                        const TCHAR *Filename = 0) = 0;
    virtual void SetFloat(const TCHAR *Section, const TCHAR *Key, FLOAT Value,
                          const TCHAR *Filename = 0) = 0;
    virtual void SetString(const TCHAR *Section, const TCHAR *Key, const TCHAR *Value,
                           const TCHAR *Filename = 0) = 0;
    virtual void Flush(UBOOL Read, const TCHAR *Filename = 0) = 0;                  // slot 13
    virtual void Detach(const TCHAR *Filename) = 0;
    virtual void Init(const TCHAR *InSystem, const TCHAR *InUser, UBOOL bUnknown) = 0;
    virtual void Exit() = 0;                                                        // Flush(1, 0)
    virtual void Dump(FOutputDevice &Ar) = 0;
    virtual ~FConfigCache() {}
};

extern FConfigCache *GConfig;       // 0x1123055c

#endif // CAMPAIGN_CORE_CONFIG_CACHE_H
