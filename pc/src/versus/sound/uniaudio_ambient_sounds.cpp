// uniaudio_ambient_sounds.cpp -- which ambient sounds ask for a source this frame

#include "uniaudio_ambient_scene.h"
#include "sound_radius.h"

// UUNIAudioSubsystem::RequestAmbientSound: the shipped editor traces it as UpdateAmbientSounds.
void UUNIAudioSubsystem::RequestAmbientSound(TSArray<FSoundRequest> &Requests, AActor *Actor,
                                             ULevel *Level, const FVector &Location)
{
    INT Id = Actor->GetIndex() * 16 + 8;
    INT i;
    for (i = 0; i < Device.Sources.Num(); i++) {
        if (Device.Sources(i).SlotId == Id)
            break;
    }
    if (i == Device.Sources.Num()) {
        if (Actor->AmbientSound->Flags & 0x10) {
            if (Actor->IsA(&AZoneInfo::PrivateStaticClass)) {
                if (Actor == Region.Zone) {
                    for (INT i = 0; i < Device.Sources.Num(); i++) {
                        if (Device.Sources(i).Sound == Actor->AmbientSound) {
                            Device.Sources(i).State = SOURCEFADE_In;
                            Device.Sources(i).Actor = Actor;
                            Device.Sources(i).Location = Actor->Location;
                            Device.Sources(i).SlotId = Id;
                            return;
                        }
                    }
                    INT Index = Requests.Add();
                    Requests(Index).Actor = Actor;
                    Requests(Index).Priority = GetPriority(Viewport, Actor->Location,
                                                           Actor->GetAmbientVolume(AmbientVolume),
                                                           Actor->SoundRadius, 0x32);
                    Requests(Index).Flags = 0x32;
                    Requests(Index).Id = Id;
                }
            } else {
                if (Actor->AmbientSound->Radius > 0.f)
                    Actor->SoundRadius = Actor->AmbientSound->Radius;
                FLOAT FullVolume = Actor->GetAmbientVolume(AmbientVolume)
                    * Actor->AmbientSound->Volume;
                FLOAT Volume = FullVolume / (((Location - Actor->Location).Size()
                                              - Actor->SoundRadius) / Actor->SoundRadius
                                             * RollOff + 1.f);
                if (Volume >= 0.05f) {
                    for (INT i = 0; i < Device.Sources.Num(); i++) {
                        if (Device.Sources(i).Sound == Actor->AmbientSound) {
                            if (Device.Sources(i).Actor == Region.Zone
                                || Actor->IsA(&AZoneInfo::PrivateStaticClass))
                                return;
                            if (Device.Sources(i).Actor) {
                                FLOAT OldFullVolume =
                                    Device.Sources(i).Actor->GetAmbientVolume(AmbientVolume)
                                    * Device.Sources(i).Sound->Volume;
                                FSoundSource &Source = Device.Sources(i);
                                FLOAT OldVolume = OldFullVolume
                                    / (((Location - Source.Actor->Location).Size() - Source.Radius)
                                       / Source.Radius * RollOff + 1.f);
                                if (Volume > OldVolume) {
                                    Source.State = SOURCEFADE_In;
                                    Device.Sources(i).Actor = Actor;
                                    Device.Sources(i).Location = Actor->Location;
                                    Device.Sources(i).SlotId = Id;
                                    Device.Sources(i).Radius = Actor->SoundRadius;
                                    Device.Sources(i).Volume =
                                        Clamp(Volume, MIN_VOLUME, MAX_VOLUME) * SoundVolume;
                                }
                            } else {
                                Device.Sources(i).State = SOURCEFADE_In;
                                Device.Sources(i).Actor = Actor;
                                Device.Sources(i).Location = Actor->Location;
                                Device.Sources(i).SlotId = Id;
                                Device.Sources(i).Radius = Actor->SoundRadius;
                                Device.Sources(i).Volume =
                                    Clamp(Volume, MIN_VOLUME, MAX_VOLUME) * SoundVolume;
                            }
                            return;
                        }
                    }
                    INT Index = Requests.Add();
                    Requests(Index).Actor = Actor;
                    Requests(Index).Priority = GetPriority(Viewport, Actor->Location,
                                                           Actor->GetAmbientVolume(AmbientVolume),
                                                           Actor->SoundRadius, 0x32);
                    Requests(Index).Flags = 0x32;
                    Requests(Index).Id = Id;
                }
            }
        } else {
            if (Actor->AmbientSound->Radius > 0.f)
                Actor->SoundRadius = Actor->AmbientSound->Radius;
            FPointRegion ActorRegion = Level->Model->PointRegion(Actor->Level, Actor->Location);
            FLOAT Scale = Level->GetAttenuation(ActorRegion.ZoneNumber, Region.ZoneNumber, 0.8f);
            if (DistanceSquared(Actor->Location, Location)
                <= Square((GSoundRadiusScale * Actor->SoundRadius) * Scale)) {
                INT Index = Requests.Add();
                Requests(Index).Actor = Actor;
                Requests(Index).Priority = GetPriority(Viewport, Actor->Location,
                                                       Actor->GetAmbientVolume(AmbientVolume),
                                                       Actor->SoundRadius * Scale, 0x22);
                Requests(Index).Flags = 0x22;
                Requests(Index).Id = Id;
            }
        }
    } else if ((Actor->AmbientSound->Flags & 0x10) && Actor == Region.Zone) {
        if (Device.Sources(i).State == SOURCEFADE_Out)
            Device.Sources(i).State = SOURCEFADE_In;
    }
}

// The link reads the functions below as context. Other sources record them.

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
