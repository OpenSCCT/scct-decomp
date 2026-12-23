// versus_geometric_ledge.h -- a geometric element between two points (Versus)
#ifndef VERSUS_GEOMETRIC_LEDGE_H
#define VERSUS_GEOMETRIC_LEDGE_H

#include "versus_geometric_base.h"

// "LG"
class FLedgeElement : public FGeometricElement {
public:
    FVector Start;
    FVector End;

    FLedgeElement();
    FLedgeElement(const FVector &InStart, const FVector &InEnd);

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
