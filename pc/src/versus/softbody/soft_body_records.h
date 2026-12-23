// soft_body_records.h -- the particles and links of a soft body
#ifndef VERSUS_SOFTBODY_SOFT_BODY_RECORDS_H
#define VERSUS_SOFTBODY_SOFT_BODY_RECORDS_H

#include "../math/core_math.h"

class AActor;

// 0x48 bytes
struct FESBParticle {
    BYTE    bFixed : 1;                     // +0x00
    FVector Location;                       // +0x04
    FVector OldLocation;                    // +0x10
    FVector Acceleration;                   // +0x1c
    FVector ConstantForce;                  // +0x28
    FVector Force;                          // +0x34
    FLOAT   U;                              // +0x40
    FLOAT   V;                              // +0x44

    FESBParticle(DWORD bInFixed, const FVector &InLocation, FLOAT InU, FLOAT InV);
    const FVector &GetLocation() const { return Location; }
    FLOAT GetU() const { return U; }
    FLOAT GetV() const { return V; }
    void Bound()
    {
        Location = Location.BoundToCube(1000.f);
        OldLocation = OldLocation.BoundToCube(1000.f);
    }
};

// Two particles and the distance between them: 0xc bytes
struct FESBLink {
    INT   A;                                // +0x00
    INT   B;                                // +0x04
    FLOAT Length;                           // +0x08
};

// An actor that hangs on a particle: 0x10 bytes
struct FSBAttachment {
    AActor *AttachedActor;                  // +0x00
    INT     Hook;                           // +0x04
    INT     TargetX;                        // +0x08
    INT     TargetZ;                        // +0x0c
};

#endif // VERSUS_SOFTBODY_SOFT_BODY_RECORDS_H
