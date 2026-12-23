// particle_records.h -- the particles of an emitter and the records that shape them
#ifndef VERSUS_PARTICLES_PARTICLE_RECORDS_H
#define VERSUS_PARTICLES_PARTICLE_RECORDS_H

#include "../math/core_math.h"
#include "../core/name.h"

class USound;

// 0xc8 bytes
struct FParticle {
    FVector Location;                       // +0x00
    FVector OldLocation;                    // +0x0c
    FVector Velocity;                       // +0x18
    FVector StartSize;                      // +0x24
    FVector SpinsPerSecond;                 // +0x30
    FVector StartSpin;                      // +0x3c
    FVector RevolutionCenter;               // +0x48
    FVector RevolutionsPerSecond;           // +0x54
    FVector RevolutionsMultiplier;          // +0x60
    FVector Size;                           // +0x6c
    FVector StartLocation;                  // +0x78
    FVector ColorMultiplier;                // +0x84
    FVector VelocityMultiplier;             // +0x90
    FVector OldMeshLocation;                // +0x9c
    FColor  Color;                          // +0xa8
    FLOAT   Time;                           // +0xac
    FLOAT   MaxLifetime;                    // +0xb0
    FLOAT   Mass;                           // +0xb4
    INT     HitCount;                       // +0xb8
    INT     flags;                          // +0xbc
    INT     Subdivision;                    // +0xc0
    INT     unk_c4;
};

// 8 bytes
struct FParticleColorScale {
    FLOAT  RelativeTime;                    // +0x00
    FColor Color;                           // +0x04
};

// 0x28 bytes
struct FParticleSound {
    USound *Sound;                          // +0x00
    FRange  Radius;                         // +0x04
    FRange  Pitch;                          // +0x0c
    INT     Weight;                         // +0x14
    FRange  Volume;                         // +0x18
    FRange  Probability;                    // +0x20
};

// 8 bytes
struct FParticleTimeScale {
    FLOAT RelativeTime;                     // +0x00
    FLOAT RelativeSize;                     // +0x04
};

// 0x10 bytes
struct FParticleRevolutionScale {
    FLOAT   RelativeTime;                   // +0x00
    FVector RelativeRevolution;             // +0x04
};

// 0x10 bytes
struct FParticleVelocityScale {
    FLOAT   RelativeTime;                   // +0x00
    FVector RelativeVelocity;               // +0x04
};

// 0x20 bytes
struct FParticleBeamEndPoint {
    FName        ActorTag;                  // +0x00
    FRangeVector offset;                    // +0x04
    FLOAT        Weight;                    // +0x1c
};

// 0x10 bytes
struct FParticleBeamScale {
    FVector FrequencyScale;                 // +0x00
    FLOAT   RelativeLength;                 // +0x0c
};

// 0x10 bytes
struct FParticleBeamData {
    FVector Location;                       // +0x00
    FLOAT   t;                              // +0x0c
};

// 0x20 bytes
struct FParticleSparkData {
    FLOAT   TimeBeforeVisible;              // +0x00
    FLOAT   TimeBetweenSegments;            // +0x04
    FVector StartLocation;                  // +0x08
    FVector StartVelocity;                  // +0x14
};

#pragma pack(push, 4)

// 0x1c bytes
struct FParticleTrailData {
    FVector Location;                       // +0x00
    FColor  Color;                          // +0x0c
    FLOAT   Size;                           // +0x10
    DOUBLE  Time;                           // +0x14, two integers in the script
};

#pragma pack(pop)

// 0x14 bytes
struct FParticleTrailInfo {
    INT     TrailIndex;                     // +0x00
    INT     NumPoints;                      // +0x04
    FVector LastLocation;                   // +0x08
};

// The vertex of a sprite, with a second set of coordinates to blend to: 0x20 bytes
struct FSpriteParticleVertex {
    FVector Position;                       // +0x00
    FColor  Color;                          // +0x0c
    FLOAT   U, V;                           // +0x10
    FLOAT   U2, V2;                         // +0x18
};

// The vertex of the trails: 0x18 bytes
struct FTrailVertex {
    FVector Position;                       // +0x00
    FColor  Color;                          // +0x0c
    FLOAT   U;                              // +0x10
    FLOAT   V;                              // +0x14
};

// The same layout again: 0x18 bytes
struct FSparkVertex {
    FVector Position;                       // +0x00
    FColor  Color;                          // +0x0c
    FLOAT   U;                              // +0x10
    FLOAT   V;                              // +0x14
};

// 0x18 bytes
struct FRainVertex {
    FVector Position;                       // +0x00
    FColor  Color;                          // +0x0c
    FLOAT   U;                              // +0x10
    FLOAT   V;                              // +0x14
};

#endif // VERSUS_PARTICLES_PARTICLE_RECORDS_H
