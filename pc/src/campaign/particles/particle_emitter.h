// particle_emitter.h -- the emitters of particles that make up an AEmitter, and their particles
//
// Names, types and offsets of the members come from the script classes in the retail packages.
#ifndef CAMPAIGN_PARTICLES_PARTICLE_EMITTER_H
#define CAMPAIGN_PARTICLES_PARTICLE_EMITTER_H

#include "emitter.h"

class FLevelSceneNode;
class FRenderInterface;
class UIndexBuffer;
class UStaticMesh;
class UVertexBuffer;
struct FDynamicActor;
struct FTexFlipParams;

enum EParticleCoordinateSystem {
    PTCS_Independent,
    PTCS_Relative,
    PTCS_Absolute
};

enum EParticleRotationSource {
    PTRS_None,
    PTRS_Actor,
    PTRS_Offset,
    PTRS_Normal
};

enum EParticleVelocityDirection {
    PTVD_None,
    PTVD_StartPositionAndOwner,
    PTVD_OwnerAndStartPosition,
    PTVD_AddRadial
};

enum EParticleStartLocationShape {
    PTLS_Box,
    PTLS_Sphere,
    PTLS_Polar
};

enum EParticleEffectAxis {
    PTEA_NegativeX,
    PTEA_PositiveZ
};

// Bits of FParticle::Flags. The names are invented.
enum {
    PARTICLE_Active  = 1,
    PARTICLE_AtRest  = 2,                           // stopped after a collision, no longer moves
    PARTICLE_Spawned = 4                            // not updated yet since it was spawned
};

// What SpawnFlags of UParticleEmitter::SpawnParticle says. The names are invented.
enum {
    SPAWN_NoGlobalOffset  = 1,
    SPAWN_NoOwnerLocation = 2
};

// Engine.ParticleEmitter.ParticleTimeScale: 0x8 bytes
struct FParticleTimeScale {
    FLOAT RelativeTime;                             // 0x0
    FLOAT RelativeSize;                             // 0x4
};

// Engine.ParticleEmitter.ParticleColorScale: 0x8 bytes
struct FParticleColorScale {
    FLOAT RelativeTime;                             // 0x0
    FColor Color;                                   // 0x4
};

// Engine.ParticleEmitter.Particle: 0x94 bytes
struct FParticle {
    FVector Location;                               // 0x0
    FVector OldLocation;                            // 0xc
    FVector Velocity;                               // 0x18
    FVector StartSize;                              // 0x24
    FVector SpinsPerSecond;                         // 0x30
    FVector StartSpin;                              // 0x3c
    FVector Size;                                   // 0x48
    FVector StartLocation;                          // 0x54
    FVector ColorMultiplier;                        // 0x60
    FColor Color;                                   // 0x6c
    FLOAT Time;                                     // 0x70
    FLOAT MaxLifetime;                              // 0x74
    FLOAT Mass;                                     // 0x78
    INT HitCount;                                   // 0x7c
    INT Flags;                                      // 0x80
    bool ComputeUVOffset;                           // 0x84
    FLOAT OffsetU;                                  // 0x88
    FLOAT OffsetV;                                  // 0x8c
    FLOAT FadeFactor;                               // 0x90
};

