// versus_beam_emitter_setup.cpp -- preparing and scaling an emitter of beams
#include "versus_beam_emitter_types.h"

class ULevel : public UObject {
public:
    BYTE unk_28[0x2c - 0x28];
    TArray<class AActor *> Actors;
};

class AActor : public UObject {
public:
    BYTE unk_28[0x1a4 - 0x28];
    ULevel *XLevel;
    BYTE unk_1a8[0x2bc - 0x1a8];
    FName Tag;
};

class AEmitter : public AActor {
};

// UBeamEmitter::Initialize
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
    HFPoints.Add(HighFrequencyPoints * InMaxParticles);
    LFPoints.Add(LowFrequencyPoints * InMaxParticles);
    UpdateActorHitList();
}

// UBeamEmitter::UpdateActorHitList
void UBeamEmitter::UpdateActorHitList()
{
    if (!Owner)
        return;
    HitActors.Empty();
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

// UBeamEmitter::VirtualSlot25
// Scales every length of the emitter.
void UBeamEmitter::VirtualSlot25(FLOAT Scale)
{
    UParticleEmitter::VirtualSlot25(Scale);
    for (INT i = 0; i < BeamEndPoints.Num(); i++)
        BeamEndPoints(i).Offset *= Scale;
    BeamDistanceRange *= Scale;
    LowFrequencyNoiseRange *= Scale;
    HighFrequencyNoiseRange *= Scale;
}
