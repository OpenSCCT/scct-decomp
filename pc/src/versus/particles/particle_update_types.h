// particle_update_types.h -- Engine.ParticleEmitter as its per-frame update sees it
// Names, types and offsets come from the script classes in the retail packages.
#ifndef VERSUS_PARTICLES_PARTICLE_UPDATE_TYPES_H
#define VERSUS_PARTICLES_PARTICLE_UPDATE_TYPES_H

#include "../build.h"
#include "../object/object_unmerged.h"
#include "../math/core_math.h"

extern "C" __declspec(dllimport) int __cdecl rand(void);
extern "C" __declspec(dllimport) double __cdecl floor(double);
extern "C" double __cdecl fmod(double, double);

inline FLOAT appFrand() { return rand() * (1.0f / 32768.0f); }
inline INT appTrunc(FLOAT Value) { return (INT)Value; }
inline INT appFloor(FLOAT Value) { return appTrunc((FLOAT)floor(Value)); }
// What is left above the next lower whole number; the name is invented.
inline FLOAT appFractional(FLOAT Value) { return Value - appFloor(Value); }

template<class T> inline T Lerp(const T &A, const T &B, FLOAT Alpha)
{
    T Result = A + (B - A) * Alpha;
    return Result;
}
inline INT LerpByte(const BYTE &A, const BYTE &B, FLOAT Alpha)
{
    return (INT)((B - A) * Alpha + A);
}
FLOAT appSRand();                                           // RVA 0xf450

template<class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template<class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }
template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

#include "../math/asm_transform_point.h"
#include "../core/containers.h"
#include "../sound/audio_subsystem.h"

void ASMTransformVector(const FCoords &Coords, const FVector &InVector, FVector &OutVector);

__forceinline FVector FVector::TransformPointBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformPoint(Coords, *this, Temp);
    return Temp;
}

// Takes the second value when both are equal, where the template above takes the first. The name is
// invented.
inline INT MinInt(INT A, INT B) { return A < B ? A : B; }

// Constant vectors the engine reaches through pointers. The one to zero is a pointer here, and not
// a reference as in other units, because its address escapes from the driver.
extern FVector *GHSVWhite;

// An array without its capacity.
template<class T> class TCompactArray {
public:
    T *Data;
    INT ArrayNum;

    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return Data[Index]; }
};

// A random range. This build stores the upper bound first.
// Retail expands these members in place in the particle update although Size and GetRand also exist
// out of line, at 0xb2a00 and 0xaf020. The compiler left alone expands fewer of them here, so the
// expansion is asked for. The same goes for += and MirrorBy above. That the original asked for it
// is not known.
__forceinline FLOAT FRange::GetMax() const { return ::Max(Min, Max); }

__forceinline FLOAT FRange::GetMin() const { return ::Min(Min, Max); }

inline FLOAT FRange::Size() const { return GetMax() - GetMin(); }

__forceinline FLOAT FRange::GetRand() const
{
    FLOAT Alpha = appFrand();
    return (Min - Max) * Alpha + Max;
}

struct FParticle {
    FVector Location;
    FVector OldLocation;
    FVector Velocity;
    FVector StartSize;
    FVector SpinsPerSecond;
    FVector StartSpin;
    FVector RevolutionCenter;
    FVector RevolutionsPerSecond;
    FVector RevolutionsMultiplier;
    FVector Size;
    FVector StartLocation;
    FVector ColorMultiplier;
    FVector VelocityMultiplier;
    FVector OldMeshLocation;
    FColor Color;
    FLOAT Time;
    FLOAT MaxLifetime;
    FLOAT Mass;
    INT HitCount;
    INT Flags;
    INT Subdivision;
    INT unk_c4;
};

struct FParticleColorScale {
    FLOAT RelativeTime;
    FColor Color;
};

struct FParticleRevolutionScale {
    FLOAT RelativeTime;
    FVector RelativeRevolution;
};

struct FParticleTimeScale {
    FLOAT RelativeTime;
    FLOAT RelativeSize;
};

struct FParticleVelocityScale {
    FLOAT RelativeTime;
    FVector RelativeVelocity;
};

class USound;

struct FParticleSound {
    USound *Sound;
    FRange Radius;
    FRange Pitch;
    INT Weight;
    FRange Volume;
    FRange Probability;
};

class AActor;

