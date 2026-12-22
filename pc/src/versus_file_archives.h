// versus_file_archives.h -- the archives that read and write files
//
// The slots stand as the vtables of the classes have them; those not used here have no name.
#ifndef VERSUS_FILE_ARCHIVES_H
#define VERSUS_FILE_ARCHIVES_H

#include "versus_build.h"
#include "unreal_types.h"

typedef void *HANDLE;

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, INT Event) = 0;
    virtual void Flush() = 0;
    void Logf(const TCHAR *Format, ...);
};

const TCHAR *appGetSystemErrorMessage(INT Error = 0);
void __cdecl appMemcpy(void *Dest, const void *Source, INT Count);

class FArchive {
public:
    virtual ~FArchive() {}
    virtual void Serialize(void *Data, INT Num);
    virtual void Virtual2();
    virtual void Virtual3();
    virtual void Virtual4();
    virtual void Virtual5();
    virtual void Virtual6();
    virtual void Virtual7();
    virtual void Virtual8();
    virtual void Virtual9();
    virtual void Virtual10();
    virtual void Virtual11();
    virtual void Virtual12();
    virtual void Virtual13();
    virtual void Virtual14();
    virtual void Seek(INT Position);
    virtual void Virtual16();
    virtual void Virtual17();
    virtual void Precache(INT HintCount);
    virtual void Flush();
    virtual UBOOL Close();

    INT ArVer;
    INT ArNetVer;
    INT ArLicenseeVer;
    UBOOL ArIsLoading;
    UBOOL ArIsSaving;
    UBOOL ArIsTrans;
    UBOOL ArIsPersistent;
    UBOOL ArForEdit;
    UBOOL ArForClient;
    UBOOL ArForServer;
    UBOOL ArIsError;
    UBOOL ArIsCriticalError;
    INT unk_34[3];
};

#endif
