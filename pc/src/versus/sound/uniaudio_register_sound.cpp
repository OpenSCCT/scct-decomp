// uniaudio_register_sound.cpp -- loading a sound into the UNIAudio subsystem
#include "../object/class_core.h"
#include "../engine/engine_globals.h"

// The sound object, as far as this function reads it.
class USound : public UObject {
public:
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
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

#include "sound_packages.h"

class FSoundDevice {
public:
    UBOOL LoadSound(USound *Sound);                     // RVA 0x20b950
};

class UUNIAudioSubsystem : public UObject {
public:
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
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
