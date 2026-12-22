// versus_beam_emitter_spawn_particle.cpp -- laying out the points of a new beam
#define VECTOR_COPY_CONSTRUCTOR    // its copies of a vector load each member from the source
#include "versus_beam_emitter_types.h"

extern "C" __declspec(dllimport) int __cdecl rand(void);
extern "C" __declspec(dllimport) double __cdecl floor(double);

extern const FLOAT InvRandMax;    // 1 / 32768, kept in a variable; name invented
inline FLOAT appFrand() { return rand() * InvRandMax; }
inline INT appFloor(FLOAT Value) { return (INT)floor(Value); }
inline FLOAT appFractional(FLOAT Value) { return Value - appFloor(Value); }

inline FLOAT FRange::GetRand() const { return Min + (Max - Min) * appFrand(); }

// The vector one, one, one, which the engine reaches through a pointer.
extern const FVector *GHSVWhite;

// How to place a new particle, besides its location offset. The names are invented.
enum { SPAWN_NoGlobalOffset = 1, SPAWN_NoOwnerLocation = 2 };

struct FCheckResult {
    FCheckResult *Next;
    AActor *Actor;
    FVector Location;
    FVector Normal;
    BYTE unk_20[0x38 - 0x20];
};

class ULevel : public UObject {
public:
    // RVA 0x11d200. Returns zero when something stops the line.
    UBOOL SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                          const FVector &Start, DWORD TraceFlags, const FVector &Extent);
};

class AActor : public UObject {
public:
    ULevel *GetLevel() const { return XLevel; }

    // Its name in the executable is known only by its index.
    void UnkEvent_109b2a60(AActor *Other, INT EventInstigator);     // RVA 0xb2a60

    BYTE unk_28[0x80 - 0x28];
    FVector Location;
    BYTE unk_8c[0x1a4 - 0x8c];
    ULevel *XLevel;
    BYTE unk_1a8[0x2f8 - 0x1a8];
};

class AEmitter : public AActor {
public:
    TArray<UParticleEmitter *> Emitters;
};

