// particle_motion.h -- moving single points: one step in time and out of an upright cylinder
//
// Soft bodies and the loose bones of a skeletal mesh use both. The names are invented.
#ifndef CAMPAIGN_MATH_PARTICLE_MOTION_H
#define CAMPAIGN_MATH_PARTICLE_MOTION_H

#include "core_math.h"

// Moves Location on by its last movement and the acceleration (0x3f9610).
void MoveVerlet(FVector &Location, FVector &OldLocation, const FVector &Acceleration, FLOAT SquaredTime);

// Pushes Point out of the cylinder around Center by the shortest way. Returns whether it was inside (0x3fcad0).
UBOOL PushOutOfCylinder(FVector &Point, const FVector &Center, FLOAT Radius, FLOAT Height);

#endif // CAMPAIGN_MATH_PARTICLE_MOTION_H
