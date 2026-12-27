// uniaudio_effects.cpp -- volumes, occlusion, zoom and other settings of the UNIAudio subsystem
#include "uniaudio_scene.h"
#include "i3dl2_listener.h"
#include "leaf_0746e0.h"
#include "sound_device_source_levels.inl"
#include "uniaudio_listener.h"
#include "../actor/actor_types.h"
#include "../collision/level_trace_types.h"
#include "../lib/directx/directsound_guids.h"
#include "../materials/material.h"
#include "../math/core_math_functions.h"

extern "C" {
double pow(double X, double Y);
double sqrt(double X);
}

class UModel {
public:
    FPointRegion PointRegion(AZoneInfo *Zone, const FVector &Location) const;
};

class ULevel {
public:
    UBOOL SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                          const FVector &Start, DWORD TraceFlags, const FVector &Extent);

    BYTE    unk_0[0x13c];
    UModel *Model;                          // +0x13c
    BYTE    unk_140[0x3928];
    BYTE    ZoneDistance[64][64];           // +0x3a68, guess: the zones between two zones
};

// A trace result whose last members start at zero, as the original's default constructor has it.
struct FSoundTrace : public FCheckResult {
    FSoundTrace()
    {
        Material = 0;
        Field30 = 0;
        bNonBlocking = 0;
    }
};

template<class T> inline T Min(const T A, const T B)
{
    return A <= B ? A : B;
}

class USkeletalMesh {
public:
    static UClass PrivateStaticClass;
};

// A material, as the class test in d3d/leaf_0746e0.cpp sees it. One that passes the test
// changes another material, which has the surface type.
struct FSurfaceMaterial : public UnkType_746e0_Object {
    BYTE              unk_28[0x20];
    BYTE              SurfaceType;      // +0x48
    FSurfaceMaterial *Material;         // +0x4c
};

inline UBOOL IsModifier(FSurfaceMaterial *Object)
{
    for (UnkType_746e0_Class *Class = Object->unk_24; Class; Class = Class->unk_28) {
        if (Class == &Unk_10cc3638)
            return 1;
    }
    return 0;
}

// Returns the material if its class chain reaches Unk_10cc3638, else 0. The link kept the first
// call to it below, the function at RVA 0x746e0, and expanded the second.
inline FSurfaceMaterial *CastModifier(FSurfaceMaterial *Object)
{
    return Object && IsModifier(Object) ? Object : 0;
}

#define NO_SURFACE 255

// Engine.ZoneInfo, as far as the subsystem reads it.
class AZoneInfo {
public:
    BYTE            unk_0[0x32c];
    UI3DL2Listener *ZoneEffect;
};

#define ENVIRONMENT_PSYCHOTIC 25

inline void *operator new(size_t Size) { return GMalloc->Malloc(Size, L"new"); }

// UUNIAudioSubsystem::GetViewport
UViewport *UUNIAudioSubsystem::GetViewport()
{
    return Viewport;
}

// UUNIAudioSubsystem::GetCurrentMusic
USound *UUNIAudioSubsystem::GetCurrentMusic()
{
    if (MusicSource != 0)
        return Device.Sources(MusicSource - 1).Sound;
    return 0;
}

// UUNIAudioSubsystem::GetZoomFactor
FLOAT UUNIAudioSubsystem::GetZoomFactor(FSceneNode *SceneNode, const FVector &Location)
{
    FPlane Screen = SceneNode->Project(Location);
    FVector View = SceneNode->ScreenToCamera.TransformFPlane(FPlane(Screen, 1.f));
    FLOAT Factor = Min<FLOAT>(Screen.W > 0.f
        ? sqrt(View.X * View.X + View.Y * View.Y) * (112.5 / Viewport->Actor->FovAngle) : 1.0, 1.f);
    return (3.f - Factor * 3.9f) * Zoom + 1.f;
}

