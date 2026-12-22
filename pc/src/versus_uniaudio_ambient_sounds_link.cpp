// versus_uniaudio_ambient_sounds_link.cpp -- what RequestAmbientSound is linked with
#include "versus_uniaudio_ambient_scene.h"

// Scaffolding for the link, not part of the unit: Update (0x205260) calls it once for each actor
// with an ambient sound.
void Driver_AmbientSounds(UUNIAudioSubsystem *Audio, TSArray<FSoundRequest> &Requests,
                          ULevel *Level, const FVector &Location)
{
    for (INT i = 0; i < Level->Actors.Num(); i++) {
        if (Level->Actors(i))
            Audio->RequestAmbientSound(Requests, Level->Actors(i), Level, Location);
    }
}
