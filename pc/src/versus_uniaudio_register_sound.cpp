// versus_uniaudio_register_sound.cpp -- loading a sound into the UNIAudio subsystem
#include "versus_core_class.h"

// The sound object, as far as this function reads it.
class USound : public UObject {
public:
    BYTE  unk_28[0x34];
    INT   Handle;                                       // +0x5c, 1 + the sample or stream index
    DWORD Flags;                                        // +0x60, SOUND_ values
};

enum {
    SOUND_Streamed = 0x4,
    SOUND_BySurface = 0x80,
    SOUND_AtRandom = 0x100,
    SOUND_Sequence = 0x800
};

// The files that hold the streamed sounds of each package.
class FSoundPackageFiles {
public:
    UBOOL LoadPackage(const FString &Name);             // RVA 0x20de30

    FString Path;
};
extern FSoundPackageFiles GSoundPackageFiles;           // RVA 0x397bf0

class FSoundDevice {
public:
    UBOOL LoadSound(USound *Sound);                     // RVA 0x20b950
};

class UUNIAudioSubsystem : public UObject {
public:
    virtual void VirtualSlot25();
    virtual void RegisterSound(USound *Sound);

    BYTE         unk_28[0xd8];
    FSoundDevice Device;                                // +0x100
};

// UUNIAudioSubsystem::RegisterSound
void UUNIAudioSubsystem::RegisterSound(USound *Sound)
{
    if ((Sound->Flags & SOUND_AtRandom) || (Sound->Flags & SOUND_BySurface)
        || (Sound->Flags & SOUND_Sequence))
        Sound->Handle = 1;
    if (!Sound->Handle) {
        if (Sound->Flags & SOUND_Streamed) {
            FString Package(Sound->GetOuter()->GetOuter()->GetName());
            GSoundPackageFiles.LoadPackage(Package);
        }
        Device.LoadSound(Sound);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_RegisterSound(UUNIAudioSubsystem *Audio, USound *Sound)
{
    Audio->UUNIAudioSubsystem::RegisterSound(Sound);
    Audio->UUNIAudioSubsystem::RegisterSound(Sound);
}
