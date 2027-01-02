// emitter_actor.cpp -- setting up, drawing and resetting an emitter actor and the particle emitters
// it holds
#include "emitter_views.h"
#include "particle_emitter.h"
#include "random_ranges.h"
#include "../level/level.h"
#include "../softbody/wind_maker.h"
#include "../render/vertex_streams.h"

extern UBOOL GIsEditor;

// The lights that fall on an emitter, in six lists. The names are invented.
struct FDynamicLightLink {
    ALight **Light;             // 0x0, a dynamic light starts with its actor
    FDynamicLightLink *Next;    // 0x4
};

struct FEmitterLights {
    FDynamicLightLink *Lists[6];
};

// AEmitter::PostBeginPlay: keeps how much light falls on it at the start. The name is that of the
// slot of AActor.
void AEmitter::PostBeginPlay()
{
    AActor::PostBeginPlay();
    if (bUsePointLuminosity)
        InitialPointLuminosity = XLevel->GetLuminosity(Location, 0, 0);
}

// HoldsLight: whether a light is one of four. The name is invented.
inline UBOOL HoldsLight(ALight **Lights, ALight *Light)
{
    for (INT i = 0; i < 4; i++) {
        if (Lights[i] == Light)
            return 1;
    }
    return 0;
}

// AEmitter::RemovePerPixelLights: takes the lights that light it per pixel out of the lists. The
// name is invented.
void AEmitter::RemovePerPixelLights(FEmitterLights *Lights)
{
    if (!Lights)
        return;
    FDynamicLightLink **Heads[6] = {
        &Lights->Lists[0], &Lights->Lists[1], &Lights->Lists[2],
        &Lights->Lists[3], &Lights->Lists[4], &Lights->Lists[5]
    };
    ALight **PerPixelLights = GetPerPixelLightList(true);
    for (INT i = 0; i < 6; i++) {
        FDynamicLightLink **Link = Heads[i];
        while (*Link) {
            if (!HoldsLight(PerPixelLights, *(*Link)->Light))
                *Link = (*Link)->Next;
            else
                Link = &(*Link)->Next;
        }
    }
}

// AEmitter::PostLoad: an emitter of a package with cache identifiers counts as set up. Its particle
// emitters take over whether they draw from the recorded random numbers.
void AEmitter::PostLoad()
{
    AActor::PostLoad();
    if (GSaveCacheIds)
        Initialized = 1;
    for (INT i = 0; i < Emitters.Num(); i++) {
        if (Emitters(i))
            Emitters(i)->bUseSynchedRand = bUseSynchedRand;
    }
}

// RandomValue: a random value within a range, from the recorded sequence when asked for. The name
// is invented.
static FLOAT RandomValue(const FRange &Range, UBOOL bSynched)
{
    if (bSynched)
        return Range.GetSynchedRand();
    return Range.GetRand();
}

// AEmitter::Spawned: an emitter that the game spawns destroys its particle emitters itself
void AEmitter::Spawned()
{
    if (!GIsEditor) {
        DeleteParticleEmitters = 1;
        bDynamicallySpawned = 1;
    }
}

// AEmitter::PostScriptDestroyed: deletes its particle emitters
void AEmitter::PostScriptDestroyed()
{
    for (INT i = 0; i < Emitters.Num(); i++) {
        delete Emitters(i);
        Emitters(i) = 0;
    }
    AActor::PostScriptDestroyed();
}

// AEmitter::execReset: the script's door to starting every particle emitter again
void AEmitter::execReset(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    for (INT i = 0; i < Emitters.Num(); i++) {
        Emitters(i)->Disabled = 0;
        Emitters(i)->Reset();
    }
}

// AEmitter::VirtualSlot111: takes over from its particle emitters in which passes they are drawn
void AEmitter::VirtualSlot111()
{
    for (INT i = 0; i < Emitters.Num(); i++) {
        UParticleEmitter *Emitter = Emitters(i);
        if (Emitter) {
            bHasOpaqueRenderPass = Emitter->VirtualSlot33();
            bHasTransparentRenderPass = Emitter->VirtualSlot34();
            bHasGlowRenderPass = Emitter->VirtualSlot35();
        }
    }
}

// AEmitter::ResetEmitters: lets every particle emitter be set up anew. The name is invented.
void AEmitter::ResetEmitters()
{
    Initialized = 0;
    for (INT i = 0; i < Emitters.Num(); i++) {
        UParticleEmitter *Emitter = Emitters(i);
        if (Emitter) {
            Emitter->ActiveParticles = 0;
            Emitter->ParticleIndex = 0;
            Emitter->PostEditChange();
        }
    }
}

// FVector::GetAbsMax: the largest distance from zero of its three parts. The name is taken over
// from Versus.
inline FLOAT FVector::GetAbsMax() const { return Max(Max(Abs(X), Abs(Y)), Abs(Z)); }

// FBox::ExpandBy: a box that is larger by a distance on every side
inline FBox FBox::ExpandBy(FLOAT W) const
{
    return FBox(Min - FVector(W, W, W), Max + FVector(W, W, W));
}

// AEmitter::Initialize: draws its offset and the time until it starts again, then empties its box
void AEmitter::Initialize()
{
    if (!Initialized) {
        TimeTillReset = RandomValue(TimeTillResetRange, bUseSynchedRand);
        if (bUseSynchedRand)
            GlobalOffset = GlobalOffsetRange.GetSynchedRand();
        else
            GlobalOffset = GlobalOffsetRange.GetRand();
        Initialized = 1;
    }
    BoundingBox.Init();
    if (GIsEditor) {
        BoundingBox += Location;
        BoundingBox = BoundingBox.ExpandBy(Abs(DrawScale) * DrawScale3D.GetAbsMax());
    }
}

