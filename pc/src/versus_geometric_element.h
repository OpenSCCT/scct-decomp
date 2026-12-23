// versus_geometric_element.h -- the geometric elements ("GE") of a level
//
// A level keeps the poles, fences, ledges, ladders and pipes a player can use as geometric
// elements: two or three points each. The names of the kinds come from the lines the elements
// log ("GE ADD POLE ..."). The class and member names are invented. Offsets and vtable slots come
// from the retail code at 0x17c6c0-0x17de90 and the vtables at 0x2ff748-0x2ff8cc.
#ifndef VERSUS_GEOMETRIC_ELEMENT_H
#define VERSUS_GEOMETRIC_ELEMENT_H

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_archive.h"
#include "versus_core_output_device.h"
#include "versus_core_math.h"
#include "versus_geometric_ladder.h"
#include "versus_geometric_ledge.h"

// The engine's zero vector is reached through a pointer. A source that needs that pointer reloaded
// (the serializer, whose constructors read it twice) names it itself before including this header.

inline FLedgeElement::FLedgeElement()
{
    Start = GMath_Zero;
    End = GMath_Zero;
}
#ifdef GEOMETRIC_ELEMENT_FROM_POINTS
inline FLedgeElement::FLedgeElement(const FVector &InStart, const FVector &InEnd)
{
    Start = InStart;
    End = InEnd;
}
#endif

// "POLE"
class FPoleElement : public FLedgeElement {
public:
#ifdef GEOMETRIC_ELEMENT_FROM_POINTS
    FPoleElement(const FVector &InStart, const FVector &InEnd) : FLedgeElement(InStart, InEnd) {}
#endif

    virtual INT GetKind();
    virtual void Log(FOutputDevice *Out);
    virtual void Draw(FGeometricCanvas *Canvas);
    virtual void FindClosest(FVector &OutPoint, FVector &OutNormal, const FVector &Point);
};

// "FENCE"
class FFenceElement : public FLedgeElement {
public:
#ifdef GEOMETRIC_ELEMENT_FROM_POINTS
    FFenceElement(const FVector &InStart, const FVector &InEnd) : FLedgeElement(InStart, InEnd) {}
#endif

    virtual INT GetKind();
    virtual void Log(FOutputDevice *Out);
    virtual void Draw(FGeometricCanvas *Canvas);
};

// "HOH"
class FHandOverHandElement : public FLedgeElement {
public:
#ifdef GEOMETRIC_ELEMENT_FROM_POINTS
    FHandOverHandElement(const FVector &InStart, const FVector &InEnd)
        : FLedgeElement(InStart, InEnd) {}
#endif

    virtual INT GetKind();
    virtual void Log(FOutputDevice *Out);
    virtual void Draw(FGeometricCanvas *Canvas);
};

// "ZL"
class FZipLineElement : public FLedgeElement {
public:
#ifdef GEOMETRIC_ELEMENT_FROM_POINTS
    FZipLineElement(const FVector &InStart, const FVector &InEnd) : FLedgeElement(InStart, InEnd) {}
#endif

    virtual INT GetKind();
    virtual void Log(FOutputDevice *Out);
    virtual void Draw(FGeometricCanvas *Canvas);
    virtual void FindClosest(FVector &OutPoint, FVector &OutNormal, const FVector &Point);
};

#ifdef GEOMETRIC_ELEMENT_FROM_POINTS
inline FLadderElement::FLadderElement(const FVector &InStart, const FVector &InEnd,
    const FVector &InSide)
{
    Start = InStart;
    End = InEnd;
    Side = InSide;
}
#endif

// Not an inline constructor: retail calls it for ladders and for pipes. The tree's sources, which
// only create elements from their points, leave it out.
#ifndef GEOMETRIC_ELEMENT_FROM_POINTS
FLadderElement::FLadderElement()
{
    Start = GMath_Zero;
    End = GMath_Zero;
    Side = GMath_Zero;
}
#endif

// "PIPE"
class FPipeElement : public FLadderElement {
public:
#ifdef GEOMETRIC_ELEMENT_FROM_POINTS
    FPipeElement(const FVector &InStart, const FVector &InEnd, const FVector &InSide)
        : FLadderElement(InStart, InEnd, InSide)
    {
    }
#endif

    virtual INT GetKind();
    virtual void Log(FOutputDevice *Out);
    virtual void Draw(FGeometricCanvas *Canvas);
};

#endif // VERSUS_GEOMETRIC_ELEMENT_H
