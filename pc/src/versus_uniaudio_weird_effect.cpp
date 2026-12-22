// versus_uniaudio_weird_effect.cpp -- distorting what the listener hears
#include "versus_uniaudio_playback.h"
#include "versus_uniaudio_listener.h"

extern const GUID DSPROPSETID_EAX30_ListenerProperties; // RVA 0x2f0bc0

// Engine.I3DL2Listener, the effect of a zone. The members are the script's.
class UI3DL2Listener : public UObject {
public:
    FLOAT   EnvironmentSize;            // +0x28
    FLOAT   EnvironmentDiffusion;
    INT     Room;
    INT     RoomHF;
    INT     RoomLF;
    FLOAT   DecayTime;                  // +0x3c
    FLOAT   DecayHFRatio;
    FLOAT   DecayLFRatio;
    INT     Reflections;
    FLOAT   ReflectionsDelay;           // +0x4c
    FVector ReflectionsPan;
    INT     Reverb;
    FLOAT   ReverbDelay;                // +0x60
    FVector ReverbPan;
    FLOAT   EchoTime;                   // +0x70
    FLOAT   EchoDepth;
    FLOAT   ModulationTime;
    FLOAT   ModulationDepth;
    FLOAT   RoomRolloffFactor;          // +0x80
    FLOAT   AirAbsorptionHF;
    FLOAT   HFReference;
    FLOAT   LFReference;
    DWORD   bDecayTimeScale : 1;        // +0x90
    DWORD   bReflectionsScale : 1;
    DWORD   bReflectionsDelayScale : 1;
    DWORD   bReverbScale : 1;
    DWORD   bReverbDelayScale : 1;
    DWORD   bEchoTimeScale : 1;
    DWORD   bModulationTimeScale : 1;
    DWORD   bDecayHFLimit : 1;
    INT     Environment;                // +0x94
    INT     Updated;
};

// Engine.ZoneInfo, as far as the subsystem reads it.
class AZoneInfo {
public:
    BYTE            unk_0[0x32c];
    UI3DL2Listener *ZoneEffect;
};

#define ENVIRONMENT_PSYCHOTIC 25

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

// UUNIAudioSubsystem::SetWeirdSounds: lowers the pitch of every sound and distorts the effect.
void UUNIAudioSubsystem::SetWeirdSounds(FLOAT Amount)
{
    WeirdSounds = 1.0 - Amount * 0.6;
    if (ListenerRegion.Zone)
        Device.SetWeirdEffect(ListenerRegion.Zone->ZoneEffect, Amount);
}
