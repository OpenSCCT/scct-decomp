// versus_uniaudio_constructor.cpp -- constructing the UNIAudio subsystem
#include "versus_uniaudio_playback.h"

extern FVector *GZeroVector;                            // RVA 0x3cacc0, the zero vector
extern UBOOL GStopStreamThread;                         // RVA 0x391d18, invented name

enum EInternal { EC_Internal };
inline void *operator new(unsigned int, EInternal *Storage) { return Storage; }
inline void operator delete(void *, EInternal *) {}

// UUNIAudioSubsystem::UUNIAudioSubsystem
UUNIAudioSubsystem::UUNIAudioSubsystem()
{
    LastTime = 0.0;
    LastHWUpdateTime = 0.0;
    ListenerLocation = *GZeroVector;
    GStopStreamThread = 0;
    CurrentMusic = 0;

    Surfaces[0].Volume = 0.31623f;
    Surfaces[0].unk_4 = 0.5f;
    Surfaces[0].unk_8 = 1.5f;
    Surfaces[1].Volume = 1.f;
    Surfaces[1].unk_4 = 1.f;
    Surfaces[1].unk_8 = 1.f;
    Surfaces[2].Volume = 0.00001f;
    Surfaces[2].unk_4 = 1.f;
    Surfaces[2].unk_8 = 1.f;
    Surfaces[3].Volume = 0.19953f;
    Surfaces[3].unk_4 = 0.71f;
    Surfaces[3].unk_8 = 0.43f;
    Surfaces[4].Volume = 0.05623f;
    Surfaces[4].unk_4 = 0.4f;
    Surfaces[4].unk_8 = 0.24f;
    Surfaces[5].Volume = 0.35481f;
    Surfaces[5].unk_4 = 0.66f;
    Surfaces[5].unk_8 = 0.66f;
    Surfaces[6].Volume = 0.07943f;
    Surfaces[6].unk_4 = 0.64f;
    Surfaces[6].unk_8 = 0.27f;
    Surfaces[7].Volume = 0.1f;
    Surfaces[7].unk_4 = 0.5f;
    Surfaces[7].unk_8 = 0.3f;
    Surfaces[8].Volume = 0.05623f;
    Surfaces[8].unk_4 = 0.6f;
    Surfaces[8].unk_8 = 0.24f;
    Surfaces[9].Volume = 0.03162f;
    Surfaces[9].unk_4 = 0.68f;
    Surfaces[9].unk_8 = 0.2f;
    Surfaces[10].Volume = 0.50118f;
    Surfaces[10].unk_4 = 0.15f;
    Surfaces[10].unk_8 = 1.f;

    WeirdSounds = 1.f;
    Device.ForcedSurface = 0xff;
}

// UUNIAudioSubsystem::InternalConstructor
void UUNIAudioSubsystem::InternalConstructor(void *X)
{
    new((EInternal *)X) UUNIAudioSubsystem;
}
