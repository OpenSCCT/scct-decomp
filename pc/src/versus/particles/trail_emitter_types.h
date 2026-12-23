// trail_emitter_types.h -- Engine.TrailEmitter's members
//
// Names, types and offsets come from the script class in the retail packages. The script declares
// a point's time as two placeholder integers, the code stores a double there. Include a header
// that declares UParticleEmitter, FVector, FColor and TArray first.
#ifndef VERSUS_PARTICLES_TRAIL_EMITTER_TYPES_H
#define VERSUS_PARTICLES_TRAIL_EMITTER_TYPES_H

#pragma pack(push, 4)

// One point of a particle's trail.
struct FParticleTrailData {
    FVector Location;
    FColor Color;
    FLOAT Size;
    double Time;
};

// Where a particle's trail starts in its ring of points.
struct FParticleTrailInfo {
    INT TrailIndex;
    INT NumPoints;
    FVector LastLocation;
};

class UTrailEmitter : public UParticleEmitter {
public:
    void Initialize(INT InMaxParticles);
    void SpawnParticle(INT Index, FLOAT SpawnTime, INT Flags, INT SpawnFlags,
                       const FVector &LocalLocationOffset);
    void UpdateTrail(FLOAT DeltaTime, INT Index);           // slot 30, name invented
    INT RenderParticles(struct FDynamicActor *DynamicActor, class FLevelSceneNode *SceneNode,
                        void *Lights, class FRenderInterface *RI);

    INT MaxPointsPerTrail;
    FLOAT DistanceThreshold;
    DWORD UseCrossedSheets : 1;
    INT MaxTrailTwistAngle;
    TArray<FParticleTrailData> TrailData;
    TArray<FParticleTrailInfo> TrailInfo;
    class UVertexBuffer *VertexBuffer;
    class UIndexBuffer *IndexBuffer;
    INT VerticesPerParticle;
    INT IndicesPerParticle;
    INT PrimitivesPerParticle;
};

#pragma pack(pop)

typedef char FParticleTrailData_size[sizeof(FParticleTrailData) == 0x1c ? 1 : -1];
typedef char UTrailEmitter_size[sizeof(UTrailEmitter) == 0x424 ? 1 : -1];

#endif