// Engine.ParticleEmitter: 0x360 bytes
class UParticleEmitter : public UObject {
public:
    FVector Acceleration;                           // 0x28
    FVector curVelocity;                            // 0x34
    DWORD UseCollision : 1;                         // 0x40
    FVector ExtentMultiplier;                       // 0x44
    FRangeVector DampingFactorRange;                // 0x50
    DWORD UseCollisionPlanes : 1;                   // 0x68
    TArrayNoInit<FPlane> CollisionPlanes;           // 0x6c
    DWORD UseMaxCollisions : 1;                     // 0x78
    FRange MaxCollisions;                           // 0x7c
    INT SpawnFromOtherEmitter;                      // 0x84
    INT SpawnAmount;                                // 0x88
    FRangeVector SpawnedVelocityScaleRange;         // 0x8c
    DWORD UseSpawnedVelocityScale : 1;              // 0xa4
    FLOAT CollisionSoundProbability;                // 0xa8
    USound *CollisionSound;                         // 0xac
    DWORD UseColorScale : 1;                        // 0xb0
    TArrayNoInit<FParticleColorScale> ColorScale;   // 0xb4
    FLOAT ColorScaleRepeats;                        // 0xc0
    FRangeVector ColorMultiplierRange;              // 0xc4
    DWORD ModulateColorByLighting : 1;              // 0xdc
    FLOAT LightingAttenuationFactor;                // 0xe0
    FColor AverageLightingColor;                    // 0xe4
    FPlane FadeOutFactor;                           // 0xe8
    FLOAT FadeOutStartTime;                         // 0xf8
    DWORD FadeOut : 1;                              // 0xfc
    FPlane FadeInFactor;                            // 0x100
    FLOAT FadeInEndTime;                            // 0x110
    DWORD FadeIn : 1;                               // 0x114
    DWORD UseActorForces : 1;
    BYTE CoordinateSystem;                          // 0x118 EParticleCoordinateSystem
    INT MaxParticles;                               // 0x11c
    DWORD ResetAfterChange : 1;                     // 0x120
    BYTE EffectAxis;                                // 0x124 EParticleEffectAxis
    DWORD RespawnDeadParticles : 1;                 // 0x128
    DWORD AutoDestroy : 1;
    DWORD AutoReset : 1;
    DWORD Disabled : 1;
    DWORD DisableFogging : 1;
    FRange AutoResetTimeRange;                      // 0x12c
    FStringNoInit Name;                             // 0x134
    FVector StartLocationOffset;                    // 0x140
    FRangeVector StartLocationRange;                // 0x14c
    INT AddLocationFromOtherEmitter;                // 0x164
    BYTE StartLocationShape;                        // 0x168 EParticleStartLocationShape
    FRange SphereRadiusRange;                       // 0x16c
    FRangeVector StartLocationPolarRange;           // 0x174
    FRange StartMassRange;                          // 0x18c
    DWORD AcceptsProjectors : 1;                    // 0x194
    BYTE UseRotationFrom;                           // 0x198 EParticleRotationSource
    DWORD SpinParticles : 1;                        // 0x19c
    FRotator RotationOffset;                        // 0x1a0
    FVector SpinCCWorCW;                            // 0x1ac
    FRangeVector SpinsPerSecondRange;               // 0x1b8
    FRangeVector StartSpinRange;                    // 0x1d0
    DWORD DampRotation : 1;                         // 0x1e8
    FRangeVector RotationDampingFactorRange;        // 0x1ec
    FVector RotationNormal;                         // 0x204
    DWORD UseSizeScale : 1;                         // 0x210
    DWORD UseRegularSizeScale : 1;
    TArrayNoInit<FParticleTimeScale> SizeScale;     // 0x214
    FLOAT SizeScaleRepeats;                         // 0x220
    FRangeVector StartSizeRange;                    // 0x224
    DWORD UniformSize : 1;                          // 0x23c
    FLOAT ParticlesPerSecond;                       // 0x240
    FLOAT InitialParticlesPerSecond;                // 0x244
    DWORD AutomaticInitialSpawning : 1;             // 0x248
    UMaterial *Material;                            // 0x24c
    FLOAT SecondsBeforeInactive;                    // 0x250
    FLOAT MinSquaredVelocity;                       // 0x254
    FRange InitialTimeRange;                        // 0x258
    FRange LifetimeRange;                           // 0x260
    FRange InitialDelayRange;                       // 0x268
    FRangeVector StartVelocityRange;                // 0x270
    FRange StartVelocityRadialRange;                // 0x288
    FVector MaxAbsVelocity;                         // 0x290
    FRangeVector VelocityLossRange;                 // 0x29c
    INT AddVelocityFromOtherEmitter;                // 0x2b4
    FRangeVector AddVelocityMultiplierRange;        // 0x2b8
    BYTE GetVelocityDirectionFrom;                  // 0x2d0 EParticleVelocityDirection
    FLOAT WarmupTicksPerSecond;                     // 0x2d4
    FLOAT RelativeWarmupTime;                       // 0x2d8
    DWORD IsGlowing : 1;                            // 0x2dc
    DWORD bUseSynchedRand : 1;
    AEmitter *Owner;                                // 0x2e0
    DWORD Initialized : 1;                          // 0x2e4
    DWORD Inactive : 1;
    FLOAT InactiveTime;                             // 0x2e8
    TArrayNoInit<FParticle> Particles;              // 0x2ec
    INT ParticleIndex;                              // 0x2f8
    INT LivingParticles;                            // 0x2fc
    INT ActiveParticles;                            // 0x300
    FLOAT PPSFraction;                              // 0x304
    FBox BoundingBox;                               // 0x308
    FVector RealExtentMultiplier;                   // 0x324
    DWORD RealDisableFogging : 1;                   // 0x330
    DWORD AllParticlesDead : 1;
    DWORD WarmedUp : 1;
    INT OtherIndex;                                 // 0x334
    FLOAT InitialDelay;                             // 0x338
    FVector GlobalOffset;                           // 0x33c
    FLOAT TimeTillReset;                            // 0x348
    INT PS2Data;                                    // 0x34c
    INT MaxActiveParticles;                         // 0x350
    INT CurrentCollisionSoundIndex;                 // 0x354
    FLOAT MaxSizeScale;                             // 0x358
    INT KillPending;                                // 0x35c

