// versus_uniaudio_sources.cpp -- the UNIAudio subsystem's list of playing sounds
#include "versus_uniaudio_subsystem.h"

// UUNIAudioSubsystem::StopSource
void UUNIAudioSubsystem::StopSource(INT Index)
{
    if (Device.Sources(Index).SlotId) {
        Device.StopSource(&Device.Sources(Index));
        if (Device.Sources(Index).Flags & SOURCE_Stream)
            UnregisterSound(Device.Sources(Index).Sound);
        if (Device.Sources(Index).Sequence)
            GMalloc->Free(Device.Sources(Index).Sequence);
        Device.Sources(Index).Sound = 0;
        Device.Sources(Index).Actor = 0;
        Device.Sources(Index).Flags = 0;
        Device.Sources(Index).unk_24 = 0;
        Device.Sources(Index).SlotId = 0;
        Device.Sources(Index).unk_5c = 0;
        Device.Sources(Index).unk_60 = 0;
        Device.Sources(Index).Sequence = 0;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(FMalloc **Allocator);
void Driver_Sources(UUNIAudioSubsystem *Audio, INT Index)
{
    Escape(&GMalloc);
    Audio->StopSource(Index);
    Audio->StopSource(Index + 1);
}
