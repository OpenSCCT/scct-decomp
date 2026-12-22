// versus_uniaudio_listener.h -- the properties of the EAX listener
#ifndef VERSUS_UNIAUDIO_LISTENER_H
#define VERSUS_UNIAUDIO_LISTENER_H

#include "versus_uniaudio_subsystem.h"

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

#endif