    virtual ~UParticleEmitter() { ConditionalDestroy(); }
    virtual void PostEditChange();                                                          // 0x11c720
    virtual void PostLoad();                                                                // 0x11c050
    // The names of the virtual functions are those of the Versus functions with the same work, most of them invented.
    virtual void Initialize(INT InMaxParticles);                                            // 24, 0x11f1e0
    virtual void CleanUp();                                                                 // 25, 0x11f2c0
    virtual void Reset();                                                                   // 26, 0x11c780
    virtual void Scale(FLOAT Factor);                                                       // 27, 0x11c840
    virtual void HandleActorForce(AActor *Other, FLOAT DeltaTime);                          // 28, 0x11eca0
    // Spawns what is due and returns the fraction left over.
    virtual FLOAT SpawnParticles(FLOAT OldLeftover, FLOAT Rate, FLOAT DeltaTime);           // 29, 0x11d3d0
    virtual void SpawnParticle(INT Index, FLOAT SpawnTime, INT Flags, INT SpawnFlags,
                               const FVector &LocalLocationOffset);                         // 30, 0x11c8e0
    virtual INT UpdateParticles(FLOAT DeltaTime);                                           // 31, 0x11d5d0
    virtual INT RenderParticles(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode, void *Lights,
                                void *Projectors, FRenderInterface *RI); // 32, 0x11c090
    virtual bool VirtualSlot33();                                                           // 33, 0x11f4e0
    virtual bool VirtualSlot34();                                                           // 34, 0x11f4f0
    virtual bool VirtualSlot35();                                                           // 35, 0x11f500
    virtual void VirtualSlot36(FRenderInterface *RI);                                                   // 36, 0x11f510
    virtual void VirtualSlot37(FRenderInterface *RI);                                                   // 37, 0x11f520

    // Whether no particle can be spawned at all. The name is invented.
    UBOOL CannotSpawn() const { return !MaxParticles || !Owner || KillPending || LifetimeRange.Max <= 0.f; }

    // A function that scripts call.
    void execSpawnParticle(FFrame &Stack, void *const Result);                              // 0x11c580

    DECLARE_LAZY_CLASS_IN(UParticleEmitter, L"Engine")
};

enum EBeamEndPointType {
    PTEP_Velocity,
    PTEP_Distance,
    PTEP_Offset,
    PTEP_Actor,
    PTEP_TraceOffset,
    PTEP_OffsetAsAbsolute
};

// Engine.BeamEmitter.ParticleBeamScale: 0x10 bytes
struct FParticleBeamScale {
    FVector FrequencyScale;                         // 0x0
    FLOAT RelativeLength;                           // 0xc
};

// Engine.BeamEmitter.ParticleBeamData: 0x10 bytes
struct FParticleBeamData {
    FVector Location;                               // 0x0
    FLOAT t;                                        // 0xc
};