struct FCheckResult {
    FCheckResult *Next;
    AActor *Actor;
    FVector Location;
    FVector Normal;
    BYTE unk_20[0x38 - 0x20];
};

class UEngine : public UObject {
public:
    BYTE unk_28[0x34 - 0x28];
    UAudioSubsystem *Audio;
};

class ULevel : public UObject {
public:
    UBOOL SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                          const FVector &Start, DWORD TraceFlags, const FVector &Extent);

    BYTE unk_28[0xf0 - 0x28];
    UEngine *Engine;
};

class UParticleEmitter;

class AActor : public UObject {
public:
    BYTE unk_28[0x80 - 0x28];
    FVector Location;
    BYTE unk_8c[0xe0 - 0x8c];
    FRotator Rotation;
    BYTE unk_ec[0x1a4 - 0xec];
    ULevel *XLevel;

    ULevel *GetLevel() const { return XLevel; }

    BYTE unk_1a8[0x274 - 0x1a8];
    FLOAT TransientSoundVolume;
    BYTE unk_278[0x2f8 - 0x278];
};

class AEmitter : public AActor {
public:
    TArray<UParticleEmitter *> Emitters;
};

enum EParticleCollisionSound {
    PTSC_None,
    PTSC_LinearGlobal,
    PTSC_LinearLocal,
    PTSC_Random
};

// Bits of FParticle::Flags; the names are invented.
enum {
    ParticleFlag_Active  = 1,
    ParticleFlag_AtRest  = 2,       // stopped after a collision, no longer moves
    ParticleFlag_Spawned = 4        // not updated yet since it was spawned
};

enum EParticleDrawStyle {
    PTDS_Regular,
    PTDS_AlphaBlend,
    PTDS_Modulated
};

enum EParticleCoordinateSystem {
    PTCS_Independent,
    PTCS_Relative,
    PTCS_Absolute
};

class UParticleEmitter : public UObject {
public:
    virtual void Initialize(INT InMaxParticles);            // slot 22
    virtual void VirtualSlot23();
    virtual void Reset();                                   // slot 24
    virtual void VirtualSlot25(FLOAT Scale);                 // slot 25, scales the emitter
    virtual void HandleActorForce(AActor *Other, FLOAT DeltaTime);      // slot 26
    // Spawns what is due and returns the fraction left over; slot 27.
    virtual FLOAT SpawnParticles(FLOAT OldLeftover, FLOAT Rate, FLOAT DeltaTime);
    virtual void SpawnParticle(INT Index, FLOAT SpawnTime, INT Flags, INT SpawnFlags,
                               const FVector &LocalLocationOffset);     // slot 28
    virtual INT UpdateParticles(FLOAT DeltaTime);           // slot 29
    virtual void VirtualSlot30(FLOAT DeltaTime, INT Index);
    virtual void VirtualSlot31();