// UUNIAudioSubsystem::UpdateRadius
void UUNIAudioSubsystem::UpdateRadius(FSceneNode *SceneNode)
{
    UBOOL bOwnNode = 0;
    if (!SceneNode) {
        if (!Viewport || !Viewport->Actor)
            return;
        AActor *ViewActor = Viewport->Actor;
        FVector ViewLocation = ViewActor->Location;
        FRotator ViewRotation = ViewActor->Rotation;
        bOwnNode = 1;
        Viewport->Actor->GetPlayerView(ViewActor, ViewLocation, ViewRotation, 1);
        SceneNode = new FPlayerSceneNode(Viewport, &Viewport->RenderTarget, ViewActor, ViewActor,
                                         Viewport->Actor->FovAngle);
    }
    for (INT i = 0; i < Device.Sources.Num(); i++) {
        FSoundSource &Source = Device.Sources(i);
        if (Source.SlotId && !(Source.Flags & SOURCE_Unpositioned)) {
            Source.Radius = Device.Sources(i).BaseRadius
                * GetZoomFactor(SceneNode, Device.Sources(i).Location);
            if (UseEAX)
                Device.SetDistances(&Device.Sources(i), Device.Sources(i).Radius, MAX_DISTANCE,
                                    DS3D_DEFERRED);
        }
    }
    if (bOwnNode && SceneNode)
        delete SceneNode;
}

// UUNIAudioSubsystem::SetWeirdSounds: lowers the pitch of every sound and distorts the effect.
void UUNIAudioSubsystem::SetWeirdEffect(FLOAT Amount)
{
    WeirdSounds = 1.0 - Amount * 0.6;
    if (ListenerRegion.Zone)
        Device.SetWeirdEffect(ListenerRegion.Zone->ZoneEffect, Amount);
}

// UUNIAudioSubsystem::UpdateMusicVolume
void UUNIAudioSubsystem::UpdateMusicVolume()
{
    if (CurrentMusic && MusicVolume > 0.f)
        PlayMusic(CurrentMusic, 0.f);
    for (INT i = 0; i < Device.Sources.Num(); i++) {
        if (Device.Sources(i).Flags & SOURCE_Music) {
            Device.Sources(i).Volume = Clamp(MusicVolume, MIN_VOLUME, MAX_VOLUME);
            Device.SetVolume(&Device.Sources(i), Device.Sources(i).Volume);
        }
    }
}

// UUNIAudioSubsystem::ChooseBySurface
USound *UUNIAudioSubsystem::ChooseBySurface(USound *Sound, AActor *Actor, FVector Location)
{
    INT Surface = 0;
    if (Device.ForcedSurface == NO_SURFACE) {
        FCheckResult Hit(1.f);
        if (Actor) {
            FVector Down(0.f, 0.f, -1.5f);
            if (!Actor->Mesh || !Actor->Mesh->IsA(&USkeletalMesh::PrivateStaticClass)) {
                FCoords Coords = GMath.UnitCoords / Actor->Rotation;
                Down = -Coords.XAxis;
            }
            Actor->XLevel->SingleLineCheck(Hit, Actor, Location + Down * 100.f,
                                           Location - Down * 10.f, 0x1297, GMath_Zero);
            if (Hit.Material && Hit.Primitive) {
                FSurfaceMaterial *Material = (FSurfaceMaterial *)Hit.Material;
                FSurfaceMaterial *Modifier = CastModifier(Material);
                while (Modifier) {
                    Material = Modifier->Material;
                    Modifier = CastModifier(Material);
                }
                Surface = Material->SurfaceType;
            }
        }
    } else {
        Surface = Device.ForcedSurface;
        Device.ForcedSurface = NO_SURFACE;
    }
    INT i;
    for (i = 0; i < Sound->Sounds.Num(); i++) {
        if (Surface == Sound->Choices(i))
            return Sound->Sounds(i);
    }
    for (i = 0; i < Sound->Sounds.Num(); i++) {
        if (Sound->Choices(i) == 0)
            return Sound->Sounds(i);
    }
    return 0;
}

