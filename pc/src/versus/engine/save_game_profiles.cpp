// save_game_profiles.cpp -- how the PC save game device uses, writes and removes profiles
#include "save_game_device.h"
#include "../game/mission/profile_directory.h"
#include "../object/subsystem_construct.h"

// UPCSaveGameDevice::UPCSaveGameDevice
UPCSaveGameDevice::UPCSaveGameDevice()
{
    GPCSaveGameDevice = this;
}

// UPCSaveGameDevice::Tick: runs the first queued operation if it has not been done yet.
void UPCSaveGameDevice::Tick(FLOAT DeltaTime)
{
    switch (CurrentOperation()) {
    case PROFILE_Use:
        if (!Done[CurrentOperation()])
            UseProfile();
        break;
    case PROFILE_GetList:
        if (!Done[CurrentOperation()])
            GetProfileList();
        break;
    case PROFILE_Write:
        if (!Done[CurrentOperation()])
            WriteProfile();
        break;
    case PROFILE_Remove:
        if (!Done[CurrentOperation()])
            RemoveProfile();
        break;
    }
}

// UPCSaveGameDevice::UseProfile. The member LogFile (+0x138) holds the path of the profile's .pro
// file here, not of a log. No evidence supports that name and it does not fit.
void UPCSaveGameDevice::UseProfile()
{
    LogFile = GPlatformInfo->unk_34;
    LogFile += L"\\";
    LogFile += *ProfileName;
    LogFile += L".pro";

    TCHAR Filename[400];
    appSprintf(Filename, L"%s\\%s_prf", GProfileDirectory, *Text);
    Profile->LoadConfig(0, Profile->GetClass(), Filename);
    FinishOperation(CurrentOperation());
    FinishOperation(CurrentOperation());
}

// UPCSaveGameDevice::WriteProfile
void UPCSaveGameDevice::WriteProfile()
{
    TCHAR Filename[400];
    appSprintf(Filename, L"%s\\%s_prf", GProfileDirectory, *Text);
    Profile->SaveConfig(0x4000, Filename, 1);
    FinishOperation(CurrentOperation());
}

// UPCSaveGameDevice::RemoveProfile
void UPCSaveGameDevice::RemoveProfile()
{
    TCHAR Filename[400];
    TCHAR Keyboard0[400];
    TCHAR Keyboard1[400];
    UBOOL bOtherCase = 0;
    appSprintf(Filename, L"%s\\%s_prf.ini", GProfileDirectory, *Text);
    appSprintf(Keyboard0, L"%s\\%s_kbd_0.ini", GProfileDirectory, *Text);
    appSprintf(Keyboard1, L"%s\\%s_kbd_1.ini", GProfileDirectory, *Text);

    INT i;
    for (i = 0; i < Profiles.Num(); i++) {
        if (wcscmp(*Text, *Profiles(i)) == 0)
            break;
        if (_wcsicmp(*Text, *Profiles(i)) == 0)
            bOtherCase = 1;
    }
    if (!bOtherCase && GFileManager->Delete(Filename, 1, 0)) {
        Profiles.Remove(i);
        GFileManager->Delete(Keyboard0, 0, 0);
        GFileManager->Delete(Keyboard1, 0, 0);
    }
    FinishOperation(CurrentOperation());
}

// Scaffolding for the link, not part of the unit.
void USaveGameDevice::FinishOperation(INT Operation)
{
    if (Depth) {
        if (Operations[0] != Operation)
            return;
        Done[Operation] = 1;
        for (INT i = 1; i < Depth; i++) {
            Operations[i - 1] = Operations[i];
            Parameters[i - 1] = Parameters[i];
        }
        Depth--;
        if (Depth) {
            Status[Operations[0]] = 0;
            Progress = Parameters[0];
        }
    }
    StartNextOperation();
}

void Driver_Finish(USaveGameDevice *A, USaveGameDevice *B, INT Operation)
{
    A->FinishOperation(PROFILE_Write);
    B->FinishOperation(Operation);
}

inline void *operator new(unsigned int, void *Place) { return Place; }
void Driver_InternalConstructor(void *Place)
{
    new (Place) UPCSaveGameDevice;
}
