// emitter.h -- AEmitter
#ifndef CAMPAIGN_PARTICLES_EMITTER_H
#define CAMPAIGN_PARTICLES_EMITTER_H

#include "../actor/actor.h"

class ALight;
class UParticleEmitter;

// Engine.Emitter: 0x34c bytes, 171 virtual functions
class AEmitter : public AActor {
public:
    TArrayNoInit<UParticleEmitter *> Emitters;
    UParticleEmitter *CurrentRenderingEmitter;
    ALight *PerPixelLightsList[4];
    DWORD bDisablePerPixelLights : 1;
    BYTE NoLightBrightness;
    DWORD AutoDestroy : 1;
    DWORD AutoReset : 1;
    DWORD DisableFogging : 1;
    FRangeVector GlobalOffsetRange;
    FRange TimeTillResetRange;
    DWORD bUsePointLuminosity : 1;
    FLOAT InitialPointLuminosity;
    DWORD bDynamicallySpawned : 1;
    INT Initialized;
    FBox BoundingBox;
    FLOAT EmitterRadius;
    FLOAT EmitterHeight;
    DWORD ActorForcesEnabled : 1;
    FVector GlobalOffset;
    FLOAT TimeTillReset;
    DWORD UseParticleProjectors : 1;
    DWORD DeleteParticleEmitters : 1;
    DWORD bUseSynchedRand : 1;

    virtual ~AEmitter() { ConditionalDestroy(); }
    virtual void VirtualSlot166();  // 166
    virtual void VirtualSlot167();  // 167
    virtual void VirtualSlot168();  // 168
    virtual void VirtualSlot169(INT);  // 169
    virtual void VirtualSlot170();  // 170

    // Functions that scripts call.
    void execKill(FFrame &Stack, void *const Result);
    void execReset(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AEmitter, L"Engine")
};

#endif // CAMPAIGN_PARTICLES_EMITTER_H
