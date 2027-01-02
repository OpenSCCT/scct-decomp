// polygon_order.cpp -- which of two polygons of the editor lies in front of the other
#include "polygon.h"

// FPoly::Faces: whether another polygon reaches in front of this one while this one reaches behind it. The name is
// invented.
UBOOL FPoly::Faces(const FPoly &Test) const
{
    if (IsCoplanar(Test))
        return 0;
    UBOOL bFront = 0;
    INT i;
    for (i = 0; i < Test.NumVertices; i++) {
        if (!((Normal | (Test.Vertex[i] - Base)) < 0)) {
            bFront = 1;
            break;
        }
    }
    if (!bFront)
        return 0;
    for (i = 0; i < NumVertices; i++) {
        if (((Vertex[i] - Test.Base) | Test.Normal) < 0)
            return 1;
    }
    return 0;
}
