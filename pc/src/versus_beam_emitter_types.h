// versus_beam_emitter_types.h -- Engine.ParticleEmitter and Engine.BeamEmitter with every member
// Names, types and offsets come from the script classes in the retail packages.
#ifndef VERSUS_BEAM_EMITTER_TYPES_H
#define VERSUS_BEAM_EMITTER_TYPES_H

#include "versus_build.h"
#include "unreal_object.h"

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    INT Add(INT Count, INT ElementSize);                    // RVA 0x44e0
    void Remove(INT Index, INT Count, INT ElementSize);     // RVA 0x119c0
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
};

template<class T> class TArray : public FArray {
public:
    ~TArray() { Remove(0, ArrayNum); }
    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    void Remove(INT Index, INT Count = 1) { FArray::Remove(Index, Count, sizeof(T)); }
};

// An array without its capacity.
template<class T> class TCompactArray {
public:
    T *Data;
    INT ArrayNum;

    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return Data[Index]; }
};

class FVector {
public:
    FLOAT X;
    FLOAT Y;
    FLOAT Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FVector operator*(const FVector &V) const { return FVector(X * V.X, Y * V.Y, Z * V.Z); }
    FVector operator^(const FVector &V) const
    {
        return FVector(Y * V.Z - Z * V.Y, Z * V.X - X * V.Z, X * V.Y - Y * V.X);
    }
    UBOOL Normalize();
};

struct FPlane {
    FLOAT X;
    FLOAT Y;
    FLOAT Z;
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

struct FBox {
    FVector Min;
    FVector Max;
};

extern const FVector &GMath_Zero;

// A random range. This build stores the upper bound first.
struct FRange {
    FLOAT Max;
    FLOAT Min;

    void operator*=(FLOAT Scale)
    {
        Max *= Scale;
        Min *= Scale;
    }
};

struct FRangeVector {
    FRange X;
    FRange Y;
    FRange Z;

    FVector GetRand();                                      // RVA 0xaf050
    void operator*=(FLOAT Scale)
    {
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
    }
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

struct FParticleSound {
    class USound *Sound;
    FRange Radius;
    FRange Pitch;
    INT Weight;
    FRange Volume;
    FRange Probability;
};

struct FParticleBeamScale {
    FVector FrequencyScale;
    FLOAT RelativeLength;
};

struct FParticleBeamEndPoint {
    FName ActorTag;
    FRangeVector Offset;
    FLOAT Weight;
};

struct FParticleBeamData {
    FVector Location;
    FLOAT T;
};

enum EBeamEndPointType {
    PTEP_Velocity,
    PTEP_Distance,
    PTEP_Offset,
    PTEP_Actor,
    PTEP_TraceOffset,
    PTEP_OffsetAsAbsolute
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
    virtual void UpdateParticles(FLOAT DeltaTime);          // slot 29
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

class UBeamEmitter : public UParticleEmitter {
public:
    virtual void Initialize(INT InMaxParticles);
    virtual void VirtualSlot25(FLOAT Scale);
    virtual void SpawnParticle(INT Index, FLOAT SpawnTime, INT Flags, INT SpawnFlags,
                               const FVector &LocalLocationOffset);
    virtual INT RenderParticles(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode,
                                void *Lights, FRenderInterface *RI);
    virtual void UpdateActorHitList();                      // slot 32

    FRange BeamDistanceRange;
    TArray<FParticleBeamEndPoint> BeamEndPoints;
    BYTE DetermineEndPointBy;
    FLOAT BeamTextureUScale;
    FLOAT BeamTextureVScale;
    INT RotatingSheets;
    DWORD TriggerEndpoint : 1;
    FRangeVector LowFrequencyNoiseRange;
    INT LowFrequencyPoints;
    FRangeVector HighFrequencyNoiseRange;
    INT HighFrequencyPoints;
    TArray<FParticleBeamScale> LFScaleFactors;
    TArray<FParticleBeamScale> HFScaleFactors;
    FLOAT LFScaleRepeats;
    FLOAT HFScaleRepeats;
    DWORD UseHighFrequencyScale : 1;
    DWORD UseLowFrequencyScale : 1;
    DWORD NoiseDeterminesEndPoint : 1;
    FRangeVector DynamicHFNoiseRange;
    FRange DynamicHFNoisePointsRange;
    FRange DynamicTimeBetweenNoiseRange;
    DWORD UseBranching : 1;
    FRange BranchProbability;
    FRange BranchHFPointsRange;
    INT BranchEmitter;
    FRange BranchSpawnAmountRange;
    DWORD LinkupLifetime : 1;
    INT SheetsUsed;
    INT VerticesPerParticle;
    INT IndicesPerParticle;
    INT PrimitivesPerParticle;
    FLOAT BeamValueSum;
    TArray<FParticleBeamData> HFPoints;
    TArray<FVector> LFPoints;
    TArray<class AActor *> HitActors;
    FLOAT TimeSinceLastDynamicNoise;
};

#endif // VERSUS_BEAM_EMITTER_TYPES_H
