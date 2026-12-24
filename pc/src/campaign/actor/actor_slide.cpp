// actor_slide.cpp -- AActor: how a move goes on along what it hit
#include "../math/core_math.h"
#include "actor.h"

// AActor::SlideAlongWalls
//
// Turns a move that hit two walls: along the edge between them when they face each other, along the second one
// otherwise. It never goes against DesiredDir. HitTime is the part of the move that is done. The name is invented.
void AActor::SlideAlongWalls(const FVector &DesiredDir, FVector &Delta, const FVector &HitNormal,
                             const FVector &OldHitNormal, FLOAT HitTime)
{
    if ((OldHitNormal | HitNormal) <= 0.0f) {
        FVector Dir = HitNormal ^ OldHitNormal;
        Dir = Dir.SafeNormal();
        Delta = Dir * ((Dir | Delta) * (1.0f - HitTime));
        if ((Delta | DesiredDir) < 0.0f) {
            Delta = Delta * -1.0f;
        }
    } else {
        Delta = (Delta - HitNormal * (HitNormal | Delta)) * (1.0f - HitTime);
        if ((Delta | DesiredDir) <= 0.0f) {
            Delta = GDefaultVector;
        }
    }
}
