// sound_device_source_levels.inl -- FSoundDevice::SetVolume and SetPitch
//
// Included after the device's declaration by the files with the functions that expand them, and by
// the file that gives the copies for the other callers.

extern "C" double log(double Value);

// FSoundDevice::SetVolume
inline void FSoundDevice::SetVolume(FSoundSource *Source, FLOAT Volume)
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
inline void FSoundDevice::SetPitch(FSoundSource *Source, FLOAT Pitch)
{
    IDirectSoundBuffer *Buffer = Source->Buffer;
    if (Source->Flags & SOURCE_Stream)
        Buffer->SetFrequency(Streams(Source->Sound->Handle - 1).Frequency * Pitch);
    else
        Buffer->SetFrequency(Samples(Source->Sound->Handle - 1).Frequency * Pitch);
}
