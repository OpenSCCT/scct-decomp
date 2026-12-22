// versus_geometric_edges.cpp -- ordering the edges of geometric elements along an axis
//
// The builder of a level's search tree sorts these to find the places it can split. Names are
// invented.

typedef float FLOAT;
typedef int INT;

// Where an element begins or ends along the axis.
struct FElementEdge {
    FLOAT Position;
    INT Kind;
};

// CompareElementEdges
// Orders edges by position for qsort.
int __cdecl CompareElementEdges(const void *A, const void *B)
{
    if (((const FElementEdge *)A)->Position > ((const FElementEdge *)B)->Position)
        return 1;
    if (((const FElementEdge *)A)->Position < ((const FElementEdge *)B)->Position)
        return -1;
    return 0;
}
