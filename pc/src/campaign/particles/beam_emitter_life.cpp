// beam_emitter_life.cpp -- an emitter of beams: setting up, scaling and the actors that its beams end at
#include "../level/level.h"
#include "particle_emitter.h"

// UBeamEmitter::PostEditChange: a property was changed in the editor.
void UBeamEmitter::PostEditChange()
{
    UParticleEmitter::PostEditChange();
    CleanUp();
    Initialize(MaxParticles);
}

// UBeamEmitter::Scale: scales every length of the emitter.
void UBeamEmitter::Scale(FLOAT Factor)
{
    UParticleEmitter::Scale(Factor);
    for (INT i = 0; i < BeamEndPoints.Num(); i++)
        BeamEndPoints(i).offset *= Factor;
    BeamDistanceRange *= Factor;
    LowFrequencyNoiseRange *= Factor;
    HighFrequencyNoiseRange *= Factor;
}

// UBeamEmitter::Initialize: makes room for the points of the beams.
void UBeamEmitter::Initialize(INT InMaxParticles)
{
    UParticleEmitter::Initialize(InMaxParticles);
    if (RotatingSheets)
        SheetsUsed = RotatingSheets;
    else
        SheetsUsed = 1;
    VerticesPerParticle = HighFrequencyPoints * SheetsUsed * 2;
    IndicesPerParticle = (HighFrequencyPoints - 1) * SheetsUsed * 6;
    PrimitivesPerParticle = (HighFrequencyPoints - 1) * SheetsUsed * 2;
    HFPoints.Empty(HighFrequencyPoints * InMaxParticles);
    HFPoints.Add(HighFrequencyPoints * InMaxParticles);
    LFPoints.Empty(LowFrequencyPoints * InMaxParticles);
    LFPoints.Add(LowFrequencyPoints * InMaxParticles);
    UpdateActorHitList();
}

// UBeamEmitter::UpdateActorHitList: finds the first actor with the tag of each end point.
void UBeamEmitter::UpdateActorHitList()
{
    if (!Owner)
        return;
    HitActors.Empty(BeamEndPoints.Num());
    HitActors.Add(BeamEndPoints.Num());
    ULevel *Level = Owner->XLevel;
    for (INT i = 0; i < BeamEndPoints.Num(); i++) {
        HitActors(i) = 0;
        for (INT j = 0; j < Level->Actors.Num(); j++) {
            if (Level->Actors(j) && Level->Actors(j)->Tag == BeamEndPoints(i).ActorTag) {
                HitActors(i) = Level->Actors(j);
                break;
            }
        }
    }
}
