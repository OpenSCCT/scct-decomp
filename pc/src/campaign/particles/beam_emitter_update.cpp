// beam_emitter_update.cpp -- moving the beams of an emitter and the box around them
#include "../math/app_math.h"
#include "particle_emitter.h"
#include "range_limits.h"

// UBeamEmitter::UpdateParticles: moves the particles, then puts the box around the ends of the beams.
INT UBeamEmitter::UpdateParticles(FLOAT DeltaTime)
{
    BeamValueSum = 0.f;
    for (INT i = 0; i < BeamEndPoints.Num(); i++)
        BeamValueSum += BeamEndPoints(i).Weight;

    if (HitActors.Num() != BeamEndPoints.Num())
        UpdateActorHitList();
    if (Owner) {
        if (BranchEmitter >= 0)
            BranchEmitter = Clamp(BranchEmitter, 0, Owner->Emitters.Num() - 1);

        INT ActiveCount = UParticleEmitter::UpdateParticles(DeltaTime);

        BoundingBox.Init();
        for (INT i = 0; i < ActiveParticles; i++) {
            if (Particles(i).Flags & PARTICLE_Active) {
                if (CoordinateSystem == PTCS_Relative) {
                    BoundingBox += HFPoints(i * HighFrequencyPoints).Location + Owner->Location;
                    BoundingBox += HFPoints((i + 1) * HighFrequencyPoints - 1).Location + Owner->Location;
                } else {
                    BoundingBox += HFPoints(i * HighFrequencyPoints).Location;
                    BoundingBox += HFPoints((i + 1) * HighFrequencyPoints - 1).Location;
                }
            }
        }

        FLOAT Size = HighFrequencyNoiseRange.GetMaxSize();
        Size += LowFrequencyNoiseRange.GetMaxSize();
        BoundingBox = BoundingBox.ExpandBy(StartSizeRange.X.GetMax() * MaxSizeScale * Size);
        if (CoordinateSystem == PTCS_Relative)
            BoundingBox = BoundingBox.TransformBy(FTranslationMatrix(-Owner->Location) * FRotationMatrix(Owner->Rotation) *
                                                  FTranslationMatrix(Owner->Location));
        return ActiveCount;
    }
    return 0;
}
