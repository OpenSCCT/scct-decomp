// geometric_canvas.h -- what a level's geometric elements draw themselves with
//
// The names are invented. Slots and arguments come from the elements' and the tree nodes' drawing
// code at 0x17c750-0x17e63c.
#ifndef VERSUS_GEOMETRIC_GEOMETRIC_CANVAS_H
#define VERSUS_GEOMETRIC_GEOMETRIC_CANVAS_H

#include "geometric_base.h"

// A colour with its opacity.
struct FGeometricColor {
    FLOAT R, G, B, A;

    FGeometricColor(FLOAT InR, FLOAT InG, FLOAT InB, FLOAT InA) : R(InR), G(InG), B(InB), A(InA) {}
};

// Slot 1 is not used by the elements. The first argument names the element that is drawn, if any.
class FGeometricCanvas {
public:
    virtual void DrawLine(FGeometricElement *Element, const FVector &Start, const FVector &End,
        const FGeometricColor &Color) = 0;
    virtual void VirtualSlot1() = 0;
    virtual void DrawQuad(FGeometricElement *Element, const FVector &A, const FVector &B,
        const FVector &C, const FVector &D, const FGeometricColor &Color) = 0;
};

#endif // VERSUS_GEOMETRIC_CANVAS_H
