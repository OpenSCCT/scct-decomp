// particle_data.h -- the points that the beam and spark emitters keep (Versus)
#ifndef VERSUS_PARTICLES_PARTICLE_DATA_H
#define VERSUS_PARTICLES_PARTICLE_DATA_H

// The includer brings FVector (math/core_math.h). The names are those of Engine.BeamEmitter and
// Engine.SparkEmitter.

struct FParticleBeamData {
    FVector Location;
    FLOAT T;
};

struct FParticleSparkData {
    FLOAT TimeBeforeVisible;
    FLOAT TimeBetweenSegments;
    FVector StartLocation;
    FVector StartVelocity;
};

#endif
