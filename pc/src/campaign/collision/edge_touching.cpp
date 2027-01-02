// edge_touching.cpp -- whether two edges of a level meet
#include "edge_shapes.h"
#include "../level/polygon.h"

// How near the ends of two edges lie when the edges touch.
#define TOUCHING_EDGE_DISTANCE 2.0f

// GELedgeGrab::Touches -- whether two edges share an end. The name is invented.
UBOOL GELedgeGrab::Touches(GEdge *Other)
{
    GELedgeGrab *Ledge = (GELedgeGrab *)Other;
    UBOOL bTouches = 0;
    if (FPointsAreNear(Start, Ledge->Start, TOUCHING_EDGE_DISTANCE)
        || FPointsAreNear(Start, Ledge->End, TOUCHING_EDGE_DISTANCE)
        || FPointsAreNear(End, Ledge->Start, TOUCHING_EDGE_DISTANCE)
        || FPointsAreNear(End, Ledge->End, TOUCHING_EDGE_DISTANCE)) {
        bTouches = 1;
    }
    return bTouches;
}
