// versus_uniaudio_device.cpp -- the UNIAudio sound device: playing and stopping one source
#include "versus_uniaudio_subsystem.h"

extern "C" double log(double Value);

// FSoundDevice::PlaySource
void FSoundDevice::PlaySource(FSoundSource *Source)
{
    Listener->CommitDeferredSettings();
    if (Source->Flags & SOURCE_Stream) {
        Streams(Source->Sound->Handle - 1).State = SOURCESTATE_Playing;
    } else {
        Source->Buffer->SetCurrentPosition(0);
        Source->Buffer->Play(0, 0, (Source->Flags & SOURCE_Loop) ? DSBPLAY_LOOPING : 0);
    }
}

// FSoundDevice::StopSource
void FSoundDevice::StopSource(FSoundSource *Source)
{
    if (Source->SlotId) {
        if (Source->Flags & SOURCE_Stream) {
            Streams(Source->Sound->Handle - 1).State = SOURCESTATE_Stopped;
        } else {
            if (!Source->Buffer) {
                Source->SlotId = 0;
                return;
            }
            Source->Buffer->Stop();
            Source->Buffer->Release();
        }
        Source->Buffer = 0;
        if (Source->Buffer3D) {
            Source->Buffer3D->Release();
            Source->Buffer3D = 0;
            if (Source->EAX)
                Source->EAX->Release();
        }
        Source->SlotId = 0;
    }
}

// FSoundDevice::IsFinished
UBOOL FSoundDevice::IsFinished(FSoundSource *Source)
{
    if (Source->Flags & SOURCE_Stream)
        return !Streams(Source->Sound->Handle - 1).bPlaying;
    DWORD Status;
    Source->Buffer->GetStatus(&Status);
    return !(Status & DSBSTATUS_PLAYING);
}

// FSoundDevice::ResumeSource
void FSoundDevice::ResumeSource(FSoundSource *Source)
{
    if (Source->Flags & SOURCE_Stream)
        Streams(Source->Sound->Handle - 1).State = SOURCESTATE_Playing;
    else
        Source->Buffer->Play(0, 0, (Source->Flags & SOURCE_Loop) ? DSBPLAY_LOOPING : 0);
}

// FSoundDevice::SetRolloffFactor
void FSoundDevice::SetRolloffFactor(FLOAT Factor)
{
    Listener->SetRolloffFactor(Factor, DS3D_DEFERRED);
}

// FSoundDevice::SetVolume
void FSoundDevice::SetVolume(FSoundSource *Source, FLOAT Volume)
{
    IDirectSoundBuffer *Buffer = Source->Buffer;
    INT Level = (INT)(868.589f * log(Volume));
    if (Level < DSBVOLUME_MIN)
        Level = DSBVOLUME_MIN;
    else if (Level > DSBVOLUME_MAX)
        Level = DSBVOLUME_MAX;
    Buffer->SetVolume(Level);
}

// FSoundDevice::SetPitch
void FSoundDevice::SetPitch(FSoundSource *Source, FLOAT Pitch)
{
    if (Source->Flags & SOURCE_Stream)
        Source->Buffer->SetFrequency(Streams(Source->Sound->Handle - 1).Frequency * Pitch);
    else
        Source->Buffer->SetFrequency(Samples(Source->Sound->Handle - 1).Frequency * Pitch);
}

// Scaffolding for the link, not part of the unit.
INT Driver_Device(FSoundDevice *Device, FSoundSource *Source, FLOAT Value)
{
    Device->PlaySource(Source);
    Device->ResumeSource(Source);
    Device->SetRolloffFactor(Value);
    Device->SetVolume(Source, Value);
    Device->SetPitch(Source, Value);
    Device->StopSource(Source);
    return Device->IsFinished(Source);
}
