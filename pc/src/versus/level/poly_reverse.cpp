// poly_reverse.cpp -- FPoly::Reverse
// Reverses the winding of a polygon: negates the normal and swaps the vertices end for end.

#include "../core/name.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "poly.h"

void FPoly::Reverse()
{
    Normal *= -1;
    INT c = NumVertices / 2;
    for (INT i = 0; i < c; i++) {
        FVector Temp;
        Temp = Vertex[i];
        Vertex[i] = Vertex[(NumVertices - 1) - i];
        Vertex[(NumVertices - 1) - i] = Temp;
    }
}
