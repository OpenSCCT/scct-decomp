// element.h -- the geometric elements ("GE") of a level
//
// A level keeps the poles, fences, ledges, ladders and pipes a player can use as geometric
// elements: two or three points each. The names of the kinds come from the lines the elements
// log ("GE ADD POLE ..."). The class and member names are invented. Offsets and vtable slots come
// from the retail code at 0x17c6c0-0x17de90 and the vtables at 0x2ff748-0x2ff8cc.
#ifndef VERSUS_GEOMETRIC_ELEMENT_H
#define VERSUS_GEOMETRIC_ELEMENT_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/archive.h"
#include "../core/output_device.h"
#include "../math/core_math.h"
#include "ladder.h"
#include "ledge.h"

// What GetKind answers: each kind of element has a bit. The names are ours.
enum EGeometricElementKind {
    GEO_Pole = 0x01,
    GEO_Fence = 0x02,
    GEO_HandOverHand = 0x04,
    GEO_Ledge = 0x08,
    GEO_Ladder = 0x10,
    GEO_Pipe = 0x20,
    GEO_ZipLine = 0x40
};

inline FLedgeElement::FLedgeElement()
{
    Start = GMath_Zero;
    End = GMath_Zero;
}
inline FLedgeElement::FLedgeElement(const FVector &InStart, const FVector &InEnd)
{
    Start = InStart;
    End = InEnd;
}

// "POLE"
class FPoleElement : public FLedgeElement {
public:
    FPoleElement() {}
    FPoleElement(const FVector &InStart, const FVector &InEnd) : FLedgeElement(InStart, InEnd) {}

    virtual INT GetKind();
    virtual void Log(FOutputDevice *Out);
    virtual void Draw(FGeometricCanvas *Canvas);
    virtual void FindClosest(FVector &OutPoint, FVector &OutNormal, const FVector &Point);
};

// "FENCE"
class FFenceElement : public FLedgeElement {
public:
    FFenceElement() {}
    FFenceElement(const FVector &InStart, const FVector &InEnd) : FLedgeElement(InStart, InEnd) {}

    virtual INT GetKind();
    virtual void Log(FOutputDevice *Out);
    virtual void Draw(FGeometricCanvas *Canvas);
};

// "HOH"
class FHandOverHandElement : public FLedgeElement {
public:
    FHandOverHandElement() {}
    FHandOverHandElement(const FVector &InStart, const FVector &InEnd)
        : FLedgeElement(InStart, InEnd) {}

    virtual INT GetKind();
    virtual void Log(FOutputDevice *Out);
    virtual void Draw(FGeometricCanvas *Canvas);
};

// "ZL"
class FZipLineElement : public FLedgeElement {
public:
    FZipLineElement() {}
    FZipLineElement(const FVector &InStart, const FVector &InEnd) : FLedgeElement(InStart, InEnd) {}

    virtual INT GetKind();
    virtual void Log(FOutputDevice *Out);
    virtual void Draw(FGeometricCanvas *Canvas);
    virtual void FindClosest(FVector &OutPoint, FVector &OutNormal, const FVector &Point);
};

inline FLadderElement::FLadderElement(const FVector &InStart, const FVector &InEnd,
    const FVector &InSide)
{
    Start = InStart;
    End = InEnd;
    Side = InSide;
}

// "PIPE"
class FPipeElement : public FLadderElement {
public:
    FPipeElement() {}
    FPipeElement(const FVector &InStart, const FVector &InEnd, const FVector &InSide)
        : FLadderElement(InStart, InEnd, InSide)
    {
    }

    virtual INT GetKind();
    virtual void Log(FOutputDevice *Out);
    virtual void Draw(FGeometricCanvas *Canvas);
};

#endif // VERSUS_GEOMETRIC_ELEMENT_H
