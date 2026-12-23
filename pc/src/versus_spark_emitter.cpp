// versus_spark_emitter.cpp -- the sparks of an emitter: set-up, spawning, update and vertices
#include "versus_spark_emitter.h"

#pragma pack(push, 4)

// USparkEmitter::Initialize
void USparkEmitter::Initialize(INT InMaxParticles)
{
    UParticleEmitter::Initialize(InMaxParticles);
    NumSegments = (INT)Max(2.f, Max(LineSegmentsRange.Min, LineSegmentsRange.Max));
    VerticesPerParticle = NumSegments * 2;
    IndicesPerParticle = NumSegments * 2;
    PrimitivesPerParticle = NumSegments;
    SparkData.Add(InMaxParticles);
}

// USparkEmitter::UpdateParticles
INT USparkEmitter::UpdateParticles(FLOAT DeltaTime)
{
    INT Count = UParticleEmitter::UpdateParticles(DeltaTime);
    if (BoundingBox.IsValid())
        BoundingBox = BoundingBox.ExpandBy(MaxSizeScale);
    return Count;
}

// USparkEmitter::SpawnParticle
void USparkEmitter::SpawnParticle(INT Index, FLOAT SpawnTime, INT Flags, INT SpawnFlags,
                                  const FVector &LocalLocationOffset)
{
    UParticleEmitter::SpawnParticle(Index, SpawnTime, Flags, SpawnFlags, LocalLocationOffset);
    SparkData(Index).TimeBeforeVisible = TimeBeforeVisibleRange.GetRand();
    SparkData(Index).TimeBetweenSegments = TimeBetweenSegmentsRange.GetRand();
    SparkData(Index).StartLocation = Particles(Index).Location;
    SparkData(Index).StartVelocity = Particles(Index).Velocity;
}

// FSparkVertexStream::GetSize
INT FSparkVertexStream::GetSize()
{
    return Emitter->VerticesPerParticle * NumParticles * sizeof(FSparkVertex);
}

// FSparkVertexStream::GetStreamData
void FSparkVertexStream::GetStreamData(void *Dest)
{
    FSparkVertex *Vertex = (FSparkVertex *)Dest;
    FLOAT SegmentScale = 1.f / Emitter->NumSegments;
    INT VertexIndex = 0;
    for (INT i = 0; i < Emitter->ActiveParticles; i++) {
        FParticle &Particle = Emitter->Particles(i);
        if (Particle.Flags & 1) {
            for (INT Segment = 0; Segment < Emitter->NumSegments; Segment++) {
                FLOAT Time = Max(0.f, Particle.Time
                    - Segment * Emitter->SparkData(i).TimeBetweenSegments);
                FVector Start = Emitter->SparkData(i).StartLocation
                    + Emitter->SparkData(i).StartVelocity * Time
                    + Emitter->Acceleration * Time * Time;
                Time = Max(0.f, Particle.Time
                    - (Segment + 1) * Emitter->SparkData(i).TimeBetweenSegments);
                FVector End = Emitter->SparkData(i).StartLocation
                    + Emitter->SparkData(i).StartVelocity * Time
                    + Emitter->Acceleration * Time * Time;

                FColor Color = Particle.Color;
                Vertex[VertexIndex].Position = Start;
                Vertex[VertexIndex].Color = Color;
                Vertex[VertexIndex].U = 0.f;
                Vertex[VertexIndex].V = Segment * SegmentScale;
                VertexIndex++;
                Vertex[VertexIndex].Position = End;
                Vertex[VertexIndex].Color = Color;
                Vertex[VertexIndex].U = 1.f;
                Vertex[VertexIndex].V = Segment * SegmentScale;
                VertexIndex++;
            }
        }
    }
}

#pragma pack(pop)