// Engine.BeamEmitter.ParticleBeamEndPoint: 0x20 bytes
struct FParticleBeamEndPoint {
    FName ActorTag;                                 // 0x0
    FRangeVector offset;                            // 0x4
    FLOAT Weight;                                   // 0x1c
};

// Engine.BeamEmitter: 0x430 bytes
class UBeamEmitter : public UParticleEmitter {
public:
    FRange BeamDistanceRange;                       // 0x360
    TArrayNoInit<FParticleBeamEndPoint> BeamEndPoints;// 0x368
    BYTE DetermineEndPointBy;                       // 0x374 EBeamEndPointType
    FLOAT BeamTextureUScale;                        // 0x378
    FLOAT BeamTextureVScale;                        // 0x37c
    INT RotatingSheets;                             // 0x380
    FRangeVector LowFrequencyNoiseRange;            // 0x384
    INT LowFrequencyPoints;                         // 0x39c
    FRangeVector HighFrequencyNoiseRange;           // 0x3a0
    INT HighFrequencyPoints;                        // 0x3b8
    TArrayNoInit<FParticleBeamScale> LFScaleFactors;// 0x3bc
    TArrayNoInit<FParticleBeamScale> HFScaleFactors;// 0x3c8
    FLOAT LFScaleRepeats;                           // 0x3d4
    FLOAT HFScaleRepeats;                           // 0x3d8
    DWORD UseHighFrequencyScale : 1;                // 0x3dc
    DWORD UseLowFrequencyScale : 1;
    DWORD NoiseDeterminesEndPoint : 1;
    DWORD UseBranching : 1;
    FRange BranchProbability;                       // 0x3e0
    INT BranchEmitter;                              // 0x3e8
    FRange BranchSpawnAmountRange;                  // 0x3ec
    DWORD LinkupLifetime : 1;                       // 0x3f4
    INT SheetsUsed;                                 // 0x3f8
    INT VerticesPerParticle;                        // 0x3fc
    INT IndicesPerParticle;                         // 0x400
    INT PrimitivesPerParticle;                      // 0x404
    FLOAT BeamValueSum;                             // 0x408
    TArrayNoInit<FParticleBeamData> HFPoints;       // 0x40c
    TArrayNoInit<FVector> LFPoints;                 // 0x418
    TArrayNoInit<AActor *> HitActors;               // 0x424

    virtual ~UBeamEmitter() { ConditionalDestroy(); }
    virtual void PostEditChange();                                                          // 0x11f6e0
    virtual void Initialize(INT InMaxParticles);                                            // 24, 0x121ad0
    virtual void CleanUp();                                                                 // 25, 0x121c70
    virtual void Scale(FLOAT Factor);                                                       // 27, 0x11fa90
    virtual void SpawnParticle(INT Index, FLOAT SpawnTime, INT Flags, INT SpawnFlags,
                               const FVector &LocalLocationOffset);                         // 30, 0x11ffd0
    virtual INT UpdateParticles(FLOAT DeltaTime);                                           // 31, 0x120e70
    virtual INT RenderParticles(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode, void *Lights,
                                void *Projectors, FRenderInterface *RI); // 32, 0x1229f0
    virtual void UpdateActorHitList();                                                      // 38, 0x121ce0

    DECLARE_LAZY_CLASS_IN(UBeamEmitter, L"Engine")
};

// Engine.MeshEmitter: 0x378 bytes
class UMeshEmitter : public UParticleEmitter {
public:
    UStaticMesh *StaticMesh;                        // 0x360
    DWORD UseMeshBlendMode : 1;                     // 0x364
    DWORD RenderTwoSided : 1;
    DWORD UseParticleColor : 1;
    DWORD UseFade : 1;
    FLOAT CurrentParticleFade;                      // 0x368
    FVector MeshExtent;                             // 0x36c

