// versus_geometric_edge.h -- where an element of the search tree begins or ends along an axis
//
// The name is invented.
#ifndef VERSUS_GEOMETRIC_EDGE_H
#define VERSUS_GEOMETRIC_EDGE_H

#include "unreal_types.h"

struct FElementEdge {
    FLOAT Position;
    INT Kind; // 1 begins, 2 ends, 3 both at once

    FElementEdge(FLOAT InPosition, INT InKind) : Position(InPosition), Kind(InKind) {}
};

#endif
