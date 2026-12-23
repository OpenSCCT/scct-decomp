// versus_uniaudio_init.cpp -- starting the UNIAudio subsystem
#include "versus_uniaudio_packages.h"
#include "versus_core_math_functions.h"

extern "C" {
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) TCHAR *__cdecl wcsstr(const TCHAR *Text, const TCHAR *Find);
__declspec(dllimport) INT __cdecl wcscmp(const TCHAR *A, const TCHAR *B);
__declspec(dllimport) TCHAR *__cdecl wcsncpy(TCHAR *Dest, const TCHAR *Source, unsigned int Count);
__declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Source);
}

// The engine's names for the text functions.
inline INT appStrlen(const TCHAR *Text) { return (INT)wcslen(Text); }
inline const TCHAR *appStrstr(const TCHAR *Text, const TCHAR *Find) { return wcsstr(Text, Find); }
inline INT appStrcmp(const TCHAR *A, const TCHAR *B) { return wcscmp(A, B); }
inline TCHAR *appStrcat(TCHAR *Dest, const TCHAR *Source) { return wcscat(Dest, Source); }
inline TCHAR *appStrncpy(TCHAR *Dest, const TCHAR *Source, INT Count)
{
    wcsncpy(Dest, Source, Count);
    Dest[Count - 1] = 0;
    return Dest;
}

// The settings of the platform, as far as this file reads them.
struct FPlatformInfo_46cc {
    BYTE            unk_0[0x5c];
    TArray<FString> Paths;                              // +0x5c, file patterns
};
extern FPlatformInfo_46cc *GPlatformInfo;

// UUNIAudioSubsystem::Init: looks for the sound package files in every folder of sound packages.
UBOOL UUNIAudioSubsystem::Init()
{
    if (GVoiceEngine)
        return 1;
    if (RollOff <= 0.f)
        RollOff = 1.f;
    Effect = 0;
    bWasPlaying = 0;
    Stats.Init();
    GVoiceEngine = this;
    for (INT i = 0; i < GPlatformInfo->Paths.Num(); i++) {
        if (appStrcmp(appStrstr(*GPlatformInfo->Paths(i), L"*."), L"*.uax") == 0) {
            TCHAR Folder[256];
            appStrncpy(Folder, *GPlatformInfo->Paths(i), appStrlen(*GPlatformInfo->Paths(i)) - 5);
            appStrcat(Folder, L"\\");
            GSoundPackageFiles.AddFolder(FString(Folder));
        }
    }
    GSoundPackageFiles.ReadPackages();
    MusicVolume = Clamp(MusicVolume, MIN_VOLUME, MAX_VOLUME);
    return 1;
}

// Scaffolding for the link, not part of the unit.
INT Driver_Init(UUNIAudioSubsystem *Audio)
{
    return Audio->UUNIAudioSubsystem::Init() + Audio->UUNIAudioSubsystem::Init();
}
