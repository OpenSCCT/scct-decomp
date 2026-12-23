// save_game_device.h -- the profile files of the PC save game device
//
// Offsets and vtable slots come from the retail code at 0xe5dc0-0xe6300 and 0x20e800-0x20f000.
// The operation numbers are those the script natives of the menus queue.
#ifndef VERSUS_ENGINE_SAVE_GAME_DEVICE_H
#define VERSUS_ENGINE_SAVE_GAME_DEVICE_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/exec.h"
#include "../core/file_manager.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_add.h"
#include "../core/array_realloc.h"
#include "../core/array_remove.h"
#include "../object/subsystem.h"

extern "C" {
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) TCHAR *__cdecl wcsstr(const TCHAR *Text, const TCHAR *Find);
__declspec(dllimport) TCHAR *__cdecl wcschr(const TCHAR *Text, TCHAR Find);
__declspec(dllimport) int __cdecl wcscmp(const TCHAR *A, const TCHAR *B);
__declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
}
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

template <class T> __declspec(noinline) void TArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}

template <class T> inline void *operator new(unsigned int Size, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

struct FPlatformInfo {
    INT unk_0[13];
    FString unk_34;
};
extern FPlatformInfo *GPlatformInfo;

class UClass;

enum EProfileOperation {
    PROFILE_GetList = 1,
    PROFILE_Write = 2,
    PROFILE_Remove = 3,
    PROFILE_GetAccountList = 4,
    PROFILE_WriteAccountList = 5,
    PROFILE_Use = 6,
    PROFILE_MAX = 7
};

class USaveGameDevice : public USubsystem, public FExec {
public:
    USaveGameDevice() { unk_30 = 0; }
    virtual ~USaveGameDevice();
    virtual void Virtual23();
    virtual void Virtual24();
    virtual void Virtual25();
    virtual void Virtual26();
    virtual void Virtual27();
    virtual void StartNextOperation();
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);

    INT CurrentOperation() const { return Depth ? Operations[0] : 0; }
    void FinishOperation(INT Operation);    // RVA 0xe5dc0

    UObject *Profile;
    INT unk_30;
    UBOOL Done[PROFILE_MAX];
    INT Progress;
    FString ProfileName;
    FString unk_60;
    INT unk_6c[2];
    TArray<FString> Profiles;
    FString Text;
    INT unk_8c[3];
    INT Status[PROFILE_MAX];
    INT Operations[16];
    INT Parameters[16];
    INT Depth;
};

class UPCSaveGameDevice : public USaveGameDevice {
public:
    UPCSaveGameDevice();
    virtual ~UPCSaveGameDevice();
    virtual void Tick(FLOAT DeltaTime);
    virtual void StartNextOperation();
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);

    void UseProfile();
    void WriteProfile();
    void RemoveProfile();
    void GetProfileList();

    FString LogFile;
};
extern UPCSaveGameDevice *GPCSaveGameDevice;

#endif
