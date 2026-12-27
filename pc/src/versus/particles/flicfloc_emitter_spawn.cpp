// flicfloc_emitter_spawn.cpp -- a new drop of the rain that drips off a character

#include "flicfloc_emitter_types.h"
#include "drop_bones.h"
#include "../math/random.h"

extern "C" __declspec(dllimport) int __cdecl rand(void);
extern "C" double __cdecl fmod(double, double);
#pragma intrinsic(fmod)

inline FLOAT appFmod(FLOAT Y, FLOAT X) { return ((FLOAT)fmod((Y), (X))); }

// What a particle's flags and the caller's spawn flags hold. The names are invented.
enum { PARTICLE_Active = 1 };
enum { SPAWN_NoGlobalOffset = 1, SPAWN_NoOwnerLocation = 2 };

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
    Particle.ColorMultiplier = *GMath_One.Vector;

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
    Particle.flags = Flags | PARTICLE_Active;
    Particle.Mass = StartMassRange.GetRand();
    Particle.StartSize = StartSizeRange.GetRand();
    if (UniformSize) {
        Particle.StartSize.Y = Particle.StartSize.X;
        Particle.StartSize.Z = Particle.StartSize.X;
    }
    Particle.Size = Particle.StartSize;
    Particle.Velocity += Acceleration * SpawnTime;
    Particle.VelocityMultiplier = *GMath_One.Vector;
    Particle.RevolutionsMultiplier = *GMath_One.Vector;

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
    Emitter->UFlicFlocEmitter::SpawnParticle(Index, SpawnTime, 0, 0, Offset);
    Emitter->UFlicFlocEmitter::SpawnParticle(Index + 1, SpawnTime, 0, 0, Offset);
}

// Link context: these bodies give the calls their register conventions. Each one is recorded in a
// unit of its own at the RVA given above it.

// The link reads the functions below as context. Other sources record them.

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl atan2(double, double);
extern "C" __declspec(dllimport) double __cdecl floor(double);
#pragma intrinsic(sqrt, atan2)

#define PI (3.1415926535897932f)

inline INT appTrunc(FLOAT Value) { return (INT)Value; }

void ASMTransformPoint(const FCoords &Coords, const FVector &InVector, FVector &OutVector);
void ASMTransformVector(const FCoords &Coords, const FVector &InVector, FVector &OutVector);

inline FVector TransformPointBy(const FVector &V, const FCoords &Coords)
{
    FVector Temp;
    ASMTransformPoint(Coords, V, Temp);
    return Temp;
}

// RVA 0xf430
__declspec(noinline) FLOAT appFrand()
{
    return rand() * (1.0f / 32768.0f);
}

inline INT appFloor(FLOAT Value) { return (INT)floor(Value); }

// RVA 0xf450
__declspec(noinline) FLOAT appSRand()
{
    GSRandSeed = (GSRandSeed * 196314165) + 907633515;
    union { FLOAT f; INT i; } Result;
    Result.i = (*(INT *)&GSRandTemp & 0xff800000) | (GSRandSeed & 0x007fffff);
    return Result.f - appFloor(Result.f);
}

inline FLOAT InlineFrand() { return rand() * (1.0f / 32768.0f); }

// RVA 0xaf020
__declspec(noinline) FLOAT FRange::GetRand() const
{
    return Max + (Min - Max) * InlineFrand();
}

// RVA 0xaf050
__declspec(noinline) FVector FRangeVector::GetRand() const
{
    FLOAT RandomZ = InlineFrand();
    FLOAT RandomY = InlineFrand();
    FLOAT RandomX = InlineFrand();
    return FVector(X.Max + (X.Min - X.Max) * RandomX, Y.Max + (Y.Min - Y.Max) * RandomY,
                   Z.Max + (Z.Min - Z.Max) * RandomZ);
}

// RVA 0xb2a00
__declspec(noinline) inline FLOAT FRange::Size() const
{
    return ::Max(Min, Max) - ::Min(Min, Max);
}

// RVA 0xb2a40
__declspec(noinline) FLOAT FRange::GetMin() const
{
    return ::Min(Min, Max);
}

// RVA 0x40b60
__declspec(noinline) FVector FVector::TransformVectorBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformVector(Coords, *this, Temp);
    return Temp;
}

// RVA 0x500c0
__declspec(noinline) FRotator FVector::Rotation()
{
    FRotator R;
    R.Yaw = appTrunc((FLOAT)atan2(Y, X) * (FLOAT)0xffff / (2.0f * PI));
    R.Pitch = appTrunc((FLOAT)atan2(Z, (FLOAT)sqrt(X * X + Y * Y)) * (FLOAT)0xffff / (2.0f * PI));
    R.Roll = 0;
    return R;
}

// RVA 0x50d30
__declspec(noinline) FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return GMath_Zero;
    FLOAT Scale = 1.0f / (FLOAT)sqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// RVA 0x40ca0
__declspec(noinline) FCoords &FCoords::operator*=(const FCoords &Other)
{
    Origin = TransformPointBy(Origin, Other);
    XAxis = XAxis.TransformVectorBy(Other);
    YAxis = YAxis.TransformVectorBy(Other);
    ZAxis = ZAxis.TransformVectorBy(Other);
    return *this;
}

// RVA 0x40d90
__declspec(noinline) FCoords &FCoords::operator*=(const FRotator &Rot)
{
    FLOAT S, C;
    GMath.SinCos(Rot.Yaw, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(+C, +S, 0.0f), FVector(-S, +C, 0.0f), GMath_UnitZ);
    GMath.SinCos(Rot.Pitch, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(+C, 0.0f, +S), GMath_UnitY, FVector(-S, 0.0f, +C));
    GMath.SinCos(Rot.Roll, &S, &C);
    *this *= FCoords(GMath_Zero, GMath_UnitX, FVector(0.0f, +C, -S), FVector(0.0f, +S, +C));
    return *this;
}

// RVA 0x40f40
__declspec(noinline) FCoords FCoords::operator*(const FRotator &Rot) const
{
    return FCoords(*this) *= Rot;
}

// RVA 0x40ff0
__declspec(noinline) FCoords &FCoords::operator/=(const FRotator &Rot)
{
    FLOAT S, C;
    GMath.SinCos(Rot.Roll, &S, &C);
    *this *= FCoords(GMath_Zero, GMath_UnitX, FVector(0.0f, C, S), FVector(0.0f, -S, C));
    GMath.SinCos(Rot.Pitch, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(C, 0.0f, -S), GMath_UnitY, FVector(S, 0.0f, C));
    GMath.SinCos(Rot.Yaw, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(C, -S, 0.0f), FVector(S, C, 0.0f), GMath_UnitZ);
    return *this;
}

// RVA 0x411a0
__declspec(noinline) FCoords FCoords::operator/(const FRotator &Rot) const
{
    return FCoords(*this) /= Rot;
}
