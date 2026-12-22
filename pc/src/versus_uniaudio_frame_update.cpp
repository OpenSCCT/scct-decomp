// versus_uniaudio_frame_update.cpp -- the UNIAudio subsystem's work for every frame
#include "versus_uniaudio_frame_scene.h"

extern "C" double log(double X);

extern FLOAT GSoundRadiusScale;         // RVA 0x371afc, invented name
extern FLOAT GAudioDefaultRadius;       // RVA 0x371b00

// FSoundDevice::SetVolume and SetPitch, which the link inlined into the function below. The copies
// that other callers use are in versus_uniaudio_device.cpp.
inline void SetSourceVolume(FSoundSource *Source, FLOAT Volume)
{
    IDirectSoundBuffer *Buffer = Source->Buffer;
    INT Level = (INT)(868.589f * log(Volume));
    if (Level < DSBVOLUME_MIN)
        Level = DSBVOLUME_MIN;
    else if (Level > DSBVOLUME_MAX)
        Level = DSBVOLUME_MAX;
    Buffer->SetVolume(Level);
}

inline void SetSourcePitch(FSoundDevice &Device, FSoundSource *Source, FLOAT Pitch)
{
    IDirectSoundBuffer *Buffer = Source->Buffer;
    if (Source->Flags & SOURCE_Stream)
        Buffer->SetFrequency(Device.Streams(Source->Sound->Handle - 1).Frequency * Pitch);
    else
        Buffer->SetFrequency(Device.Samples(Source->Sound->Handle - 1).Frequency * Pitch);
}

template<class T> void Sort(T *First, INT Num);