// UUNIAudioSubsystem::GetOcclusion
UBOOL UUNIAudioSubsystem::GetOcclusion(BYTE &Surface, FLOAT &Volume, AActor *Actor,
                                       FVector Location, FVector Listener)
{
    FSoundTrace Near, Far;
    if (Actor->unk_2e5 == 1) {
        Volume = 1.f;
        Surface = 1;
        return 0;
    }
    ULevel *XLevel = Actor->XLevel;
    if (!XLevel->SingleLineCheck(Near, Actor, Location, Listener, 0x1286, GMath_Zero)) {
        Actor->XLevel->SingleLineCheck(Far, Actor, Listener, Location, 0x1286, GMath_Zero);
        FVector Delta = Far.Location - Near.Location;
        FLOAT Thickness;
        Volume = Thickness = sqrt(Delta.X * Delta.X + Delta.Y * Delta.Y + Delta.Z * Delta.Z)
            * (1.0 / 700.0);
        Volume = 2.f - Thickness;
        if (Near.Material)
            Surface = Near.Material->OcclusionType;
        else
            Surface = 0;
        BYTE FarSurface = Far.Material ? Far.Material->OcclusionType : 0;
        if (Surfaces[FarSurface].Volume < Surfaces[Surface].Volume)
            Surface = FarSurface;
        Volume *= Surfaces[Surface].Volume;
        FPointRegion NearRegion = Actor->XLevel->Model->PointRegion(
            (AZoneInfo *)Viewport->Actor->Level, Near.Location);
        FPointRegion FarRegion = Actor->XLevel->Model->PointRegion(
            (AZoneInfo *)Viewport->Actor->Level, Far.Location);
        if (FarRegion.ZoneNumber) {
            INT Distance = Actor->XLevel->ZoneDistance[NearRegion.ZoneNumber][FarRegion.ZoneNumber];
            Volume = Min(1.f, (FLOAT)pow(0.95f, Distance * Distance) * Volume * 1.5f);
            if (NearRegion.ZoneNumber == FarRegion.ZoneNumber)
                Volume += (1.f - Volume) * 0.5f;
            return 1;
        }
    }
    Volume = 1.f;
    Surface = 1;
    return 0;
}

// UUNIAudioSubsystem::GetSoundVolume
FLOAT UUNIAudioSubsystem::GetSoundVolume()
{
    if (MuteState == 0)
        return SoundVolume;
    return TargetSoundVolume;
}

// UUNIAudioSubsystem::IsEAXEnabled
UBOOL UUNIAudioSubsystem::isEAXEnabled()
{
    return Device.EAX != 0;
}

// UUNIAudioSubsystem::GetVoiceVolume
FLOAT UUNIAudioSubsystem::GetVoiceChatVolume()
{
    return Device.VoiceVolume;
}

// UUNIAudioSubsystem::SetSoundVolume
void UUNIAudioSubsystem::SetSoundVolume(FLOAT Volume)
{
    TargetSoundVolume = SoundVolume = Clamp(Volume, MIN_VOLUME, MAX_VOLUME);
}

// UUNIAudioSubsystem::GetMusicVolume
FLOAT UUNIAudioSubsystem::GetMusicVolume()
{
    if (MuteState == 0)
        return MusicVolume;
    return TargetMusicVolume;
}

// UUNIAudioSubsystem::SetMusicVolume
void UUNIAudioSubsystem::SetMusicVolume(FLOAT Volume)
{
    MusicVolume = Clamp(Volume, MIN_VOLUME, MAX_VOLUME);
    if (CurrentMusic && MusicVolume > 0.f)
        PlayMusic(CurrentMusic, 0.f);
    for (INT i = 0; i < Device.Sources.Num(); i++) {
        if (Device.Sources(i).Flags & SOURCE_Music)
            Device.Sources(i).Volume = MusicVolume;
    }
    TargetMusicVolume = MusicVolume;
}

// UUNIAudioSubsystem::GetAmbientVolume
FLOAT UUNIAudioSubsystem::GetAmbientVolume()
{
    return AmbientVolume;
}

// UUNIAudioSubsystem::SetAmbientVolume
void UUNIAudioSubsystem::SetAmbientVolume(FLOAT Volume)
{
    AmbientVolume = Clamp(Volume, MIN_VOLUME, MAX_VOLUME);
}

// UUNIAudioSubsystem::SetVoiceChatterId
void UUNIAudioSubsystem::SetVoiceChatterId(BYTE Id)
{
    Device.ChatterId = Id;
}

