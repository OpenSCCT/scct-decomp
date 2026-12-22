// versus_geometric_builder.cpp -- builds the search tree of a level's geometric index
//
// The index hands its elements to a builder, which splits their box until every part holds few
// elements or a limit is reached. Names are invented.
#include "versus_geometric_builder.h"

extern "C" double __cdecl sqrt(double);

template<class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template<class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }

// FGeometricBuilder::Build
// Rebuilds the working tree one level deeper at a time until a limit is reached.
void FGeometricBuilder::Build(INT MaxBytes, INT MaxDepth, INT InMaxLeafElements, INT SkipX,
    INT SkipY, INT SkipZ, FLOAT Size, FLOAT InSizeWeight, FLOAT InMiddleWeight,
    FLOAT InCountWeight)
{
    INT i;

    MaxLeafElements = InMaxLeafElements;
    SkipAxis[0] = SkipX;
    SkipAxis[1] = SkipY;
    SkipAxis[2] = SkipZ;
    MinSize = Size * 0.1f;
    Margin = Size * 0.01f;
    SizeWeight = InSizeWeight;
    MiddleWeight = InMiddleWeight;
    CountWeight = InCountWeight;
    if (Index->Elements.Num() == 0)
        return;
    Min.X = 1e20f;
    Min.Y = 1e20f;
    Min.Z = 1e20f;
    Max.X = -1e20f;
    Max.Y = -1e20f;
    Max.Z = -1e20f;
    for (i = 0; i < Index->Elements.Num(); i++) {
        FVector ElementMin, ElementMax;
        Index->Elements(i)->GetBounds(ElementMin, ElementMax);
        Min.X = ::Min(Min.X, ElementMin.X);
        Min.Y = ::Min(Min.Y, ElementMin.Y);
        Min.Z = ::Min(Min.Z, ElementMin.Z);
        Max.X = ::Max(Max.X, ElementMax.X);
        Max.Y = ::Max(Max.Y, ElementMax.Y);
        Max.Z = ::Max(Max.Z, ElementMax.Z);
    }
    if (Max.X - Min.X == 0.f)
        Max.X = Min.X + MinSize;
    if (Max.Y - Min.Y == 0.f)
        Max.Y = Min.Y + MinSize;
    if (Max.Z - Min.Z == 0.f)
        Max.Z = Min.Z + MinSize;
    Root = new FGeometricBuildNode(this, Min, Max);
    Root->Elements = new TArray<FGeometricElement *>;
    for (i = 0; i < Index->Elements.Num(); i++)
        Root->Elements->AddItem(Index->Elements(i));
    INT LastBytes = -1;
    TotalBytes = 0;
    Depth = 1;
    MostElements = 10000000;
    while (TotalBytes < MaxBytes && MostElements > InMaxLeafElements && Depth <= MaxDepth
        && TotalBytes != LastBytes) {
        LastBytes = TotalBytes;
        // FAKEMATCH: the original is ResetCounts called on this, in Build (0x17da90). The pointer
        // decides the order in which the three split counts are loaded below.
        FGeometricBuilder *Self = this;
        Self->ResetCounts();
        Root->Divide(0);
        Root->Measure();
        ListBytes = NumEntries * sizeof(FGeometricElement *);
        LeafBytes = (NumLeaves + 1) * sizeof(FGeometricLeaf);
        SplitBytes = (NumSplits[0] + NumSplits[1] + NumSplits[2]) * sizeof(FGeometricSplit);
        TotalBytes = ListBytes + LeafBytes + SplitBytes;
        Mean = (FLOAT)NumEntries / (FLOAT)NumLeaves;
        FLOAT Spread = sqrt((FLOAT)NumSquaredEntries / (FLOAT)NumLeaves - Mean * Mean);
        Deviation = Spread;
        Depth++;
    }
    Depth--;
    Index->List.Empty(NumEntries);
    Index->Root = Root->CreateNode(Index->List);
    Index->Min = Min;
    Index->Max = Max;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *Address);

void Driver_GeometricBuilder(FGeometricBuilder *Builders, INT *Sizes, FLOAT *Weights)
{
    Builders[0].Build(Sizes[0], Sizes[1], Sizes[2], 0, 0, 0, Weights[0], Weights[1], Weights[2],
        Weights[3]);
    Builders[1].Build(Sizes[3], Sizes[4], Sizes[5], 0, 0, 0, Weights[4], Weights[5], Weights[6],
        Weights[7]);
    Escape(&GMalloc);
}
