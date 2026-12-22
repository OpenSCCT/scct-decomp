// versus_uniaudio_sequence_update.cpp -- moving a sound sequence on to its next sound
#include "versus_uniaudio_subsystem.h"

DOUBLE appSeconds();

// The original calls FSoundDevice::IsFinished here, which the link inlined. That function is linked
// in from versus_uniaudio_device.cpp under its own name, so its body has another name here.
inline UBOOL IsSourceFinished(FSoundDevice &Device, FSoundSource *Source)
{
    if (Source->Flags & SOURCE_Stream)
        return !Device.Streams(Source->Sound->Handle - 1).bPlaying;
    DWORD Status;
    Source->Buffer->GetStatus(&Status);
    return !(Status & DSBSTATUS_PLAYING);
}

// UUNIAudioSubsystem::UpdateSequence
UBOOL UUNIAudioSubsystem::UpdateSequence(INT Index)
{
    FSoundSequence *Sequence = Device.Sources(Index).Sequence;
    if (IsSourceFinished(Device, &Device.Sources(Index))
        || (Sequence->EndTime != 0.0 && appSeconds() >= Sequence->EndTime)) {
        FVectorValue Location = Device.Sources(Index).Location;
        Device.Sources(Index).Sequence = 0;
        StopSource(Index);
        PlaySequence(Sequence, Location);
    }
    return 1;
}

// Scaffolding for the link, not part of the unit.
INT Driver_UpdateSequence(UUNIAudioSubsystem *Audio, INT Index)
{
    return Audio->UpdateSequence(Index) + Audio->UpdateSequence(Index + 1);
}