    FVector Acceleration;
    FVector ExtentMultiplier;
    FPlane FadeOutFactor;
    FPlane FadeInFactor;
    FVector StartLocationOffset;
    FVector SpinCCWorCW;
    FVector RotationNormal;
    FVector MaxAbsVelocity;
    FVector RealExtentMultiplier;
    FVector GlobalOffset;
    FVector RealMeshNormal;
    FVector MeshNormal;
    FBox BoundingBox;
    BYTE CoordinateSystem;
    BYTE EffectAxis;
    BYTE MeshSpawning;
    BYTE UseRotationFrom;
    BYTE SpawningSound;
    BYTE CollisionSound;
    BYTE DrawStyle;
    FRangeVector DampingFactorRange;
    FRange MaxCollisions;
    INT SpawnFromOtherEmitter;
    INT SpawnAmount;
    FRangeVector SpawnedVelocityScaleRange;
    TArray<FParticleColorScale> ColorScale;
    FLOAT ColorScaleRepeats;
    FRangeVector ColorMultiplierRange;
    FLOAT FadeOutStartTime;
    FLOAT FadeInEndTime;
    INT MaxParticles;
    FRange AutoResetTimeRange;
    TArray<TCHAR> EmitterName;
    FRangeVector StartLocationRange;
    INT AddLocationFromOtherEmitter;
    FRange SphereRadiusRange;
    FRangeVector StartLocationPolarRange;
    FRange StartMassRange;
    class UStaticMesh *MeshSpawningStaticMesh;
    FRangeVector VelocityScaleRange;
    FRangeVector MeshScaleRange;
    DWORD UseCollision : 1;
    DWORD UseMaxCollisions : 1;
    DWORD UseSpawnedVelocityScale : 1;
    DWORD UseColorScale : 1;
    DWORD FadeOut : 1;
    DWORD FadeIn : 1;
    DWORD UseActorForces : 1;
    DWORD ResetAfterChange : 1;
    DWORD RespawnDeadParticles : 1;
    DWORD AutoDestroy : 1;
    DWORD AutoReset : 1;
    DWORD Disabled : 1;
    DWORD VelocityFromMesh : 1;
    DWORD UniformMeshScale : 1;
    DWORD UniformVelocityScale : 1;
    DWORD UseColorFromMesh : 1;
    DWORD SpawnOnlyInDirectionOfNormal : 1;
    DWORD AlphaTest : 1;
    DWORD AcceptsProjectors : 1;
    DWORD ZTest : 1;
    DWORD ZWrite : 1;
    DWORD UseRevolution : 1;
    DWORD UseRevolutionScale : 1;
    DWORD SpinParticles : 1;
    DWORD DampRotation : 1;
    DWORD UseSizeScale : 1;
    DWORD UseRegularSizeScale : 1;
    DWORD UniformSize : 1;
    DWORD AutomaticInitialSpawning : 1;
    DWORD BlendBetweenSubdivisions : 1;
    DWORD UseSubdivisionScale : 1;
    DWORD UseRandomSubdivision : 1;
    DWORD TriggerDisabled : 1;
    DWORD ResetOnTrigger : 1;
    DWORD Initialized : 1;
    DWORD Inactive : 1;
    DWORD AllParticlesDead : 1;
    DWORD WarmedUp : 1;
    DWORD UseVelocityScale : 1;
    FRange MeshNormalThresholdRange;
    INT AlphaRef;
    FRangeVector RevolutionCenterOffsetRange;
    FRangeVector RevolutionsPerSecondRange;
    TArray<FParticleRevolutionScale> RevolutionScale;
    FLOAT RevolutionScaleRepeats;
    FRotator RotationOffset;
    FRangeVector SpinsPerSecondRange;
    FRangeVector StartSpinRange;
    FRangeVector RotationDampingFactorRange;
    TCompactArray<FParticleTimeScale> SizeScale;
    FLOAT SizeScaleRepeats;
    FRangeVector StartSizeRange;
    TArray<FParticleSound> Sounds;
    FRange SpawningSoundIndex;
    FRange SpawningSoundProbability;
    FRange CollisionSoundIndex;
    FRange CollisionSoundProbability;
    FLOAT ParticlesPerSecond;
    FLOAT InitialParticlesPerSecond;
    class UTexture *Texture;
    INT TextureUSubdivisions;
    INT TextureVSubdivisions;
    TArray<FLOAT> SubdivisionScale;
    INT SubdivisionStart;
    INT SubdivisionEnd;
    FLOAT SecondsBeforeInactive;
    FLOAT MinSquaredVelocity;
    FRange InitialTimeRange;
    FRange LifetimeRange;
    FRange InitialDelayRange;
    FRange SpawnOnTriggerRange;
    FLOAT SpawnOnTriggerPPS;
    FRangeVector StartVelocityRange;
    FRange StartVelocityRadialRange;
    FRangeVector VelocityLossRange;
    INT AddVelocityFromOtherEmitter;
    FRangeVector AddVelocityMultiplierRange;
    BYTE GetVelocityDirectionFrom;
    TArray<FParticleVelocityScale> VelocityScale;
    FLOAT VelocityScaleRepeats;
    FLOAT WarmupTicksPerSecond;
    FLOAT RelativeWarmupTime;
    AEmitter *Owner;
    FLOAT InactiveTime;
    TCompactArray<FParticle> Particles;
    INT ParticleIndex;
    INT ActiveParticles;
    FLOAT PPSFraction;
    INT OtherIndex;
    FLOAT InitialDelay;
    FLOAT TimeTillReset;
    INT PS2Data;
    INT MaxActiveParticles;
    INT CurrentCollisionSoundIndex;
    INT CurrentSpawningSoundIndex;
    INT CurrentMeshSpawningIndex;
    FLOAT MaxSizeScale;
    INT KillPending;
    INT DeferredParticles;
    INT CurrentSpawnOnTrigger;
};

#endif // VERSUS_PARTICLE_UPDATE_TYPES_H
