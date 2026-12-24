// eax_properties.h -- the EAX 2 property sets the sound library uses
#ifndef CAMPAIGN_LIB_DARE_EAX_PROPERTIES_H
#define CAMPAIGN_LIB_DARE_EAX_PROPERTIES_H

#include "direct_sound.h"

// The names are those of the public EAX 2.0 interface; most of them also stand in the program's own error texts.

extern "C" const GUID DSPROPSETID_EAX20_ListenerProperties;
extern "C" const GUID DSPROPSETID_EAX20_BufferProperties;
#define DSPROPSETID_EAX_ListenerProperties DSPROPSETID_EAX20_ListenerProperties
#define DSPROPSETID_EAX_BufferProperties DSPROPSETID_EAX20_BufferProperties

enum DSPROPERTY_EAX_LISTENERPROPERTY {
    DSPROPERTY_EAXLISTENER_IMMEDIATE = 0,
    DSPROPERTY_EAXLISTENER_ALLPARAMETERS = 1
};

enum DSPROPERTY_EAX_BUFFERPROPERTY {
    DSPROPERTY_EAXBUFFER_IMMEDIATE = 0,
    DSPROPERTY_EAXBUFFER_ALLPARAMETERS = 1,
    DSPROPERTY_EAXBUFFER_OBSTRUCTIONPARAMETERS = 2,
    DSPROPERTY_EAXBUFFER_OCCLUSIONPARAMETERS = 3,
    DSPROPERTY_EAXBUFFER_ROOM = 7
};

struct EAXOBSTRUCTIONPROPERTIES {
    long lObstruction;
    float flObstructionLFRatio;
};

struct EAXOCCLUSIONPROPERTIES {
    long lOcclusion;
    float flOcclusionLFRatio;
    float flOcclusionRoomRatio;
    float flOcclusionDirectRatio;
};

struct EAXVECTOR {
    float x;
    float y;
    float z;
};

// The 112 bytes of the later EAX listener set, which the program writes in one piece.
struct EAXLISTENERPROPERTIES {
    unsigned long ulEnvironment;
    float flEnvironmentSize;
    float flEnvironmentDiffusion;
    long lRoom;
    long lRoomHF;
    long lRoomLF;
    float flDecayTime;
    float flDecayHFRatio;
    float flDecayLFRatio;
    long lReflections;
    float flReflectionsDelay;
    EAXVECTOR vReflectionsPan;
    long lReverb;
    float flReverbDelay;
    EAXVECTOR vReverbPan;
    float flEchoTime;
    float flEchoDepth;
    float flModulationTime;
    float flModulationDepth;
    float flAirAbsorptionHF;
    float flHFReference;
    float flLFReference;
    float flRoomRolloffFactor;
    unsigned long ulFlags;
};

#endif
