// versus_flicfloc_emitter_spawn.cpp -- a new drop of the rain that drips off a character
#define VERSUS_VECTOR_SCALE_BY_CALLED   // retail calls the copy out of line
#include "versus_flicfloc_emitter_types.h"

extern "C" __declspec(dllimport) int __cdecl rand(void);
extern "C" double __cdecl fmod(double, double);
#pragma intrinsic(fmod)

inline FLOAT appFmod(FLOAT Y, FLOAT X) { return ((FLOAT)fmod((Y), (X))); }

// What a particle's flags and the caller's spawn flags hold. The names are invented.
enum { PARTICLE_Active = 1 };
enum { SPAWN_NoGlobalOffset = 1, SPAWN_NoOwnerLocation = 2 };

// Two bones of a character, the height a drop starts above each when it rains, and how far it may
// lie from the line between them. The names are invented.
struct FDropBones {
    DWORD StartBone;
    DWORD StartHeight;
    DWORD EndBone;
    DWORD EndHeight;
    DWORD Depth;
    DWORD Width;
};
extern FDropBones DropBones[11];                            // RVA 0x347fa0

// UFlicFlocEmitter::SpawnParticle: puts the drop on a random limb of the owner's owner when that
// has a skeletal mesh. The rest follows UParticleEmitter::SpawnParticle.
void UFlicFlocEmitter::SpawnParticle(INT Index, FLOAT SpawnTime, INT Flags, INT SpawnFlags,
                                     const FVector &LocalLocationOffset)
{
    if (!MaxParticles || !Owner || KillPending || LifetimeRange.Max <= 0.0f)
        return;

    FParticle &Particle = Particles(Index);
    Particle.Location = StartLocationOffset;
    Particle.Velocity = StartVelocityRange.GetRand();
    Particle.Location += StartLocationRange.GetRand();
    Particle.ColorMultiplier = GHSVWhite;

    AActor *Wearer = Owner->Owner;
    TArray<FVector> BoneLines;
    if (Wearer && !Wearer->bDeleteMe) {
        UMesh *Mesh = Wearer->Mesh;
        if (Mesh && Mesh->IsA(&USkeletalMesh::PrivateStaticClass)) {
            USkeletalMeshInstance *Instance =
                (USkeletalMeshInstance *)Mesh->MeshGetInstance(Wearer);
            if (Instance->GetBoneLines(Wearer, 0, BoneLines)) {
                INT Limb = rand() % 11;
                FCoords Coords = GMath.UnitCoords / Wearer->Rotation;
                FVector StartOffset(0.0f, 0.0f, bInRainMode ? DropBones[Limb].StartHeight : 0);
                FVector Start = Instance->GetBoneCoords(DropBones[Limb].StartBone, 0).Origin
                                + StartOffset;
                FVector EndOffset(0.0f, 0.0f, bInRainMode ? DropBones[Limb].EndHeight : 0);
                FVector End = Instance->GetBoneCoords(DropBones[Limb].EndBone, 0).Origin
                              + EndOffset;
                Particle.Location = Start + (End - Start) * appFrand()
                    + Coords.XAxis * (appFrand() * DropBones[Limb].Depth
                                      - DropBones[Limb].Depth * 0.5f)
                    + Coords.YAxis * (appFrand() * DropBones[Limb].Width
                                      - DropBones[Limb].Width * 0.5f);
                if (!bInRainMode) {
                    Particle.Velocity.X = Owner->Owner->Velocity.X;
                    Particle.Velocity.Y = Owner->Owner->Velocity.Y;
                }
            }
        }
    }

    OtherIndex++;
    if (AddLocationFromOtherEmitter >= 0) {
        UParticleEmitter *Other = Owner->Emitters(AddLocationFromOtherEmitter);
        if (Other->ActiveParticles > 0)
            Particle.Location += Other->Particles(OtherIndex % Other->ActiveParticles).Location
                                 - Owner->Location;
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
    Particle.Time = SpawnTime + InitialTimeRange.GetRand();
    Particle.HitCount = 0;
    Particle.Flags = Flags | PARTICLE_Active;
    Particle.Mass = StartMassRange.GetRand();
    Particle.StartSize = StartSizeRange.GetRand();
    if (UniformSize) {
        Particle.StartSize.Y = Particle.StartSize.X;
        Particle.StartSize.Z = Particle.StartSize.X;
    }
    Particle.Size = Particle.StartSize;
    Particle.Velocity += Acceleration * SpawnTime;
    Particle.VelocityMultiplier = GHSVWhite;
    Particle.RevolutionsMultiplier = GHSVWhite;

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

    if (GetVelocityDirectionFrom) {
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
            Particle.Velocity += AddVelocityMultiplierRange.GetRand()
                * Other->Particles(OtherIndex % Other->ActiveParticles).Velocity;
    }

    Particle.Location += Particle.Velocity * SpawnTime;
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
            Particle.Subdivision = (INT)(SubdivisionStart
                                         + appFrand() * (SubdivisionEnd - SubdivisionStart));
        else
            Particle.Subdivision = (INT)(appFrand() * TextureVSubdivisions * TextureUSubdivisions);
    } else {
        Particle.Subdivision = -1;
    }

    if (Particle.Time > Particle.MaxLifetime && Particle.MaxLifetime != 0.0f)
        SpawnParticle(Index, appFmod(Particle.Time, Particle.MaxLifetime), 0, 0, GMath_Zero);

    if (SpawningSound && Owner->GetLevel()->Engine->Audio && Sounds.Num()) {
        INT Random = 0;
        switch (SpawningSound) {
        case PTSC_LinearGlobal:
        case PTSC_LinearLocal:
            Random = CurrentSpawningSoundIndex++;
            break;
        case PTSC_Random:
            Random = (INT)(appSRand() * 1000.0f);
            break;
        }
        FLOAT Count = SpawningSoundIndex.Size() != 0.0f ? SpawningSoundIndex.Size() + 1.0f
                                                       : Sounds.Num();
        INT SoundIndex = (INT)SpawningSoundIndex.GetMin() + Random % (INT)Count;
        SoundIndex = Clamp(SoundIndex, 0, Sounds.Num() - 1);
        if (appSRand() <= SpawningSoundProbability.GetRand()
                              * Sounds(SoundIndex).Probability.GetRand())
            Owner->GetLevel()->Engine->Audio->PlaySound(
                Owner, 0, Sounds(SoundIndex).Sound, Particle.Location,
                Sounds(SoundIndex).Volume.GetRand() * Owner->TransientSoundVolume,
                Sounds(SoundIndex).Radius.GetRand(), Sounds(SoundIndex).Pitch.GetRand(), 0x40,
                0.0f, 0.0f, -1);
    }
    AllParticlesDead = 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_SpawnParticle(UFlicFlocEmitter *Emitter, INT Index, FLOAT SpawnTime,
                          const FVector &Offset)
{
    Escape(&GMalloc);
    Escape(&GMath);
    Escape((void *)&GMath_Zero);
    Escape((void *)&GHSVWhite);
    Emitter->UFlicFlocEmitter::SpawnParticle(Index, SpawnTime, 0, 0, Offset);
    Emitter->UFlicFlocEmitter::SpawnParticle(Index + 1, SpawnTime, 0, 0, Offset);
}
