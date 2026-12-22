// versus_trail_emitter.cpp -- the points a trail emitter keeps for each particle
#include "versus_beam_emitter_types.h"
#include "versus_trail_emitter_types.h"

// UTrailEmitter::Initialize: makes room for every particle's points.
void UTrailEmitter::Initialize(INT InMaxParticles)
{
    UParticleEmitter::Initialize(InMaxParticles);
    TrailData.Add(MaxPointsPerTrail * InMaxParticles);
    TrailInfo.Add(InMaxParticles);
}

// UTrailEmitter::SpawnParticle: a new trail is two points at the particle.
void UTrailEmitter::SpawnParticle(INT Index, FLOAT SpawnTime, INT Flags, INT SpawnFlags,
                                  const FVector &LocalLocationOffset)
{
    UParticleEmitter::SpawnParticle(Index, SpawnTime, Flags, SpawnFlags, LocalLocationOffset);

    TrailInfo(Index).TrailIndex = 1;
    TrailInfo(Index).NumPoints = 2;
    TrailInfo(Index).LastLocation = Particles(Index).Location;

    TrailData(Index * MaxPointsPerTrail).Location = Particles(Index).Location;
    TrailData(Index * MaxPointsPerTrail).Color = Particles(Index).Color;
    TrailData(Index * MaxPointsPerTrail).Size = Particles(Index).Size.X;
    TrailData(Index * MaxPointsPerTrail).Time = Particles(Index).Time;

    TrailData(Index * MaxPointsPerTrail + 1).Location = Particles(Index).Location;
    TrailData(Index * MaxPointsPerTrail + 1).Color = Particles(Index).Color;
    TrailData(Index * MaxPointsPerTrail + 1).Size = Particles(Index).Size.X;
    TrailData(Index * MaxPointsPerTrail + 1).Time = Particles(Index).Time;
}
