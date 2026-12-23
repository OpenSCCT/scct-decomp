// uniaudio_choice.cpp -- which sound the UNIAudio subsystem plays, and how important it is
#include "uniaudio_subsystem.h"
#include "../math/core_math_functions.h"
#include "sound_radius.h"

extern "C" __declspec(dllimport) int __cdecl rand();

template<class T> inline T Square(const T A) { return A * A; }

// UUNIAudioSubsystem::GetPriority
FLOAT UUNIAudioSubsystem::GetPriority(UViewport *Listener, FVector Location, FLOAT Volume,
                                      FLOAT Radius, DWORD Flags)
{
    FLOAT Priority;
    if (Radius != 0.f) {
        AActor *Target = Listener->Actor->GetViewTarget();
        FVector Delta = Target->Location - Location;
        Priority = Clamp(1.f - (Delta | Delta) / Square(GSoundRadiusScale * Radius), 0.01f, 1.f);
    } else {
        Priority = 1.f;
    }
    FLOAT Bonus = (FLOAT)((Flags & 16) ? 1 : 0) + (FLOAT)((Flags & SOURCE_Music) ? 2 : 0)
        + (FLOAT)((Flags & SOURCE_Stream) ? 1 : 0);
    return Priority * Volume + Bonus;
}

// UUNIAudioSubsystem::ChooseAtRandom
USound *UUNIAudioSubsystem::ChooseAtRandom(USound *Sound)
{
    INT Roll = rand() % 10000;
    INT Total = 0;
    INT i;
    for (i = 0; i < Sound->Choices.Num(); i++) {
        Total += Sound->Choices(i);
        if (Total > Roll)
            break;
    }
    if (i == Sound->Choices.Num())
        return 0;
    return Sound->Sounds(i);
}

// Scaffolding for the link, not part of the unit. Retail has the accessor also from an object that
// is outside the link, so it keeps the ordinary calling convention. Its address has the same effect.
USound *&(TArray<USound *>::*GSoundAt)(INT) = &TArray<USound *>::operator();
FLOAT Driver_Choice(UUNIAudioSubsystem *Audio, USound *Sound, AActor *Actor, FVector Location,
                    FLOAT Volume, FLOAT Radius, DWORD Flags)
{
    Sound = Audio->ChooseAtRandom(Sound);
    Actor->AmbientSound = Audio->ChooseAtRandom(Sound);
    return Audio->GetPriority(Audio->Viewport, Location, Volume, Radius, Flags)
        + Audio->GetPriority(Audio->Viewport, Actor->Location, Volume, Radius, 0x32);
}
