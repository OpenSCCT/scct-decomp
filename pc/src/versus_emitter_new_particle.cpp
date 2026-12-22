// versus_emitter_new_particle.cpp -- bringing one particle of an emitter to life
#include "versus_emitter_new_particle_types.h"

extern "C" double __cdecl fmod(double, double);
#pragma intrinsic(fmod)

FLOAT appFrand();                                           // RVA 0xf430
FLOAT appSRand();                                           // RVA 0xf450

inline INT appTrunc(FLOAT Value) { return (INT)Value; }
inline FLOAT appFmod(FLOAT Y, FLOAT X) { return (FLOAT)fmod(Y, X); }
template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

enum EParticleCoordinateSystem { PTCS_Independent, PTCS_Relative, PTCS_Absolute };
enum EParticleEffectAxis { PTEA_NegativeX, PTEA_PositiveZ };
enum EParticleMeshSpawning { PTMS_None, PTMS_Linear, PTMS_Random };
enum EParticleRotationSource { PTRS_None, PTRS_Actor, PTRS_Offset, PTRS_Normal };
enum EParticleVelocityDirection {
    PTVD_None,
    PTVD_StartPositionAndOwner,
    PTVD_OwnerAndStartPosition,
    PTVD_AddRadial
};
enum EParticleCollisionSound { PTSC_None, PTSC_LinearGlobal, PTSC_LinearLocal, PTSC_Random };

// What a particle's flags and the caller's spawn flags hold. The names are invented.
enum { PARTICLE_Active = 1 };
enum { SPAWN_NoGlobalOffset = 1, SPAWN_NoOwnerLocation = 2 };

struct FStaticMeshVertex {
    FVector Position;
    FVector Normal;
};

class UStaticMesh : public UObject {
public:
    BYTE unk_28[0x60 - 0x28];
    TArray<FStaticMeshVertex> Vertices;
    BYTE unk_6c[0x7c - 0x6c];
    TArray<FColor> Colors;
};

class UAudioSubsystem : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual UBOOL PlaySound(AActor *Actor, INT Id, class USound *Sound, const FVector &Location,
                            FLOAT Volume, FLOAT Radius, FLOAT Pitch, INT Flags, INT unk_9,
                            INT unk_10, INT Bone);          // slot 28
};

class UEngine : public UObject {
public:
    BYTE unk_28[0x34 - 0x28];
    UAudioSubsystem *Audio;
};

class ULevel : public UObject {
public:
    BYTE unk_28[0xf0 - 0x28];
    UEngine *Engine;
};

class AActor : public UObject {
public:
    ULevel *GetLevel() const { return XLevel; }

    BYTE unk_28[0x80 - 0x28];
    FVector Location;
    FVector Velocity;
    BYTE unk_98[0xe0 - 0x98];
    FRotator Rotation;
    BYTE unk_ec[0x1a4 - 0xec];
    ULevel *XLevel;
    BYTE unk_1a8[0x274 - 0x1a8];
    FLOAT TransientSoundVolume;
    BYTE unk_278[0x2f8 - 0x278];
};

class AEmitter : public AActor {
public:
    TArray<UParticleEmitter *> Emitters;
};

