// i3dl2_listener.h -- Engine.I3DL2Listener, the reverberation of a zone
//
// The members are those of the script package.
#ifndef VERSUS_SOUND_I3DL2_LISTENER_H
#define VERSUS_SOUND_I3DL2_LISTENER_H

#include "../object/object.h"
#include "../math/core_math.h"

// 0x9c bytes, 22 virtual functions
class UI3DL2Listener : public UObject {
public:
    virtual ~UI3DL2Listener();
    virtual void PostEditChange();

    FLOAT   EnvironmentSize;            // 0x28
    FLOAT   EnvironmentDiffusion;
    INT     Room;
    INT     RoomHF;
    INT     RoomLF;
    FLOAT   DecayTime;
    FLOAT   DecayHFRatio;               // 0x40
    FLOAT   DecayLFRatio;
    INT     Reflections;
    FLOAT   ReflectionsDelay;
    FVector ReflectionsPan;             // 0x50
    INT     Reverb;
    FLOAT   ReverbDelay;                // 0x60
    FVector ReverbPan;
    FLOAT   EchoTime;                   // 0x70
    FLOAT   EchoDepth;
    FLOAT   ModulationTime;
    FLOAT   ModulationDepth;
    FLOAT   RoomRolloffFactor;          // 0x80
    FLOAT   AirAbsorptionHF;
    FLOAT   HFReference;
    FLOAT   LFReference;
    DWORD   bDecayTimeScale : 1;        // 0x90
    DWORD   bReflectionsScale : 1;
    DWORD   bReflectionsDelayScale : 1;
    DWORD   bReverbScale : 1;
    DWORD   bReverbDelayScale : 1;
    DWORD   bEchoTimeScale : 1;
    DWORD   bModulationTimeScale : 1;
    DWORD   bDecayHFLimit : 1;
    INT     Environment;                // 0x94
    INT     Updated;                    // 0x98
};

#endif
