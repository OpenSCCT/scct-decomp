#ifndef VERSUS_LEVEL_POLY_H
#define VERSUS_LEVEL_POLY_H

struct FPlane;
class UObject;

class FPoly {
public:
    enum { MAX_VERTICES = 16, VERTEX_THRESHOLD = MAX_VERTICES - 2 };

    FVector Base;                   // +0x00
    FVector Normal;                 // +0x0C
    FVector Vertex[MAX_VERTICES];   // +0x18
    DWORD   PolyFlags;              // +0xD8
    UObject *unk_dc;                // +0xDC, saved as an object
    _WORD   NumVertices;            // +0xE0

    void Init();
    void Reverse();
    FLOAT Area();
    INT SplitWithPlaneFast(const FPlane &Plane, FPoly *FrontPoly, FPoly *BackPoly) const;
    INT Split(const FVector &Normal, const FVector &Base, INT NoOverflow);
};

#endif
