// beam_emitter_spawning.cpp -- laying out the points of a new beam
#include <math.h>
#include "../actor/actor.h"
#include "../level/level.h"
#include "../math/app_math.h"
#include "empty_hit_result.h"
#include "particle_emitter.h"
#include "random_ranges.h"
#include "scale_steps.h"

// UBeamEmitter::SpawnParticle, vtable slot 30: picks the end of a new beam, lays the low frequency
// points along it, then the high frequency points between them, and may start a particle of the
// branch emitter at some of those. The name is the one our Versus sources give this slot.
void UBeamEmitter::SpawnParticle(INT Index, FLOAT SpawnTime, INT Flags, INT SpawnFlags,
                                 const FVector &LocalLocationOffset)
{
    UParticleEmitter::SpawnParticle(Index, SpawnTime, Flags, SpawnFlags, LocalLocationOffset);

    FParticle *P = &Particles(Index);
    FVector Direction = GDefaultVector;
    FVector EndPoint = GDefaultVector;
    INT EndPointIndex = -1;
    UBOOL bHasEndPoint = 0;

    if (DetermineEndPointBy >= PTEP_Offset && DetermineEndPointBy <= PTEP_OffsetAsAbsolute) {
        if (BeamValueSum != 0.f) {
            FLOAT Pick = appFrandRaw();
            Pick *= BeamValueSum;
            FLOAT Sum = 0.f;
            for (INT i = 0; i < BeamEndPoints.Num(); i++) {
                if (Sum < Pick && Sum + BeamEndPoints(i).Weight >= Pick) {
                    EndPointIndex = i;
                    break;
                }
                Sum += BeamEndPoints(i).Weight;
            }
        }
        if (EndPointIndex == -1 && BeamEndPoints.Num())
            EndPointIndex = 0;
    }

    switch (DetermineEndPointBy) {
    case PTEP_Velocity:
        Direction = P->Velocity * P->MaxLifetime;
        break;
    case PTEP_Distance:
        P->Velocity.Normalize();
        Direction = P->Velocity * BeamDistanceRange.GetRand();
        break;
    case PTEP_Offset:
        if (EndPointIndex != -1) {
            FVector Offset = BeamEndPoints(EndPointIndex).offset.GetRand();
            Direction = Offset;
            EndPoint = P->Location + Offset;
        }
        bHasEndPoint = 1;
        break;
    case PTEP_OffsetAsAbsolute:
        if (EndPointIndex != -1) {
            FVector Offset = BeamEndPoints(EndPointIndex).offset.GetRand();
            Direction = Offset - P->Location;
            EndPoint = Offset;
        }
        bHasEndPoint = 1;
        break;
    case PTEP_TraceOffset:
        if (EndPointIndex != -1) {
            FVector Offset = BeamEndPoints(EndPointIndex).offset.GetRand();
            Direction = Offset;
            EndPoint = P->Location + Offset;
            FEmptyCheckResult Hit;
            if (!Owner->GetLevel()->SingleLineCheck(Hit, Owner, EndPoint, P->Location, 0x17,
                                                    GDefaultVector)) {
                EndPoint = Hit.Location;
                Direction = EndPoint - P->Location;
            }
        }
        bHasEndPoint = 1;
        break;
    case PTEP_Actor: {
        AActor *HitActor = 0;
        if (EndPointIndex != -1 && EndPointIndex < HitActors.Num())
            HitActor = HitActors(EndPointIndex);
        if (HitActor) {
            Direction = HitActor->Location - P->Location;
            EndPoint = HitActor->Location;
        }
        bHasEndPoint = 1;
        break;
    }
    }

    if (NoiseDeterminesEndPoint)
        bHasEndPoint = 0;

    FLOAT HighStep = 1.f / (HighFrequencyPoints - 1);
    FLOAT LowStep = 1.f / (LowFrequencyPoints - 1);
    FLOAT Position = HighStep;
    FLOAT InvLowPoints = 1.f / LowFrequencyPoints;
    FLOAT InvHighPoints = 1.f / HighFrequencyPoints;

    FVector *LowPoint = &LFPoints(Index * LowFrequencyPoints);
    *LowPoint++ = P->Location;
    FVector LowNoise = GDefaultVector;
    for (INT Low = 1; Low < LowFrequencyPoints; Low++) {
        if (UseLowFrequencyScale) {
            FLOAT Phase = appFractional((LFScaleRepeats + 1.f) * Low * InvLowPoints);
            for (INT j = 0; j < LFScaleFactors.Num(); j++) {
                if (LFScaleFactors(j).RelativeLength >= Phase) {
                    FVector Scale2 = LFScaleFactors(j).FrequencyScale;
                    FLOAT Length2 = LFScaleFactors(j).RelativeLength;
                    FVector Scale1;
                    FLOAT Length1;
                    if (j) {
                        Scale1 = LFScaleFactors(j - 1).FrequencyScale;
                        Length1 = LFScaleFactors(j - 1).RelativeLength;
                    } else {
                        Length1 = 0.f;
                        Scale1 = FVector(1.f, 1.f, 1.f);
                    }
                    FLOAT Alpha = StepAlpha(Phase, Length1, Length2);
                    // The low frequency noise is scaled by the high frequency range here.
                    LowNoise = Lerp(Scale1, Scale2, Alpha) * HighFrequencyNoiseRange.GetRand();
                    break;
                }
            }
        } else {
            LowNoise = LowFrequencyNoiseRange.GetRand();
        }
        *LowPoint++ = P->Location + Direction * Low * LowStep + LowNoise;
    }
    if (bHasEndPoint)
        LowPoint[-1] = EndPoint;

    LowPoint = &LFPoints(Index * LowFrequencyPoints);
    FParticleBeamData *HighPoint = &HFPoints(Index * HighFrequencyPoints);
    HighPoint->Location = *LowPoint;
    HighPoint->t = 0.f;
    HighPoint++;
    FVector HighNoise = GDefaultVector;
    for (INT High = 1; High < HighFrequencyPoints; High++) {
        if (UseHighFrequencyScale) {
            FLOAT Phase = appFractional((HFScaleRepeats + 1.f) * High * InvHighPoints);
            for (INT j = 0; j < HFScaleFactors.Num(); j++) {
                if (HFScaleFactors(j).RelativeLength >= Phase) {
                    FVector Scale2 = HFScaleFactors(j).FrequencyScale;
                    FLOAT Length2 = HFScaleFactors(j).RelativeLength;
                    FVector Scale1;
                    FLOAT Length1;
                    if (j) {
                        Scale1 = HFScaleFactors(j - 1).FrequencyScale;
                        Length1 = HFScaleFactors(j - 1).RelativeLength;
                    } else {
                        Length1 = 0.f;
                        Scale1 = FVector(1.f, 1.f, 1.f);
                    }
                    FLOAT Alpha = StepAlpha(Phase, Length1, Length2);
                    HighNoise = Lerp(Scale1, Scale2, Alpha) * HighFrequencyNoiseRange.GetRand();
                    break;
                }
            }
        } else {
            HighNoise = HighFrequencyNoiseRange.GetRand();
        }

        FLOAT Alpha = (LowFrequencyPoints - 1) * Position;
        HighPoint->Location = LowPoint[0] * (1.f - Alpha) + LowPoint[1] * Alpha + HighNoise;
        HighPoint->t = High * HighStep;

        if (UseBranching) {
            if (BranchProbability.GetRand() >= appFrandRaw() && BranchEmitter >= 0) {
                UParticleEmitter *Branch = Owner->Emitters(BranchEmitter);
                if (Branch->Initialized) {
                    Branch->Owner = Owner;
                    INT Count = (INT)BranchSpawnAmountRange.GetRand();
                    for (INT j = 0; j < Count; j++) {
                        Branch->SpawnParticle(Branch->ParticleIndex, SpawnTime, 0,
                                              SPAWN_NoGlobalOffset | SPAWN_NoOwnerLocation,
                                              HighPoint->Location);
                        if (LinkupLifetime) {
                            FParticle &Linked = Branch->Particles(Branch->ParticleIndex);
                            Linked.Time = P->Time;
                            Linked.MaxLifetime = P->MaxLifetime;
                        }
                        Branch->ActiveParticles = Max(Branch->ActiveParticles,
                                                      Branch->ParticleIndex + 1);
                        Branch->ParticleIndex = (Branch->ParticleIndex + 1) %
                                                Branch->MaxActiveParticles;
                    }
                }
            }
        }

        HighPoint++;
        Position += HighStep;
        if (Position > LowStep) {
            Position -= LowStep;
            LowPoint++;
        }
    }
    if (bHasEndPoint)
        HighPoint[-1].Location = EndPoint;
}
