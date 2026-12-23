// versus_emitter_new_particle_types.h -- what UParticleEmitter::SpawnParticle reads and writes
// Member names, types and offsets come from the script classes in the retail packages. The
// emitter is laid out as in versus_beam_emitter_types.h; here the vector operators are complete.
#ifndef VERSUS_EMITTER_NEW_PARTICLE_TYPES_H
#define VERSUS_EMITTER_NEW_PARTICLE_TYPES_H

#include "versus_build.h"
#include "versus_unreal_object.h"

template<class T> class TArray {
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return Data[Index]; }
};

// An array without its capacity.
template<class T> class TCompactArray {
public:
    T *Data;
    INT ArrayNum;

    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return Data[Index]; }
};

template<class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template<class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }
template<class T> inline T Max3(const T A, const T B, const T C) { return Max(Max(A, B), C); }

struct FCoords;
struct FRotator;

struct FVector {
    FLOAT X;
    FLOAT Y;
    FLOAT Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator*(const FVector &V) const { return FVector(X * V.X, Y * V.Y, Z * V.Z); }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FVector operator*=(const FVector &V)
    {
        X *= V.X;
        Y *= V.Y;
        Z *= V.Z;
        return *this;
    }
    friend FVector operator*(FLOAT Scale, const FVector &V)
    {
        return FVector(V.X * Scale, V.Y * Scale, V.Z * Scale);
    }
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FVector operator-() const { return FVector(-X, -Y, -Z); }
    FVector operator+=(const FVector &V)
    {
        X += V.X;
        Y += V.Y;
        Z += V.Z;
        return *this;
    }
    // FAKEMATCH: the original is a plain inline operator, 0x406e0. Retail's inliner left both calls
    // out of line for a reason not found yet; noinline stands in for that decision.
    __declspec(noinline) FVector operator*=(FLOAT Scale)
    {
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return *this;
    }
    FVector SafeNormal() const;                             // RVA 0x50d30
    FRotator Rotation();                                    // RVA 0x500c0
    FVector TransformVectorBy(const FCoords &Coords) const; // RVA 0x40b60
};

struct FPlane : public FVector {
    FLOAT W;
};

struct FRotator {
    INT Pitch;
    INT Yaw;
    INT Roll;
};

struct FColor {
    BYTE B;
    BYTE G;
    BYTE R;
    BYTE A;
};

struct FCoords {
    FVector Origin;
    FVector XAxis;
    FVector YAxis;
    FVector ZAxis;

    FCoords() {}
    FCoords(const FVector &InOrigin, const FVector &InX, const FVector &InY, const FVector &InZ)
        : Origin(InOrigin), XAxis(InX), YAxis(InY), ZAxis(InZ) {}
    FCoords &operator*=(const FCoords &Other);              // RVA 0x40ca0
    FCoords &operator*=(const FRotator &Rot);               // RVA 0x40d90
    FCoords operator*(const FRotator &Rot) const;           // RVA 0x40f40
};

// The engine's constants of vector math. Its first member is the unrotated frame.
struct FGlobalMath {
    FCoords UnitCoords;

    void SinCos(INT Angle, FLOAT *OutSin, FLOAT *OutCos);   // RVA 0x40950
};
extern FGlobalMath GMath;

// Constant vectors the engine reaches through references and pointers.
extern const FVector &GMath_Zero;
extern FVector *GHSVWhite;

struct FBox {
    FVector Min;
    FVector Max;
};

// A random range. This build stores the upper bound first.
struct FRange {
    FLOAT Max;
    FLOAT Min;

    FLOAT GetRand();                                        // RVA 0xaf020
    // RVA 0xb2a00
    FLOAT Size() { return ::Max(Max, Min) - ::Min(Max, Min); }
    // RVA 0xb2a40
    FLOAT GetMin() { return ::Min(Max, Min); }
};

struct FRangeVector {
    FRange X;
    FRange Y;
    FRange Z;

    FVector GetRand();                                      // RVA 0xaf050
};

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
    DWORD Flags;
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

struct FParticleSound {
    class USound *Sound;
    FRange Radius;
    FRange Pitch;
    INT Weight;
    FRange Volume;
    FRange Probability;
};

class AActor;
class FDynamicActor;
class FLevelSceneNode;
class FRenderInterface;

class UParticleEmitter : public UObject {
public:
    virtual void Initialize(INT InMaxParticles);            // slot 22
    virtual void VirtualSlot23();
    virtual void Reset();                                   // slot 24
    virtual void VirtualSlot25(FLOAT Scale);                 // slot 25, scales the emitter
    virtual void HandleActorForce(AActor *Other, FLOAT DeltaTime);      // slot 26
    virtual void VirtualSlot27();
    virtual void SpawnParticle(INT Index, FLOAT SpawnTime, INT Flags, INT SpawnFlags,
                               const FVector &LocalLocationOffset);     // slot 28
    virtual INT UpdateParticles(FLOAT DeltaTime);           // slot 29
    virtual void VirtualSlot30();
    virtual INT RenderParticles(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode,
                                void *Lights, FRenderInterface *RI);    // slot 31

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
    class AEmitter *Owner;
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

#endif // VERSUS_EMITTER_NEW_PARTICLE_TYPES_H