// UParticleEmitter::SpawnParticle: resets the particle at Index from the emitter's ranges, offsets
// it by the mesh, emitter or actor it follows, and may play one of the spawning sounds.
void UParticleEmitter::SpawnParticle(INT Index, FLOAT SpawnTime, INT Flags, INT SpawnFlags,
                                     const FVector &LocalLocationOffset)
{
    if (!MaxParticles || !Owner || KillPending || LifetimeRange.Min <= 0.0f)
        return;

    FParticle &Particle = Particles(Index);
    Particle.Location = StartLocationOffset;
    Particle.Velocity = StartVelocityRange.GetRand();
    Particle.Location += StartLocationRange.GetRand();
    Particle.ColorMultiplier = *GHSVWhite;

    if (MeshSpawning != PTMS_None && MeshSpawningStaticMesh) {
        INT LastVertex = MeshSpawningStaticMesh->Vertices.Num() - 1;
        if (LastVertex > 0) {
            INT VertexIndex;
            if (MeshSpawning == PTMS_Linear)
                VertexIndex = CurrentMeshSpawningIndex++;
            else
                VertexIndex = appTrunc(appSRand() * LastVertex);
            VertexIndex %= LastVertex;
            VertexIndex = Clamp(VertexIndex, 0, LastVertex);

            if (SpawnOnlyInDirectionOfNormal) {
                FVector Normal = MeshSpawningStaticMesh->Vertices(VertexIndex).Normal;
                if ((Normal | RealMeshNormal) < 1.0f - 2.0f * MeshNormalThresholdRange.GetRand()) {
                    Particle.Flags &= ~PARTICLE_Active;
                    return;
                }
            }

            FVector MeshScale = MeshScaleRange.GetRand();
            FVector Position = MeshSpawningStaticMesh->Vertices(VertexIndex).Position;
            Particle.Location += UniformMeshScale ? Position * MeshScale.X : Position * MeshScale;

            if (VelocityFromMesh) {
                FVector VelocityScale = VelocityScaleRange.GetRand();
                FVector Normal = MeshSpawningStaticMesh->Vertices(VertexIndex).Normal;
                Particle.Velocity +=
                    UniformVelocityScale ? Normal * VelocityScale.X : Normal * VelocityScale;
            }

            if (UseColorFromMesh) {
                FColor Color = MeshSpawningStaticMesh->Colors(VertexIndex);
                Particle.ColorMultiplier.X = Color.R * (1.0f / 255.0f);
                Particle.ColorMultiplier.Y = Color.G * (1.0f / 255.0f);
                Particle.ColorMultiplier.Z = Color.B * (1.0f / 255.0f);
            }
        }
    }

    OtherIndex++;
    if (AddLocationFromOtherEmitter >= 0) {
        UParticleEmitter *Other = Owner->Emitters(AddLocationFromOtherEmitter);
        if (Other->ActiveParticles > 0)
            Particle.Location += Other->Particles(OtherIndex % Other->ActiveParticles).Location -
                                 Owner->Location;
    }

    switch (UseRotationFrom) {
    case PTRS_Actor: {
        FCoords Coords = GMath.UnitCoords * RotationOffset * Owner->Rotation;
        Particle.Location = Particle.Location.TransformVectorBy(Coords);
        break;
    }
    case PTRS_Offset: {
        FCoords Coords = GMath.UnitCoords * RotationOffset;
        Particle.Location = Particle.Location.TransformVectorBy(Coords);
        break;
    }
    case PTRS_Normal: {
        FRotator Rotation = RotationNormal.Rotation();
        if (EffectAxis == PTEA_PositiveZ)
            Rotation.Pitch -= 16384;
        FCoords Coords = GMath.UnitCoords * Rotation;
        Particle.Location = Particle.Location.TransformVectorBy(Coords);
        break;
    }
    }

    Particle.RevolutionCenter = RevolutionCenterOffsetRange.GetRand();
    Particle.RevolutionsPerSecond = RevolutionsPerSecondRange.GetRand();
    switch (CoordinateSystem) {
    case PTCS_Independent:
        if (!(SpawnFlags & SPAWN_NoOwnerLocation))
            Particle.Location += Owner->Location + SpawnTime * Owner->Velocity;
        Particle.RevolutionCenter += Owner->Location;
        break;
    }
    if (!(SpawnFlags & SPAWN_NoGlobalOffset))
        Particle.Location += GlobalOffset;
    Particle.Location += LocalLocationOffset;
    Particle.OldLocation = Particle.Location;
    Particle.StartLocation = Particle.Location;
    Particle.ColorMultiplier *= ColorMultiplierRange.GetRand();
    Particle.MaxLifetime = LifetimeRange.GetRand();
    Particle.Time = InitialTimeRange.GetRand() + SpawnTime;
    Particle.HitCount = 0;
    Particle.Flags = Flags | PARTICLE_Active;
    Particle.Mass = StartMassRange.GetRand();
    Particle.StartSize = StartSizeRange.GetRand();
    if (UniformSize) {
        Particle.StartSize.Y = Particle.StartSize.X;
        Particle.StartSize.Z = Particle.StartSize.X;
    }
    Particle.Size = Particle.StartSize;
    Particle.Velocity += SpawnTime * Acceleration;
    Particle.VelocityMultiplier = *GHSVWhite;
    Particle.RevolutionsMultiplier = *GHSVWhite;

    switch (UseRotationFrom) {
    case PTRS_Actor: {
        FCoords Coords = GMath.UnitCoords * RotationOffset * Owner->Rotation;
        Particle.Velocity = Particle.Velocity.TransformVectorBy(Coords);
        break;
    }
    case PTRS_Offset: {
        FCoords Coords = GMath.UnitCoords * RotationOffset;
        Particle.Velocity = Particle.Velocity.TransformVectorBy(Coords);
        break;
    }
    case PTRS_Normal: {
        FCoords Coords = GMath.UnitCoords * RotationNormal.Rotation();
        Particle.Velocity = Particle.Velocity.TransformVectorBy(Coords);
        break;
    }
    }

    if (GetVelocityDirectionFrom != PTVD_None) {
        FVector Direction;
        if (CoordinateSystem == PTCS_Relative)
            Direction = Particle.Location.SafeNormal();
        else
            Direction = (Owner->Location - Particle.Location).SafeNormal();
        switch (GetVelocityDirectionFrom) {
        case PTVD_StartPositionAndOwner:
            Particle.Velocity = -Particle.Velocity * Direction;
            break;
        case PTVD_OwnerAndStartPosition:
            Particle.Velocity = Particle.Velocity * Direction;
            break;
        case PTVD_AddRadial:
            Particle.Velocity += StartVelocityRadialRange.GetRand() * Direction;
            break;
        }
    }

    if (AddVelocityFromOtherEmitter >= 0) {
        UParticleEmitter *Other = Owner->Emitters(AddVelocityFromOtherEmitter);
        if (Other->ActiveParticles > 0)
            Particle.Velocity += AddVelocityMultiplierRange.GetRand() *
                                 Other->Particles(OtherIndex % Other->ActiveParticles).Velocity;
    }

    Particle.Location += SpawnTime * Particle.Velocity;
    if (Particle.Mass != 0.0f)
        Particle.Mass = 1.0f / Particle.Mass;

    Particle.StartSpin = StartSpinRange.GetRand();
    Particle.SpinsPerSecond = SpinsPerSecondRange.GetRand();
    if (appFrand() < SpinCCWorCW.X)
        Particle.SpinsPerSecond.X *= -1.0f;
    if (appFrand() < SpinCCWorCW.Y)
        Particle.SpinsPerSecond.Y *= -1.0f;
    if (appFrand() < SpinCCWorCW.Z)
        Particle.SpinsPerSecond.Z *= -1.0f;
    Particle.StartSpin *= 65535.0f;
    Particle.SpinsPerSecond *= 65535.0f;

    if (UseRandomSubdivision) {
        if (SubdivisionEnd)
            Particle.Subdivision = appTrunc(SubdivisionStart +
                                            (SubdivisionEnd - SubdivisionStart) * appFrand());
        else
            Particle.Subdivision = appTrunc(appFrand() * TextureVSubdivisions *
                                            TextureUSubdivisions);
    } else {
        Particle.Subdivision = -1;
    }

    if (Particle.Time > Particle.MaxLifetime && Particle.MaxLifetime != 0.0f)
        SpawnParticle(Index, appFmod(Particle.Time, Particle.MaxLifetime), 0, 0, GMath_Zero);

    if (SpawningSound != PTSC_None && Owner->GetLevel()->Engine->Audio && Sounds.Num()) {
        INT Random = 0;
        switch (SpawningSound) {
        case PTSC_LinearGlobal:
        case PTSC_LinearLocal:
            Random = CurrentSpawningSoundIndex++;
            break;
        case PTSC_Random:
            Random = appTrunc(appSRand() * 1000.0f);
            break;
        }
        FLOAT Count = SpawningSoundIndex.Size() != 0.0f ? SpawningSoundIndex.Size() + 1.0f
                                                        : Sounds.Num();
        INT SoundIndex = appTrunc(SpawningSoundIndex.GetMin()) + Random % appTrunc(Count);
        SoundIndex = Clamp(SoundIndex, 0, Sounds.Num() - 1);
        if (appSRand() <= Sounds(SoundIndex).Probability.GetRand() *
                              SpawningSoundProbability.GetRand())
            Owner->GetLevel()->Engine->Audio->PlaySound(
                Owner, 0, Sounds(SoundIndex).Sound, Particle.Location,
                Sounds(SoundIndex).Volume.GetRand() * Owner->TransientSoundVolume,
                Sounds(SoundIndex).Radius.GetRand(), Sounds(SoundIndex).Pitch.GetRand(), 0x40, 0,
                0, -1);
    }
    AllParticlesDead = 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_SpawnParticle(UParticleEmitter *Emitter, INT Index, FLOAT SpawnTime,
                          const FVector &Offset)
{
    Emitter->UParticleEmitter::SpawnParticle(Index, SpawnTime, 0, 0, Offset);
}
