// versus_spark_emitter.h -- the members of the spark emitter that its own methods use
//
// Names, types and offsets come from the script classes Engine.ParticleEmitter and
// Engine.SparkEmitter in the retail packages.
#ifndef VERSUS_SPARK_EMITTER_H
#define VERSUS_SPARK_EMITTER_H

#include "versus_build.h"
#include "unreal_types.h"

typedef unsigned __int64 QWORD;

#pragma pack(push, 4)

template<class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template<class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
};

struct FColor {
    BYTE B, G, R, A;
};

struct FBox {
    FVector Min, Max;

    UBOOL IsValid() const { return Min.X - Max.X != 1.f; }
    FBox ExpandBy(FLOAT W) const;                           // RVA 0x81a70
};

extern "C" __declspec(dllimport) int __cdecl rand();
inline FLOAT appFrand() { return rand() * (1.f / 32768.f); }

// A random range. This build stores the upper bound first.
struct FRange {
    FLOAT Max, Min;

    FLOAT GetRand() const { return Min + (Max - Min) * appFrand(); }
};

class FArray {
public:
    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize);                    // RVA 0x44e0

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template<class T> class TArray : public FArray {
public:
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
};

// An array without its capacity.
template<class T> class TCompactArray {
public:
    T &operator()(INT Index) { return Data[Index]; }

    T *Data;
    INT ArrayNum;
};

struct FParticle {
    FVector Location;
    FVector OldLocation;
    FVector Velocity;
    BYTE unk_24[0xa8 - 0x24];
    FColor Color;
    FLOAT Time;
    BYTE unk_b0[0xbc - 0xb0];
    INT Flags;
    BYTE unk_c0[0xc8 - 0xc0];
};

struct FParticleSparkData {
    FLOAT TimeBeforeVisible, TimeBetweenSegments;
    FVector StartLocation, StartVelocity;
};

class UParticleEmitter {
public:
    virtual void VirtualSlot0();
    virtual void Initialize(INT InMaxParticles);            // RVA 0xf8f50, slot 22
    virtual void SpawnParticle(INT Index, FLOAT SpawnTime, INT Flags, INT SpawnFlags,
                               const FVector &LocalLocationOffset);     // RVA 0xf9210, slot 28
    virtual INT UpdateParticles(FLOAT DeltaTime);           // RVA 0xf9ff0, slot 29

    BYTE unk_4[0x28 - 0x4];
    FVector Acceleration;
    BYTE unk_34[0xc0 - 0x34];
    FBox BoundingBox;
    BYTE unk_d8[0x3a4 - 0xd8];
    TCompactArray<FParticle> Particles;
    INT ParticleIndex;
    INT ActiveParticles;
    BYTE unk_3b4[0x3d8 - 0x3b4];
    FLOAT MaxSizeScale;
    BYTE unk_3dc[0x3e8 - 0x3dc];
};

class USparkEmitter : public UParticleEmitter {
public:
    virtual void Initialize(INT InMaxParticles);
    virtual void SpawnParticle(INT Index, FLOAT SpawnTime, INT Flags, INT SpawnFlags,
                               const FVector &LocalLocationOffset);
    virtual INT UpdateParticles(FLOAT DeltaTime);

    FRange LineSegmentsRange;
    FRange TimeBeforeVisibleRange;
    FRange TimeBetweenSegmentsRange;
    TArray<FParticleSparkData> SparkData;
    class UVertexBuffer *VertexBuffer;
    class UIndexBuffer *IndexBuffer;
    INT NumSegments;
    INT VerticesPerParticle;
    INT IndicesPerParticle;
    INT PrimitivesPerParticle;
};

// A vertex of a spark's line.
struct FSparkVertex {
    FVector Position;
    FColor Color;
    FLOAT U, V;
};

// The vertices of the sparks of one emitter, filled in when the device asks for them.
class FSparkVertexStream {
public:
    virtual void VirtualSlot0();
    virtual INT GetSize();
    virtual void GetStreamData(void *Dest);

    TArray<FSparkVertex> Vertices;
    QWORD CacheId;
    USparkEmitter *Emitter;
    INT NumParticles;
};

#pragma pack(pop)

#endif