// UUNIAudioSubsystem::IsVoiceChatter
UBOOL UUNIAudioSubsystem::IsVoiceChatter(BYTE Id)
{
    for (INT i = 0; i < Device.Chatters.Num(); i++) {
        if (Device.Chatters(i).ChatterId == Id)
            return Device.Chatters(i).bOpen;
    }
    return 0;
}

// UUNIAudioSubsystem::Mute
void UUNIAudioSubsystem::Mute()
{
    if (MuteState != MUTE_FadingIn) {
        MusicVolume = TargetMusicVolume;
        SoundVolume = MIN_VOLUME;
        for (INT i = 0; i < Device.Sources.Num(); i++) {
            if (Device.Sources(i).Flags & SOURCE_Music)
                Device.Sources(i).Volume = MusicVolume;
        }
        MuteState = MUTE_FadingIn;
    }
}

// UUNIAudioSubsystem::FadeOut
void UUNIAudioSubsystem::FadeOut()
{
    if (MuteState != MUTE_FadingOut)
        MuteState = MUTE_FadingOut;
}

// UUNIAudioSubsystem::SetSwitch: the surface that the next sound with a choice by surface takes.
void UUNIAudioSubsystem::SetSwitch(BYTE Surface)
{
    Device.ForcedSurface = Surface;
}

// UUNIAudioSubsystem::IsLowQualitySound
UBOOL UUNIAudioSubsystem::IsLowQualitySound()
{
    return LowQualitySound;
}