    virtual ~UMeshEmitter() { ConditionalDestroy(); }
    virtual void PostEditChange();                                                          // 0x123210
    virtual void Initialize(INT InMaxParticles);                                            // 24, 0x123410
    virtual INT UpdateParticles(FLOAT DeltaTime);                                           // 31, 0x123c90
    virtual INT RenderParticles(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode, void *Lights,
                                void *Projectors, FRenderInterface *RI); // 32, 0x123540
    virtual bool VirtualSlot33();                                                           // 33, 0x123c30
    virtual bool VirtualSlot34();                                                           // 34, 0x123c50
    virtual bool VirtualSlot35();                                                           // 35, 0x123c70
    virtual void VirtualSlot36(FRenderInterface *RI);                                                   // 36, 0x123b40
    virtual void VirtualSlot37(FRenderInterface *RI);                                                   // 37, 0x123bd0

    DECLARE_LAZY_CLASS_IN(UMeshEmitter, L"Engine")
};

// Engine.SparkEmitter.ParticleSparkData: 0x20 bytes
struct FParticleSparkData {
    FLOAT TimeBeforeVisible;                        // 0x0
    FLOAT TimeBetweenSegments;                      // 0x4
    FVector StartLocation;                          // 0x8
    FVector StartVelocity;                          // 0x14
};

// Engine.SparkEmitter: 0x39c bytes
class USparkEmitter : public UParticleEmitter {
public:
    FRange LineSegmentsRange;                       // 0x360
    FRange TimeBeforeVisibleRange;                  // 0x368
    FRange TimeBetweenSegmentsRange;                // 0x370
    TArrayNoInit<FParticleSparkData> SparkData;     // 0x378
    UVertexBuffer *VertexBuffer;                    // 0x384
    UIndexBuffer *IndexBuffer;                      // 0x388
    INT NumSegments;                                // 0x38c
    INT VerticesPerParticle;                        // 0x390
    INT IndicesPerParticle;                         // 0x394
    INT PrimitivesPerParticle;                      // 0x398

    virtual ~USparkEmitter() { ConditionalDestroy(); }
    virtual void PostEditChange();                                                          // 0x123f30
    virtual void Initialize(INT InMaxParticles);                                            // 24, 0x124490
    virtual void CleanUp();                                                                 // 25, 0x124580
    virtual void SpawnParticle(INT Index, FLOAT SpawnTime, INT Flags, INT SpawnFlags,
                               const FVector &LocalLocationOffset);                         // 30, 0x124190
    virtual INT UpdateParticles(FLOAT DeltaTime);                                           // 31, 0x124140
    virtual INT RenderParticles(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode, void *Lights,
                                void *Projectors, FRenderInterface *RI); // 32, 0x1249f0

    DECLARE_LAZY_CLASS_IN(USparkEmitter, L"Engine")
};

enum EParticleDirectionUsage {
    PTDU_None,
    PTDU_Up,
    PTDU_Right,
    PTDU_Forward,
    PTDU_Normal,
    PTDU_UpAndNormal,
    PTDU_RightAndNormal
};

// Engine.SpriteEmitter: 0x37c bytes
class USpriteEmitter : public UParticleEmitter {
public:
    BYTE UseDirectionAs;                            // 0x360 EParticleDirectionUsage
    FVector ProjectionNormal;                       // 0x364
    FVector RealProjectionNormal;                   // 0x370

    virtual ~USpriteEmitter() { ConditionalDestroy(); }
    virtual void PostEditChange();                                                          // 0x125130
    virtual void Initialize(INT InMaxParticles);                                            // 24, 0x125150
    virtual void CleanUp();                                                                 // 25, 0x1251c0
    virtual INT UpdateParticles(FLOAT DeltaTime);                                           // 31, 0x1255d0
    virtual INT RenderParticles(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode, void *Lights,
                                void *Projectors, FRenderInterface *RI); // 32, 0x128280
    virtual bool VirtualSlot33();                                                           // 33, 0x1251d0
    virtual bool VirtualSlot34();                                                           // 34, 0x1251e0
    virtual bool VirtualSlot35();                                                           // 35, 0x1251f0

    // Writes the four corners of each live particle. The name comes from Versus.
    template<class VertexType> void FillVertexBuffer(VertexType *Vertices, FLevelSceneNode *SceneNode,
                                                     const FTexFlipParams *FlipParams);     // 0x125900, 0x126bd0

    DECLARE_LAZY_CLASS_IN(USpriteEmitter, L"Engine")
};

#endif // CAMPAIGN_PARTICLES_PARTICLE_EMITTER_H
