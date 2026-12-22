// versus_geometric_builder.h -- builds the search tree over a level's geometric elements
//
// The builder splits a working tree of its own, then writes it out as the index's nodes. The names
// are invented. Offsets come from the retail code at 0x17d9c0-0x17f620.
#ifndef VERSUS_GEOMETRIC_BUILDER_H
#define VERSUS_GEOMETRIC_BUILDER_H

struct FVector;
extern const FVector *GMath_Zero;
#define GEOMETRIC_ELEMENT_ZERO (*GMath_Zero)
#include "versus_geometric_index.h"

class FGeometricBuilder;

// A working node: a box, the elements in it, and its two halves once split.
class FGeometricBuildNode {
public:
    FGeometricBuilder *Builder;
    FVector Min;
    FVector Max;
    TArray<FGeometricElement *> *Elements;
    FGeometricBuildNode *Children[2];
    FLOAT Split;
    INT Axis;

    FGeometricBuildNode(FGeometricBuilder *InBuilder, const FVector &InMin, const FVector &InMax)
    {
        Builder = InBuilder;
        Elements = 0;
        Children[0] = 0;
        Children[1] = 0;
        Min = InMin;
        Max = InMax;
    }
    ~FGeometricBuildNode()
    {
        delete Children[0];
        delete Children[1];
        delete Elements;
    }

    void Divide(INT Depth);
    INT Measure();
    FGeometricNode *CreateNode(TArray<FGeometricListEntry> &List);
};

// Where a split could go along one axis, and how many elements span it there.
struct FSplitPoint {
    FLOAT Position;
    INT Count;

    FSplitPoint(FLOAT InPosition, INT InCount) : Position(InPosition), Count(InCount) {}
};

// An array of pointers that can free what they point to.
template<class T> class TPointerArray : public TArray<T *> {
public:
    // FAKEMATCH: the original's way of keeping an exception frame out of the caller, which is not
    // known; throw() has the same effect.
    void DeleteAll() throw()
    {
        for (INT i = 0; i < Num(); i++)
            delete (*this)(i);
    }
};

// The places along one axis at which the number of elements changes.
class FAxisProfile {
public:
    FGeometricBuildNode *Node;
    INT Axis;
    TPointerArray<FSplitPoint> Points;

    FAxisProfile(FGeometricBuildNode *InNode, INT InAxis);
    ~FAxisProfile();

    UBOOL FindBest(FLOAT &Score, FLOAT &Position);
    UBOOL ThinsAtMin();
    UBOOL ThinsAtMax();
};

class FGeometricBuilder {
public:
    FGeometricIndex *Index;
    FGeometricBuildNode *Root;
    FVector Min;
    FVector Max;
    INT Depth;
    INT MaxLeafElements;
    FLOAT MinSize;
    FLOAT Margin;
    FLOAT SizeWeight;
    FLOAT MiddleWeight;
    FLOAT CountWeight;
    INT SkipAxis[3];
    INT ListBytes;
    INT LeafBytes;
    INT SplitBytes;
    INT TotalBytes;
    INT NumEntries;
    INT NumSquaredEntries;
    INT NumLeaves;
    INT NumSplits[3];
    INT MostElements;
    INT FewestElements;
    FLOAT Mean;
    FLOAT Deviation;

    FGeometricBuilder(FGeometricIndex *InIndex);
    ~FGeometricBuilder() { delete Root; }

    void ResetCounts()
    {
        NumEntries = 0;
        NumSquaredEntries = 0;
        NumLeaves = 0;
        NumSplits[0] = 0;
        NumSplits[1] = 0;
        NumSplits[2] = 0;
        MostElements = -1000000;
        FewestElements = 1000000;
    }
    void Build(INT MaxBytes, INT MaxDepth, INT InMaxLeafElements, INT SkipX, INT SkipY, INT SkipZ,
        FLOAT Size, FLOAT SizeWeight, FLOAT MiddleWeight, FLOAT CountWeight);
};

#endif // VERSUS_GEOMETRIC_BUILDER_H
