// emitter.h -- AEmitter, the actor that owns particle emitters
// Member names, types and offsets are those of the script packages. So are the class sizes.
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// ParticleToWorld.
#ifndef VERSUS_PARTICLES_EMITTER_H
#define VERSUS_PARTICLES_EMITTER_H

#include "../actor/actor.h"

class FRenderInterface;
class FSceneNode;
class UParticleEmitter;
class UParticleMaterial;

// Engine.Emitter, 0x364 bytes
class AEmitter : public AActor {
public:
    virtual ~AEmitter();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual void Spawned();
    virtual void PostScriptDestroyed();
    virtual void Initialize();
    virtual INT CheckForProjectors();
    virtual void VirtualSlot80();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void Render(FDynamicActor *DynamicActor, FSceneNode *SceneNode, void *Lights,
        FRenderInterface *RI);
    FMatrix ParticleToWorld() const;
    void MarkEmittersForDeletion();       // name invented

    // Functions that scripts call.
    void execKill(FFrame &Stack, void *const Result);

    TArrayNoInit<UParticleEmitter *> Emitters;
    BITFIELD AutoDestroy : 1;
    BITFIELD AutoReset : 1;
    FRangeVector GlobalOffsetRange;
    FRange TimeTillResetRange;
    INT Initialized;
    FBox BoundingBox;
    FVector GlobalOffset;
    FLOAT EmitterRadius;
    FLOAT EmitterHeight;
    FLOAT TimeTillReset;
    UParticleMaterial *ParticleMaterial;
    BITFIELD ActorForcesEnabled : 1;
    BITFIELD UseParticleProjectors : 1;
    BITFIELD DeleteParticleEmitters : 1;
    BITFIELD bNetworkTrigger : 1;
};

#endif
