// versus_geometric_ladder.h -- a geometric element with a direction beside its two points: a ladder or a pipe (Versus)
#ifndef VERSUS_GEOMETRIC_LADDER_H
#define VERSUS_GEOMETRIC_LADDER_H

#include "versus_geometric_base.h"

// "LADDER"
class FLadderElement : public FGeometricElement {
public:
    FVector Start;
    FVector End;
    FVector Side;

    FLadderElement();
    FLadderElement(const FVector &InStart, const FVector &InEnd, const FVector &InSide);

    virtual UBOOL Clip(FVector &OutMin, FVector &OutMax, const FVector &Min, const FVector &Max);
    virtual void GetBounds(FVector &Min, FVector &Max);
    virtual void GetPoints(FVector *&First, FVector *&Second, FVector *&Third);
    virtual UBOOL Touches(FGeometricElement *Other);
    virtual FLOAT Distance(const FVector &Point);
    virtual INT GetKind();
    virtual UBOOL IsSame(FGeometricElement *Other);
    virtual void Log(FOutputDevice *Out);
    virtual void Draw(FGeometricCanvas *Canvas);
    virtual void Serialize(FArchive &Ar);
    virtual void FindClosest(FVector &OutPoint, FVector &OutNormal, const FVector &Point);
    virtual void GetEnds(FVector &First, FVector &Second);
};

#endif