// UUNIAudioSubsystem::Update: moves the listener with the view, advances fades and sources,
// stops finished sounds and starts the ambient sounds in range.
void UUNIAudioSubsystem::Update(FSceneNode *Scene)
{
    if (!Viewport)
        return;
    FVector Location = Viewport->Actor->Location;
    FVector Up = Scene->CameraToWorld.TransformAxis(FVector(0.f, 1000.f, 0.f));
    FVector Right = Scene->CameraToWorld.TransformAxis(
        FVector(ReverseStereo ? -1000 : 1000, 0.f, 0.f));
    FVector Front = Right ^ Up;
    Up.Normalize();
    Front.Normalize();
    ULevel *Level = Viewport->Actor->GetViewTarget()->XLevel;
    FPointRegion ViewRegion = Level->Model->PointRegion(Viewport->Actor->GetViewTarget()->Level,
                                                        Location);
    if (ViewRegion.ZoneNumber || !Region.Zone)
        Region = Level->Model->PointRegion(Viewport->Actor->GetViewTarget()->Level, Location);
    FLOAT DeltaTime = Viewport->CurrentTime - LastTime;
    LastTime = Viewport->CurrentTime;
    DeltaTime = Clamp(DeltaTime, 0.0001f, 1.f);
    if (MuteState && DeltaTime < 0.2f) {
        if (MuteState == 2) {
            SoundVolume = Clamp((SoundVolume / TargetSoundVolume - DeltaTime)
                                     * TargetSoundVolume, MIN_VOLUME, MAX_VOLUME);
            MusicVolume = Clamp((MusicVolume / TargetMusicVolume - DeltaTime)
                                     * TargetMusicVolume, MIN_VOLUME, MAX_VOLUME);
            for (INT i = 0; i < Device.Sources.Num(); i++) {
                if (Device.Sources(i).Flags & SOURCE_Music)
                    Device.Sources(i).Volume = MusicVolume;
            }
            if (SoundVolume == MIN_VOLUME && MusicVolume == MIN_VOLUME)
                MuteState = 0;
        } else {
            SoundVolume = Clamp((SoundVolume / TargetSoundVolume + DeltaTime)
                                     * TargetSoundVolume, MIN_VOLUME, TargetSoundVolume);
            if (SoundVolume == TargetSoundVolume)
                MuteState = 0;
        }
    }
    FVector ListenerVelocity = (Location - ListenerLocation) / DeltaTime;
    UBOOL bPlaying = Viewport->Actor && !Level->IsPaused();
    if (!bPlaying && bWasPlaying)
        StopSound(0, 0);
    bWasPlaying = bPlaying;
    for (INT i = 0; i < Device.Sources.Num(); i++) {
        if (Device.Sources(i).SlotId && Device.Sources(i).Sound) {
            if (Device.Sources(i).Sequence) {
                UpdateSequence(i);
            } else if (!(Device.Sources(i).Flags & SOURCE_Loop)
                       && Device.IsFinished(&Device.Sources(i))) {
                if (Device.Sources(i).Flags & SOURCE_Music) {
                    MusicSource = 0;
                    if (CurrentMusic)
                        PlayMusic(CurrentMusic, 3.f);
                }
                StopSource(i);
            }
        }
    }
    if (bPlaying) {
        TSArray<FSoundRequest> Requests;
        for (INT i = 0; i < Level->Actors.Num(); i++) {
            if (Level->Actors(i) && Level->Actors(i)->AmbientSound)
                RequestAmbientSound(Requests, Level->Actors(i), Level, Location);
        }
        if (Requests.Num()) {
            Sort(&Requests(0), Requests.Num());
            for (INT i = 0; i < Requests.Num(); i++) {
                FLOAT Pitch = Clamp(Requests(i).Actor->SoundPitch / 64.f, 0.5f, 2.f);
                FLOAT Volume = Requests(i).Actor->GetAmbientVolume(AmbientVolume);
                FLOAT FadeInTime = 0.f;
                if (Requests(i).Actor->AmbientSound->Flags & 0x10)
                    FadeInTime = 1.f;
                INT Bone = Requests(i).Actor->SoundBone != FName(NAME_None)
                    ? Requests(i).Actor->MeshInstance->FindAnimIndex(
                        Requests(i).Actor->SoundBone)
                    : -1;
                FLOAT Radius = Requests(i).Actor->SoundRadius != 0.f
                    ? Requests(i).Actor->SoundRadius : GAudioDefaultRadius;
                StartSound(Requests(i).Actor, Requests(i).Id, Requests(i).Actor->AmbientSound,
                           Requests(i).Actor->Location, Volume, Radius, Pitch, Requests(i).Flags,
                           FadeInTime, 0.f, Bone, 0);
            }
        }
    }
    for (INT i = 0; i < Device.Sources.Num(); i++) {
        if ((Device.Sources(i).SlotId & 0xe) == 8 && Device.Sources(i).Actor) {
            if (Device.Sources(i).Flags & SOURCE_Unpositioned) {
                if (Device.Sources(i).Actor->IsA(&AZoneInfo::PrivateStaticClass)
                    && Device.Sources(i).Actor != Region.Zone) {
                    if (Device.Sources(i).State != SOURCEFADE_Out) {
                        Device.Sources(i).FadeElapsed = 0.f;
                        Device.Sources(i).FadeTime = 2.f;
                        Device.Sources(i).State = SOURCEFADE_Out;
                    }
                } else if (SoundVolume * 0.05f > Device.Sources(i).Volume
                           || !Device.Sources(i).Actor->AmbientSound) {
                    if (Device.Sources(i).State != SOURCEFADE_Out) {
                        Device.Sources(i).FadeElapsed = 0.f;
                        Device.Sources(i).FadeTime = 1.f;
                        Device.Sources(i).State = SOURCEFADE_Out;
                    }
                }
            } else {
                FLOAT DistSquared = DistanceSquared(Device.Sources(i).Actor->Location, Location);
                if (Zoom == 0.f
                    && (DistSquared > Square(GSoundRadiusScale * Device.Sources(i).AudibleRadius)
                        || Device.Sources(i).Actor->AmbientSound != Device.Sources(i).Sound))
                    StopSource(i);
            }
        }
    }
    for (INT i = 0; i < Device.Sources.Num(); i++) {
        if (Device.Sources(i).SlotId && !Device.Sources(i).bPaused) {
            FVector Velocity = GMath_Zero;
            FLOAT Volume = Device.Sources(i).Volume;
            if (Device.Sources(i).Actor && !(Device.Sources(i).Flags & 0x40)) {
                if (Device.Sources(i).BoneIndex > -1)
                    Device.Sources(i).Location = Device.Sources(i).Actor->MeshInstance->
                        GetBoneCoords(Device.Sources(i).BoneIndex, 0).Origin;
                else
                    Device.Sources(i).Location = Device.Sources(i).Actor->Location;
                if (!(Device.Sources(i).Flags & SOURCE_Unpositioned)
                    && Device.Sources(i).Actor != Viewport->Actor)
                    Velocity = Device.Sources(i).Actor->Velocity - ListenerVelocity;
                if ((Device.Sources(i).Flags & 0x20) && !DisablePitch)
                    SetSourcePitch(Device, &Device.Sources(i),
                                    Clamp(Device.Sources(i).Actor->SoundPitch / 64.f, 0.5f, 2.f)
                                    * WeirdSounds);
                if ((Device.Sources(i).SlotId & 0xe) == 8) {
                    FLOAT Ambient = Device.Sources(i).Actor->GetAmbientVolume(AmbientVolume)
                        * Device.Sources(i).Sound->Volume;
                    FSoundSource &Source = Device.Sources(i);
                    if ((Source.Flags & SOURCE_Unpositioned)
                        && !Source.Actor->IsA(&AZoneInfo::PrivateStaticClass)
                        && (Location - Source.Actor->Location).Size() > Source.Radius)
                        Ambient /= (((Location - Source.Actor->Location).Size() - Source.Radius)
                            / Source.Radius) * RollOff + 1.f;
                    Volume = Clamp(Ambient, MIN_VOLUME, MAX_VOLUME) * SoundVolume;
                    Source.Volume = Volume;
                    if (Device.Sources(i).Actor->LightType)
                        Volume = Volume * Device.Sources(i).Actor->LightBrightness / 255.f;
                }
            }
            if (Device.Sources(i).State == SOURCEFADE_In) {
                if (DeltaTime < 1.f)
                    Device.Sources(i).FadeElapsed += DeltaTime;
                if (Device.Sources(i).FadeElapsed >= Device.Sources(i).FadeTime)
                    Device.Sources(i).State = SOURCEFADE_None;
                else
                    Volume *= Device.Sources(i).FadeElapsed / Device.Sources(i).FadeTime;
            }
            if (Device.Sources(i).State == SOURCEFADE_Out) {
                if (DeltaTime < 1.f)
                    Device.Sources(i).FadeElapsed += DeltaTime;
                if (Device.Sources(i).FadeElapsed >= Device.Sources(i).FadeTime) {
                    StopSource(i);
                    continue;
                }
                Volume *= 1.f - Device.Sources(i).FadeElapsed / Device.Sources(i).FadeTime;
            }
            SetSourceVolume(&Device.Sources(i), Clamp(Volume, MIN_VOLUME, MAX_VOLUME));
            if (!(Device.Sources(i).Flags & SOURCE_Unpositioned)) {
                FLOAT Radius = Device.Sources(i).Radius;
                AActor *Actor = Device.Sources(i).Actor;
                if (!Actor)
                    Actor = Viewport->Actor;
                BYTE Surface;
                FLOAT Through;
                if (GetOcclusion(Through, Surface, Device.Sources(i).Location, Location, Actor)) {
                    FPointRegion SourceRegion = Level->Model->PointRegion(
                        Viewport->Actor->Level, Device.Sources(i).Location);
                    Device.Sources(i).AudibleRadius = Level->GetAttenuation(
                        SourceRegion.ZoneNumber, Region.ZoneNumber, 0.8f) * Radius;
                    Radius *= Through;
                } else {
                    Device.Sources(i).AudibleRadius = Radius;
                }
                Device.Sources(i).NewRadius = Radius;
                DOUBLE Elapsed = Viewport->CurrentTime - Device.Sources(i).RadiusTime;
                if (Elapsed < 1.0) {
                    Radius = (FLOAT)((Radius - Device.Sources(i).OldRadius) * (FLOAT)Elapsed
                                     + Device.Sources(i).OldRadius);
                } else {
                    Device.Sources(i).OldRadius = Radius;
                    Device.Sources(i).RadiusTime = Viewport->CurrentTime;
                }
                Device.SetOcclusion(&Device.Sources(i), Radius / Device.Sources(i).Radius,
                                    (FSoundOcclusion *)&Surfaces[Surface]);
            }
            Device.Sources(i).Priority = GetPriority(Viewport, Device.Sources(i).Location,
                                                     Device.Sources(i).Volume,
                                                     Device.Sources(i).AudibleRadius,
                                                     Device.Sources(i).Flags);
            if (!(Device.Sources(i).Flags & SOURCE_Unpositioned)) {
                FVector Position = Device.Sources(i).Location;
                if (Velocity.Size() > 300.f)
                    Velocity = GMath_Zero;
                Device.SetPosition(&Device.Sources(i), Position, 0);
                Device.SetVelocity(&Device.Sources(i), Velocity, 0);
            }
        }
    }
    ListenerVelocity = GMath_Zero;
    ListenerLocation = Location;
    Device.SetListenerPosition(Location);
    Device.SetListenerOrientation(Front, Up);
    Device.SetListenerVelocity(ListenerVelocity);
    SetI3DL2Listener(Region.Zone->ZoneEffect);
    if (Viewport->CurrentTime < LastHWUpdateTime)
        LastHWUpdateTime = Viewport->CurrentTime;
    if (Viewport->CurrentTime - LastHWUpdateTime >= TimeBetweenHWUpdates * 0.001f) {
        LastHWUpdateTime = Viewport->CurrentTime;
        if (Zoom > 0.f)
            UpdateRadius(Scene);
        Device.CloseUnusedStreams();
    }
    Device.TickVoice();
}
