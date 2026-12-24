// spark_emitter.cpp -- an emitter of sparks: setting up, spawning, moving and the vertices of the lines
#include "particle_emitter.h"
#include "particle_buffers.h"
#include "random_ranges.h"

// USparkEmitter::PostEditChange: a property was changed in the editor.
void USparkEmitter::PostEditChange()
{
    UParticleEmitter::PostEditChange();
    CleanUp();
    Initialize(MaxParticles);
}

// USparkEmitter::UpdateParticles: moves the particles and grows the box around them by the largest size.
INT USparkEmitter::UpdateParticles(FLOAT DeltaTime)
{
    INT ActiveCount = UParticleEmitter::UpdateParticles(DeltaTime);
    BoundingBox = BoundingBox.ExpandBy(MaxSizeScale);
    return ActiveCount;
}

// USparkEmitter::SpawnParticle: a spark also keeps where and how fast it started.
void USparkEmitter::SpawnParticle(INT Index, FLOAT SpawnTime, INT Flags, INT SpawnFlags,
                                  const FVector &LocalLocationOffset)
{
    UParticleEmitter::SpawnParticle(Index, SpawnTime, Flags, SpawnFlags, LocalLocationOffset);
    SparkData(Index).TimeBeforeVisible = TimeBeforeVisibleRange.GetRand();
    SparkData(Index).TimeBetweenSegments = TimeBetweenSegmentsRange.GetRand();
    SparkData(Index).StartLocation = Particles(Index).Location;
    SparkData(Index).StartVelocity = Particles(Index).Velocity;
}

// USparkEmitter::Initialize: makes room for the sparks. Each is drawn as at least two lines.
void USparkEmitter::Initialize(INT InMaxParticles)
{
    UParticleEmitter::Initialize(InMaxParticles);
    NumSegments = (INT)Max(2.f, Max(LineSegmentsRange.Min, LineSegmentsRange.Max));
    VerticesPerParticle = NumSegments * 2;
    IndicesPerParticle = NumSegments * 2;
    PrimitivesPerParticle = NumSegments;
    SparkData.Empty(InMaxParticles);
    SparkData.Add(InMaxParticles);
}

// USparkEmitter::CleanUp
void USparkEmitter::CleanUp()
{
    UParticleEmitter::CleanUp();
    SparkData.Empty();
}

// FSparkVertexStream::GetSize
INT FSparkVertexStream::GetSize()
{
    return Emitter->VerticesPerParticle * NumParticles * sizeof(FParticleVertex);
}

// FSparkVertexStream::GetStreamData: two corners for each line of each visible spark. A corner lies where the spark was so
// many steps of time ago.
void FSparkVertexStream::GetStreamData(void *Dest, INT First, INT Count)
{
    FParticleVertex *Vertex = (FParticleVertex *)Dest;
    FLOAT SegmentScale = 1.f / Emitter->NumSegments;
    INT VertexIndex = 0;
    for (INT i = 0; i < Emitter->ActiveParticles; i++) {
        FParticle &Particle = Emitter->Particles(i);
        if (Particle.Flags & PARTICLE_Active) {
            for (INT Segment = 0; Segment < Emitter->NumSegments; Segment++) {
                FLOAT Time = Max(0.f, Particle.Time - Segment * Emitter->SparkData(i).TimeBetweenSegments);
                FVector Start = Emitter->SparkData(i).StartLocation + Emitter->SparkData(i).StartVelocity * Time +
                                Emitter->Acceleration * Time * Time;
                Time = Max(0.f, Particle.Time - (Segment + 1) * Emitter->SparkData(i).TimeBetweenSegments);
                FVector End = Emitter->SparkData(i).StartLocation + Emitter->SparkData(i).StartVelocity * Time +
                              Emitter->Acceleration * Time * Time;

                if (VertexIndex >= First && VertexIndex < First + Count) {
                    Vertex[VertexIndex].Position = Start;
                    Vertex[VertexIndex].Color = Particle.Color;
                    Vertex[VertexIndex].U = 0;
                    Vertex[VertexIndex].V = Segment * SegmentScale;
                }
                VertexIndex++;
                if (VertexIndex >= First && VertexIndex < First + Count) {
                    Vertex[VertexIndex].Position = End;
                    Vertex[VertexIndex].Color = Particle.Color;
                    Vertex[VertexIndex].U = 1;
                    Vertex[VertexIndex].V = Segment * SegmentScale;
                }
                VertexIndex++;
            }
        }
    }
}
