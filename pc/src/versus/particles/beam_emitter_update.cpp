// beam_emitter_update.cpp -- the per-frame update of an emitter of beams
#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "beam_emitter_types.h"

enum EParticleCoordinateSystem {
    PTCS_Independent,
    PTCS_Relative
};

// Integers take the second value when both are equal; the template takes the first.
inline INT Min(INT A, INT B) { return A < B ? A : B; }

class AActor : public UObject {
public:
    BYTE unk_28[0x80 - 0x28];
    FVector Location;
    BYTE unk_8c[0xe0 - 0x8c];
    FRotator Rotation;
    BYTE unk_ec[0x2f8 - 0xec];
};

class AEmitter : public AActor {
public:
    TArray<UParticleEmitter *> Emitters;
};

// UBeamEmitter::UpdateParticles
INT UBeamEmitter::UpdateParticles(FLOAT DeltaTime)
{
    BeamValueSum = 0.0f;
    for (INT i = 0; i < BeamEndPoints.Num(); i++)
        BeamValueSum += BeamEndPoints(i).Weight;

    if (HitActors.Num() != BeamEndPoints.Num())
        UpdateActorHitList();
    if (Owner) {
        if (BranchEmitter >= 0)
            BranchEmitter = Min(BranchEmitter, Owner->Emitters.Num() - 1);

        INT Count = UParticleEmitter::UpdateParticles(DeltaTime);
        TimeSinceLastDynamicNoise += DeltaTime;

        BoundingBox.Init();
        for (INT i = 0; i < ActiveParticles; i++) {
            if (Particles(i).Flags & 1) {
                if (CoordinateSystem == PTCS_Relative) {
                    FVector Point = HFPoints(i * HighFrequencyPoints).Location + Owner->Location;
                    BoundingBox += Point;
                    Point = HFPoints((i + 1) * HighFrequencyPoints - 1).Location + Owner->Location;
                    BoundingBox += Point;
                } else {
                    BoundingBox += HFPoints(i * HighFrequencyPoints).Location;
                    BoundingBox += HFPoints((i + 1) * HighFrequencyPoints - 1).Location;
                }
            }
        }

        if (!BoundingBox.IsValid())
            return Count;

        FLOAT Size = HighFrequencyNoiseRange.GetMaxSize();
        Size += LowFrequencyNoiseRange.GetMaxSize();
        Size *= StartSizeRange.X.GetMax() * MaxSizeScale;
        BoundingBox = BoundingBox.ExpandBy(Size);
        if (CoordinateSystem == PTCS_Relative)
            BoundingBox = BoundingBox.TransformBy(FTranslationMatrix(-Owner->Location) *
                                                  FRotationMatrix(Owner->Rotation) *
                                                  FTranslationMatrix(Owner->Location));
        return Count;
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
INT Driver_UpdateParticles(UBeamEmitter *Emitter, FLOAT DeltaTime)
{
    Escape((void *)&GMath_UnitX);
    Escape((void *)&GMath_Zero);
    return Emitter->UBeamEmitter::UpdateParticles(DeltaTime);
}