// UBeamEmitter::SpawnParticle: picks the end of a new beam, lays the low frequency points along it,
// then the high frequency points between them, and may start a branch at some of those.
void UBeamEmitter::SpawnParticle(INT Index, FLOAT SpawnTime, INT Flags, INT SpawnFlags,
                                 const FVector &LocalLocationOffset)
{
    UParticleEmitter::SpawnParticle(Index, SpawnTime, Flags, SpawnFlags, LocalLocationOffset);

    FParticle *P = &Particles(Index);
    FVector Direction = *GMath_Zero;
    FVector EndPoint = *GMath_Zero;
    INT EndPointIndex = -1;
    UBOOL bHasEndPoint = 0;

    if (DetermineEndPointBy >= PTEP_Offset && DetermineEndPointBy <= PTEP_OffsetAsAbsolute) {
        if (BeamValueSum != 0.0f) {
            FLOAT Pick = appFrand();
            Pick *= BeamValueSum;
            FLOAT Sum = 0.0f;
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
            FVector Offset = BeamEndPoints(EndPointIndex).Offset.GetRand();
            Direction = Offset;
            EndPoint = P->Location + Offset;
        }
        bHasEndPoint = 1;
        break;
    case PTEP_OffsetAsAbsolute:
        if (EndPointIndex != -1) {
            FVector Offset = BeamEndPoints(EndPointIndex).Offset.GetRand();
            Direction = Offset - P->Location;
            EndPoint = Offset;
        }
        bHasEndPoint = 1;
        break;
    case PTEP_TraceOffset:
        if (EndPointIndex != -1) {
            FVector Offset = BeamEndPoints(EndPointIndex).Offset.GetRand();
            Direction = Offset;
            EndPoint = P->Location + Offset;
            FCheckResult Hit;
            if (!Owner->GetLevel()->SingleLineCheck(Hit, Owner, EndPoint, P->Location,
                                                      0xdf, *GMath_Zero)) {
                EndPoint = Hit.Location;
                Direction = Hit.Location - P->Location;
            }
        }
        bHasEndPoint = 1;
        break;
    case PTEP_Actor:
        if (EndPointIndex != -1 && EndPointIndex < HitActors.Num() && HitActors(EndPointIndex)) {
            Direction = HitActors(EndPointIndex)->Location - P->Location;
            EndPoint = HitActors(EndPointIndex)->Location;
            if (TriggerEndpoint)
                HitActors(EndPointIndex)->UnkEvent_109b2a60(Owner, 0);
        }
        bHasEndPoint = 1;
        break;
    }

    if (NoiseDeterminesEndPoint)
        bHasEndPoint = 0;

    FLOAT HighStep = 1.0f / (HighFrequencyPoints - 1);
    FLOAT LowStep = 1.0f / (LowFrequencyPoints - 1);
    FLOAT Position = HighStep;
    FLOAT InvLowPoints = 1.0f / LowFrequencyPoints;
    FLOAT InvHighPoints = 1.0f / HighFrequencyPoints;

    FVector *LowPoint = &LFPoints(Index * LowFrequencyPoints);
    *LowPoint++ = P->Location;
    FVector LowNoise = *GMath_Zero;
    for (INT Low = 1; Low < LowFrequencyPoints; Low++) {
        if (UseLowFrequencyScale) {
            FLOAT Phase = appFractional((LFScaleRepeats + 1.0f) * Low * InvLowPoints);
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
                        Length1 = 0.0f;
                        Scale1 = *GHSVWhite;
                    }
                    FLOAT Alpha;
                    if (Length2 != 0.0f)
                        Alpha = (Phase - Length1) / (Length2 - Length1);
                    else
                        Alpha = 1.0f;
                    // The low frequency noise is scaled by the high frequency range here.
                    LowNoise = (Scale1 + (Scale2 - Scale1) * Alpha) *
                               HighFrequencyNoiseRange.GetRand();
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
    HighPoint->T = 0.0f;
    HighPoint++;
    FVector HighNoise = *GMath_Zero;
    for (INT High = 1; High < HighFrequencyPoints; High++) {
        if (UseHighFrequencyScale) {
            FLOAT Phase = appFractional((HFScaleRepeats + 1.0f) * High * InvHighPoints);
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
                        Length1 = 0.0f;
                        Scale1 = *GHSVWhite;
                    }
                    FLOAT Alpha;
                    if (Length2 != 0.0f)
                        Alpha = (Phase - Length1) / (Length2 - Length1);
                    else
                        Alpha = 1.0f;
                    HighNoise = (Scale1 + (Scale2 - Scale1) * Alpha) *
                                HighFrequencyNoiseRange.GetRand();
                    break;
                }
            }
        } else {
            HighNoise = HighFrequencyNoiseRange.GetRand();
        }

        FLOAT Alpha = (LowFrequencyPoints - 1) * Position;
        HighPoint->Location = LowPoint[0] * (1.0f - Alpha) + LowPoint[1] * Alpha + HighNoise;
        HighPoint->T = High * HighStep;

        if (UseBranching && High > BranchHFPointsRange.Max
            && High < BranchHFPointsRange.Min) {
            if (BranchProbability.GetRand() >= appFrand() && BranchEmitter >= 0) {
                UParticleEmitter *Branch = Owner->Emitters(BranchEmitter);
                if (Branch->Initialized && Branch != this) {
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
        if (Position >= LowStep) {
            Position -= LowStep;
            LowPoint++;
        }
    }
    if (bHasEndPoint)
        HighPoint[-1].Location = EndPoint;
}

// Scaffolding for the link, not part of the unit.
void Escape(const FVector **);
void EscapeM(FVector (FVector::*)(const FVector &) const);
void Driver_SpawnParticle(UBeamEmitter *Emitter, INT Index, FLOAT SpawnTime, const FVector &Offset)
{
    Escape(&GMath_Zero);
    EscapeM(&FVector::operator-);
    Escape(&GHSVWhite);
    Emitter->UBeamEmitter::SpawnParticle(Index, SpawnTime, 0, 0, Offset);
}
