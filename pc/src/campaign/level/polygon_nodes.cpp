// polygon_nodes.cpp -- the plane of a node of a model that cuts a polygon
#include "model.h"

// VIEW: methods of FPoly, to be joined with model.h and polygon.h.
class FPolySplitting : public FPoly {
public:
    INT SplitWithPlane(const FVector &InBase, const FVector &InNormal, FPoly *FrontPoly, FPoly *BackPoly,
                       INT VeryPrecise) const;                                          // 0x6fa80
    INT SplitWithNode(const UModel *Model, INT iNode, FPoly *FrontPoly, FPoly *BackPoly, INT VeryPrecise) const;
};

// FPoly::SplitWithNode: cuts the polygon with the plane of a node of a model. The name is from Versus.
INT FPolySplitting::SplitWithNode(const UModel *Model, INT iNode, FPoly *FrontPoly, FPoly *BackPoly,
                                  INT VeryPrecise) const
{
    const FBspNode &Node = Model->Nodes(iNode);
    const FBspSurf &Surf = Model->Surfs(Node.iSurf);
    return SplitWithPlane(Model->Points(Model->Verts(Node.iVertPool).pVertex), Model->Vectors(Surf.unk_c), FrontPoly,
                          BackPoly, VeryPrecise);
}

// The elements of the arrays of a model, which the compiler also kept as functions of their own.
extern const FBspNode &(TArray<FBspNode>::*const GModelNode)(INT) const = &TArray<FBspNode>::operator();
extern const FVert &(TArray<FVert>::*const GModelVert)(INT) const = &TArray<FVert>::operator();
extern const FBspSurf &(TArray<FBspSurf>::*const GModelSurf)(INT) const = &TArray<FBspSurf>::operator();
