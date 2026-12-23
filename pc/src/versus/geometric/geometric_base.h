// geometric_base.h -- one geometric element of a level: a ledge, pole, fence, pipe or ladder
// (Versus)
#ifndef VERSUS_GEOMETRIC_GEOMETRIC_BASE_H
#define VERSUS_GEOMETRIC_GEOMETRIC_BASE_H

// The includer brings FVector. The class and member names are invented. Offsets and slots
// come from the retail code at 0x17a7f0-0x17de90 and the tables at 0x2ff748-0x2ff8cc.

#include "../../unreal_types.h"

class FArchive;
class FGeometricCanvas;
class FOutputDevice;

// One geometric element of a level.
class FGeometricElement {
public:
    INT unk_4;
    DWORD Flags;
    INT unk_c;
    BYTE unk_10;

    FGeometricElement() : Flags(0), unk_c(0), unk_10(0) {}

    // Gives the bounds of the part of the element inside a box, if there is any.
    virtual UBOOL Clip(FVector &OutMin, FVector &OutMax, const FVector &Min,
        const FVector &Max) = 0;
    virtual void GetBounds(FVector &Min, FVector &Max) = 0;
    virtual UBOOL IsDisabled();
    virtual void Enable();
    virtual void GetPoints(FVector *&First, FVector *&Second, FVector *&Third) = 0;
    virtual UBOOL Touches(FGeometricElement *Other) = 0;
    virtual FLOAT Distance(const FVector &Point) = 0;
    virtual INT GetKind() = 0;
    virtual UBOOL IsSame(FGeometricElement *Other) = 0;
    virtual void Log(FOutputDevice *Out);
    virtual void Draw(FGeometricCanvas *Canvas) = 0;
    virtual void Serialize(FArchive &Ar) = 0;
    // Gives the element's point closest to another, and the direction the element is used from.
    virtual void FindClosest(FVector &OutPoint, FVector &OutNormal, const FVector &Point) = 0;
    virtual void GetEnds(FVector &First, FVector &Second) = 0;
};

#endif
