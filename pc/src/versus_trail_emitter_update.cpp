// versus_trail_emitter_update.cpp -- moves the head of a particle's trail
#include "versus_beam_emitter_types.h"
#include "versus_trail_emitter_types.h"

class ALevelInfo {
public:
    BYTE unk_0[0x3b0];
    FLOAT TimeSeconds;
};

class AEmitter {
public:
    BYTE unk_0[0x1a0];
    ALevelInfo *Level;
};

inline FLOAT Square(FLOAT Value) { return Value * Value; }
inline FLOAT SizeSquared(const FVector &V) { return Square(V.X) + Square(V.Y) + Square(V.Z); }

// One element of an array.
template <class T> inline T &Element(TArray<T> &Array, INT Index)
{
    T *Item = &((T *)Array.Data)[Index];
    return *Item;
}

// UTrailEmitter, virtual slot 30: moves the first point of a particle's trail to the particle and
// starts a new point when it has moved far enough from the last one.
void UTrailEmitter::UpdateTrail(FLOAT DeltaTime, INT Index)
{
    FParticle &Particle = Particles(Index);
    INT TrailIndex = Element(TrailInfo, Index).TrailIndex;
    INT NumPoints = Element(TrailInfo, Index).NumPoints;
    INT FirstPoint = Index * MaxPointsPerTrail;

    if (SizeSquared(Element(TrailInfo, Index).LastLocation - Particle.Location)
        >= Square(DistanceThreshold)) {
        TrailIndex++;
        if (TrailIndex == MaxPointsPerTrail)
            TrailIndex = 0;
        NumPoints++;
        if (NumPoints > MaxPointsPerTrail)
            NumPoints = MaxPointsPerTrail;
        FVector &LastLocation = Element(TrailInfo, Index).LastLocation;
        LastLocation = Particle.Location;
    }

    FParticleTrailData *Points = &Element(TrailData, FirstPoint);
    Points[TrailIndex].Location = Particle.Location;
    Element(TrailData, FirstPoint + TrailIndex).Color = Particle.Color;
    Element(TrailData, FirstPoint + TrailIndex).Size = Particle.Size.X;
    Element(TrailData, FirstPoint + TrailIndex).Time = Owner->Level->TimeSeconds;
    Element(TrailInfo, Index).NumPoints = NumPoints;
    Element(TrailInfo, Index).TrailIndex = TrailIndex;
}