// FBox::operator+: the box around two boxes
inline FBox FBox::operator+(const FBox &Other) const { return FBox(*this) += Other; }

// AEmitter::Tick: moves the particles of every particle emitter on, lets actors push them, and
// destroys or starts again what has run out
UBOOL AEmitter::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AActor::Tick(DeltaTime, TickType))
        return 0;
    if (!Initialized)
        Initialize();
    if (bDeleteMe || (TickType == TICK_1 && !GIsEditor))
        return 1;

    BoundingBox.Init();
    if (GIsEditor) {
        BoundingBox += Location;
        BoundingBox.ExpandBy(Abs(DrawScale) * DrawScale3D.GetAbsMax());
    }
    UBOOL AllDead = 1;
    UBOOL AllDisabled = 1;
    UBOOL ActorForces = 0;
    UseParticleProjectors = 0;
    for (INT i = 0; i < Emitters.Num(); i++) {
        UParticleEmitter *Emitter = Emitters(i);
        if (!Emitter)
            continue;
        if (Emitter->Disabled) {
            AllDead = 0;
            continue;
        }
        if (Wind)
            Emitter->curVelocity = Emitter->Acceleration + ToWorldDir(Wind->noisedWindBlow);
        Emitter->BoundingBox.IsValid = 0;
        UseParticleProjectors |= Emitter->AcceptsProjectors;
        AllDisabled = 0;
        Emitter->Owner = this;
        if (!Emitter->Initialized)
            Emitter->Initialize(Emitter->MaxParticles);
        Emitter->RealDisableFogging = Emitter->DisableFogging || DisableFogging;

        if (Emitter->InitialDelay != 0.f) {
            Emitter->InitialDelay -= DeltaTime;
            if (Emitter->InitialDelay > 0.f) {
                AllDead = 0;
                continue;
            }
            Emitter->InitialDelay = 0.f;
        }
        Emitter->GlobalOffset = GlobalOffset;

        if (!Emitter->WarmedUp && Emitter->WarmupTicksPerSecond != 0.f
            && Emitter->RelativeWarmupTime != 0.f) {
            FLOAT WarmupTime = Emitter->LifetimeRange.GetCenter() * Emitter->RelativeWarmupTime;
            FLOAT WarmupDelta = 1.f / Emitter->WarmupTicksPerSecond;
            for (INT Step = 0; Step < (INT)(WarmupTime * Emitter->WarmupTicksPerSecond); Step++)
                Emitter->LivingParticles = Emitter->UpdateParticles(WarmupDelta);
            Emitter->WarmedUp = 1;
        }

        if (!Emitter->AllParticlesDead) {
            if (Emitter->Inactive)
                Emitter->InactiveTime += DeltaTime;
            else
                Emitter->InactiveTime = 0.f;
            if (Emitter->SecondsBeforeInactive == 0.f
                || !(Emitter->InactiveTime > Emitter->SecondsBeforeInactive))
                Emitter->LivingParticles = Emitter->UpdateParticles(DeltaTime);
            Emitter->Inactive = 1;
            AllDead = 0;
            ActorForces |= Emitter->UseActorForces;
        } else if (Emitters(i)->AutoReset && !AutoReset) {
            if (Emitters(i)->TimeTillReset - DeltaTime > 0.f) {
                Emitters(i)->TimeTillReset -= DeltaTime;
            } else {
                Emitters(i)->TimeTillReset
                    = RandomValue(Emitters(i)->AutoResetTimeRange, bUseSynchedRand);
                Emitters(i)->Reset();
            }
        } else if (Emitters(i)->AutoDestroy && !AutoDestroy) {
            Emitters(i)->Disabled = 1;
        }

        if (Emitter->BoundingBox.IsValid)
            BoundingBox = BoundingBox + Emitter->BoundingBox;
    }

    if (ActorForces) {
        if (!ActorForcesEnabled)
            SetCollision(1);
        // BUG: the width along Y and the height come from X as well.
        FLOAT ExtentX = Max(Abs(BoundingBox.Min.X - Location.X),
                            Abs(BoundingBox.Max.X - Location.X));
        FLOAT ExtentY = Max(Abs(BoundingBox.Min.X - Location.X),
                            Abs(BoundingBox.Max.X - Location.X));
        FLOAT Height = Max(Abs(BoundingBox.Min.X - Location.X),
                            Abs(BoundingBox.Max.X - Location.X));
        FLOAT Radius = (appSqrt(ExtentX * ExtentX + ExtentY * ExtentY));
        if (Radius > EmitterRadius || Height > EmitterHeight) {
            if (Radius > EmitterRadius)
                EmitterRadius = Radius * 1.2;
            if (Height > EmitterHeight)
                EmitterHeight = Height * 1.2;
            SetCollisionSize(EmitterRadius, EmitterHeight, 0);
        }
        ActorForcesEnabled = 1;
    } else if (ActorForcesEnabled) {
        SetCollision(0);
        ActorForcesEnabled = 0;
    }

    if (!GIsEditor && AllDead && !AllDisabled && Emitters.Num() && AutoDestroy) {
        XLevel->DestroyActor(this, 0);
        return 1;
    }
    if (AllDead && AutoReset && !AutoDestroy) {
        if (TimeTillReset - DeltaTime > 0.f) {
            TimeTillReset -= DeltaTime;
            ClearRenderData();
            return 1;
        }
        TimeTillReset = RandomValue(TimeTillResetRange, bUseSynchedRand);
        if (bUseSynchedRand)
            GlobalOffset = GlobalOffsetRange.GetSynchedRand();
        else
            GlobalOffset = GlobalOffsetRange.GetRand();
        for (INT i = 0; i < Emitters.Num(); i++)
            Emitters(i)->Reset();
    }
    ClearRenderData();
    return 1;
}
