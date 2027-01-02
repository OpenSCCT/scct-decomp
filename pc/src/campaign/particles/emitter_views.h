// emitter_views.h -- AEmitter with all its virtual functions. Stands in for emitter.h
//
// The names of the functions are those of the Versus functions with the same work, most of them
// invented there.
#ifndef CAMPAIGN_PARTICLES_EMITTER_VIEWS_H
#define CAMPAIGN_PARTICLES_EMITTER_VIEWS_H
#define CAMPAIGN_PARTICLES_EMITTER_H        // the shared header with the same class

#include "../actor/actor.h"

class ALight;
class UParticleEmitter;
class FLevelSceneNode;
class FRenderInterface;
struct FDynamicActor;
struct FEmitterLights;

// VIEW: AEmitter, to be joined with particles/emitter.h
// Engine.Emitter: 0x34c bytes, 171 virtual functions
class AEmitter : public AActor {
public:
    TArrayNoInit<UParticleEmitter *> Emitters;      // 0x2b4
    UParticleEmitter *CurrentRenderingEmitter;      // 0x2c0
    ALight *PerPixelLightsList[4];                  // 0x2c4
    DWORD bDisablePerPixelLights : 1;               // 0x2d4
    BYTE NoLightBrightness;                         // 0x2d8
    DWORD AutoDestroy : 1;                          // 0x2dc
    DWORD AutoReset : 1;
    DWORD DisableFogging : 1;
    FRangeVector GlobalOffsetRange;                 // 0x2e0
    FRange TimeTillResetRange;                      // 0x2f8
    DWORD bUsePointLuminosity : 1;                  // 0x300
    FLOAT InitialPointLuminosity;                   // 0x304
    DWORD bDynamicallySpawned : 1;                  // 0x308
    INT Initialized;                                // 0x30c
    FBox BoundingBox;                               // 0x310
    FLOAT EmitterRadius;                            // 0x32c
    FLOAT EmitterHeight;                            // 0x330
    DWORD ActorForcesEnabled : 1;                   // 0x334
    FVector GlobalOffset;                           // 0x338
    FLOAT TimeTillReset;                            // 0x344
    DWORD UseParticleProjectors : 1;                // 0x348
    DWORD DeleteParticleEmitters : 1;
    DWORD bUseSynchedRand : 1;

    virtual ~AEmitter() { ConditionalDestroy(); }
    virtual void PostLoad();  // 0xa4bf0
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);  // 44: 0xa55b0
    virtual void Spawned();  // 51: 0xa4c90
    virtual void PostScriptDestroyed();  // 61: 0xa4cb0
    virtual void PostBeginPlay();  // 81: 0xa45f0
    virtual void VirtualSlot111();  // 111: 0xa4f80
    virtual void Initialize();  // 166: 0xa5380
    virtual void CheckForProjectors();                                                      // 167
    virtual void Kill();  // 168: 0xa4d00
    virtual void RemovePerPixelLights(FEmitterLights *Lights);  // 169: 0xa4630
    virtual void ResetEmitters();  // 170: 0xa5110

    void Render(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode, void *Projectors,
                FEmitterLights *Lights, FRenderInterface *RI);  // 0xa4e20

    // Functions that scripts call.
    void execKill(FFrame &Stack, void *const Result);
    void execReset(FFrame &Stack, void *const Result);  // 0xa4db0

    DECLARE_LAZY_CLASS_IN(AEmitter, L"Engine")
};

#endif // CAMPAIGN_PARTICLES_EMITTER_VIEWS_H