// FSoundDevice::SetWeirdEffect: blends from the zone's effect, or a neutral one, to a strange one.
void FSoundDevice::SetWeirdEffect(UI3DL2Listener *Effect, FLOAT Amount)
{
    if (!EAX)
        return;
    FListenerProperties Weird;
    Weird.Environment = ENVIRONMENT_PSYCHOTIC;
    Weird.EnvironmentSize = 1.f;
    Weird.EnvironmentDiffusion = 0.5f;
    Weird.Room = -1000;
    Weird.RoomHF = -151;
    Weird.RoomLF = 0;
    Weird.DecayTime = 7.56f;
    Weird.DecayHFRatio = 0.91f;
    Weird.DecayLFRatio = 1.f;
    Weird.Reflections = -626;
    Weird.ReflectionsDelay = 0.02f;
    Weird.ReflectionsPan.X = 0.f;
    Weird.ReflectionsPan.Y = 0.f;
    Weird.ReflectionsPan.Z = 0.f;
    Weird.Reverb = 774;
    Weird.ReverbDelay = 0.03f;
    Weird.ReverbPan.X = 0.f;
    Weird.ReverbPan.Y = 0.f;
    Weird.ReverbPan.Z = 0.f;
    Weird.EchoTime = 0.25f;
    Weird.EchoDepth = 0.f;
    Weird.ModulationTime = 0.25f;
    Weird.ModulationDepth = 0.f;
    Weird.AirAbsorptionHF = -5.f;
    Weird.HFReference = 5000.f;
    Weird.LFReference = 250.f;
    Weird.RoomRolloffFactor = 0.1f;
    Weird.Flags = 0x3f;

    FListenerProperties Current;
    if (!Effect) {
        FListenerProperties Neutral;
        Neutral.Environment = 0;
        Neutral.EnvironmentSize = 42.5f;
        Neutral.EnvironmentDiffusion = 0.21f;
        Neutral.Room = -1000;
        Neutral.RoomHF = -2000;
        Neutral.RoomLF = 0;
        Neutral.DecayTime = 1.49f;
        Neutral.DecayHFRatio = 0.5f;
        Neutral.DecayLFRatio = 1.f;
        Neutral.Reflections = -2466;
        Neutral.ReflectionsDelay = 0.179f;
        Neutral.ReflectionsPan.X = 0.f;
        Neutral.ReflectionsPan.Y = 0.f;
        Neutral.ReflectionsPan.Z = 0.f;
        Neutral.Reverb = -1927;
        Neutral.ReverbDelay = 0.1f;
        Neutral.ReverbPan.X = 0.f;
        Neutral.ReverbPan.Y = 0.f;
        Neutral.ReverbPan.Z = 0.f;
        Neutral.EchoTime = 0.25f;
        Neutral.EchoDepth = 0.f;
        Neutral.ModulationTime = 0.25f;
        Neutral.ModulationDepth = 0.f;
        Neutral.AirAbsorptionHF = -5.f;
        Neutral.HFReference = 5000.f;
        Neutral.LFReference = 250.f;
        Neutral.RoomRolloffFactor = 0.1f;
        Neutral.Flags = 0x3f;
        Current = Neutral;
    } else {
        DWORD Flags = 0;
        if (Effect->bDecayTimeScale)
            Flags |= LISTENER_DecayTimeScale;
        if (Effect->bReflectionsScale)
            Flags |= LISTENER_ReflectionsScale;
        if (Effect->bReflectionsDelayScale)
            Flags |= LISTENER_ReflectionsDelayScale;
        if (Effect->bReverbScale)
            Flags |= LISTENER_ReverbScale;
        if (Effect->bReverbDelayScale)
            Flags |= LISTENER_ReverbDelayScale;
        if (Effect->bReverbDelayScale)
            Flags |= LISTENER_ReverbDelayScale;
        if (Effect->bEchoTimeScale)
            Flags |= LISTENER_EchoTimeScale;
        if (Effect->bModulationTimeScale)
            Flags |= LISTENER_ModulationTimeScale;
        if (Effect->bDecayHFLimit)
            Flags |= LISTENER_DecayHFLimit;
        Current.Environment = 0;
        Current.EnvironmentSize = Effect->EnvironmentSize;
        Current.EnvironmentDiffusion = Effect->EnvironmentDiffusion;
        Current.Room = Effect->Room;
        Current.RoomHF = Effect->RoomHF;
        Current.RoomLF = Effect->RoomLF;
        Current.RoomRolloffFactor = Max(0.1f, Effect->RoomRolloffFactor);
        Current.DecayTime = Effect->DecayTime;
        Current.DecayHFRatio = Effect->DecayHFRatio;
        Current.DecayLFRatio = Effect->DecayLFRatio;
        Current.Reflections = Effect->Reflections;
        Current.ReflectionsDelay = Effect->ReflectionsDelay;
        Current.ReflectionsPan = Effect->ReflectionsPan;
        Current.Reverb = Effect->Reverb;
        Current.ReverbDelay = Effect->ReverbDelay;
        Current.ReverbPan = Effect->ReverbPan;
        Current.EchoTime = Effect->EchoTime;
        Current.EchoDepth = Effect->EchoDepth;
        Current.ModulationTime = Effect->ModulationTime;
        Current.ModulationDepth = Effect->ModulationDepth;
        Current.AirAbsorptionHF = Effect->AirAbsorptionHF;
        Current.HFReference = Effect->HFReference;
        Current.LFReference = Effect->LFReference;
        Current.Flags = Flags;
    }
    FListenerProperties Properties;
    InterpolateListener(Current, Weird, Amount, Properties);
    EAX->Set(DSPROPSETID_EAX30_ListenerProperties, LISTENER_AllParameters, 0, 0, &Properties,
             sizeof(Properties));
}

// Scaffolding for the link, not part of the units.
void Driver_MusicVolume(UUNIAudioSubsystem *Audio)
{
    Audio->UpdateMusicVolume();
    Audio->UpdateMusicVolume();
}

INT Driver_Occlusion(UUNIAudioSubsystem *Audio, AActor *Actor, BYTE &Surface, FLOAT &Volume)
{
    return Audio->GetOcclusion(Surface, Volume, Actor, Actor->Location, Audio->ListenerLocation)
        + Audio->GetOcclusion(Surface, Volume, Actor, Audio->ListenerLocation, Actor->Location);
}

USound *&(TArray<USound *>::*GSurfaceSoundAt)(INT) = &TArray<USound *>::operator();
void Driver_Surface(UUNIAudioSubsystem *Audio, USound *Sound, AActor *Actor)
{
    Sound = Audio->ChooseBySurface(Sound, Actor, Actor->Location);
    Actor->AmbientSound = Audio->ChooseBySurface(Sound, Actor, Actor->Location);
}
