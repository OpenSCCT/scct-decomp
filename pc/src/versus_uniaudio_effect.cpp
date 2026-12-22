// versus_uniaudio_effect.cpp -- handing a zone's reverberation effect to the EAX listener
#include "versus_uniaudio_subsystem.h"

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

enum EListenerProperty {
    LISTENER_AllParameters = 1
};

enum EListenerFlags {
    LISTENER_DecayTimeScale = 0x1,
    LISTENER_ReflectionsScale = 0x2,
    LISTENER_ReflectionsDelayScale = 0x4,
    LISTENER_ReverbScale = 0x8,
    LISTENER_ReverbDelayScale = 0x10,
    LISTENER_DecayHFLimit = 0x20,
    LISTENER_EchoTimeScale = 0x40,
    LISTENER_ModulationTimeScale = 0x80
};

// The listener's EAX 3 properties, all set at once: 0x70 bytes.
struct FListenerProperties {
    DWORD   Environment;
    FLOAT   EnvironmentSize;
    FLOAT   EnvironmentDiffusion;
    INT     Room;
    INT     RoomHF;
    INT     RoomLF;
    FLOAT   DecayTime;                  // +0x18
    FLOAT   DecayHFRatio;
    FLOAT   DecayLFRatio;
    INT     Reflections;
    FLOAT   ReflectionsDelay;           // +0x28
    FVector ReflectionsPan;
    INT     Reverb;                     // +0x38
    FLOAT   ReverbDelay;
    FVector ReverbPan;
    FLOAT   EchoTime;                   // +0x4c
    FLOAT   EchoDepth;
    FLOAT   ModulationTime;
    FLOAT   ModulationDepth;
    FLOAT   AirAbsorptionHF;            // +0x5c
    FLOAT   HFReference;
    FLOAT   LFReference;
    FLOAT   RoomRolloffFactor;          // +0x68
    DWORD   Flags;                      // LISTENER_ values
};

// FSoundDevice::SetEffect
void FSoundDevice::SetEffect(UI3DL2Listener *Effect)
{
    if (!EAX)
        return;
    if (!Effect) {
        FListenerProperties Properties;
        Properties.Environment = 0;
        Properties.EnvironmentSize = 42.5f;
        Properties.EnvironmentDiffusion = 0.21f;
        Properties.Room = -1000;
        Properties.RoomHF = -2000;
        Properties.RoomLF = 0;
        Properties.DecayTime = 1.49f;
        Properties.DecayHFRatio = 0.5f;
        Properties.DecayLFRatio = 1.f;
        Properties.Reflections = -2466;
        Properties.ReflectionsDelay = 0.179f;
        Properties.ReflectionsPan.X = 0.f;
        Properties.ReflectionsPan.Y = 0.f;
        Properties.ReflectionsPan.Z = 0.f;
        Properties.Reverb = -1927;
        Properties.ReverbDelay = 0.1f;
        Properties.ReverbPan.X = 0.f;
        Properties.ReverbPan.Y = 0.f;
        Properties.ReverbPan.Z = 0.f;
        Properties.EchoTime = 0.25f;
        Properties.EchoDepth = 0.f;
        Properties.ModulationTime = 0.25f;
        Properties.ModulationDepth = 0.f;
        Properties.AirAbsorptionHF = -5.f;
        Properties.HFReference = 5000.f;
        Properties.LFReference = 250.f;
        Properties.RoomRolloffFactor = 0.1f;
        Properties.Flags = 0x3f;
        EAX->Set(DSPROPSETID_EAX30_ListenerProperties, LISTENER_AllParameters, 0, 0, &Properties,
                 sizeof(Properties));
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
        FListenerProperties Properties;
        Properties.Environment = 0;
        Properties.EnvironmentSize = Effect->EnvironmentSize;
        Properties.EnvironmentDiffusion = Effect->EnvironmentDiffusion;
        Properties.Room = Effect->Room;
        Properties.RoomHF = Effect->RoomHF;
        Properties.RoomLF = Effect->RoomLF;
        Properties.RoomRolloffFactor = Max(0.1f, Effect->RoomRolloffFactor);
        Properties.DecayTime = Effect->DecayTime;
        Properties.DecayHFRatio = Effect->DecayHFRatio;
        Properties.DecayLFRatio = Effect->DecayLFRatio;
        Properties.Reflections = Effect->Reflections;
        Properties.ReflectionsDelay = Effect->ReflectionsDelay;
        Properties.ReflectionsPan = Effect->ReflectionsPan;
        Properties.Reverb = Effect->Reverb;
        Properties.ReverbDelay = Effect->ReverbDelay;
        Properties.ReverbPan = Effect->ReverbPan;
        Properties.EchoTime = Effect->EchoTime;
        Properties.EchoDepth = Effect->EchoDepth;
        Properties.ModulationTime = Effect->ModulationTime;
        Properties.ModulationDepth = Effect->ModulationDepth;
        Properties.AirAbsorptionHF = Effect->AirAbsorptionHF;
        Properties.HFReference = Effect->HFReference;
        Properties.LFReference = Effect->LFReference;
        Properties.Flags = Flags;
        EAX->Set(DSPROPSETID_EAX30_ListenerProperties, LISTENER_AllParameters, 0, 0, &Properties,
                 sizeof(Properties));
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_Effect(FSoundDevice *Device, UI3DL2Listener *Effect)
{
    Device->SetEffect(0);
    Device->SetEffect(Effect);
}
