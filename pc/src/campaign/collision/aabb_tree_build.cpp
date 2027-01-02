// aabb_tree_build.cpp -- cuts the box of a tree in two again and again until few objects are left in each part
//
// All names in this file are invented.
#include "world_tree_views.h"
#include "../math/app_math.h"
#include "../core/array_iterator.h"
#include "../core/sort.h"

struct FTreeBuilder;

// A box while the tree is built: 0x30 bytes
struct FBuildNode {
    FTreeBuilder          *Builder;         // 0x00
    FVector                Min;             // 0x04
    FVector                Max;             // 0x10
    TArray<AABTObjectRef> *Objects;         // 0x1c, 0 for a box that is cut
    FBuildNode            *Children[2];     // 0x20
    FLOAT                  Plane;           // 0x28
    INT                    Axis;            // 0x2c

    FBuildNode(FTreeBuilder *InBuilder, const FVector &InMin, const FVector &InMax);    // 0x1df610
    ~FBuildNode()                           // 0x1e1cc0
    {
        delete Children[0];
        delete Children[1];
        delete Objects;
    }
    INT       Count();                      // 0x1df660
    AABTNode *CreateNode();                 // 0x1e11b0
    void      Cut(INT Depth);               // 0x1e1d70
};

// Frees everything that the pointers of an array point to.
template<class T> inline void DeleteItems(TArray<T *> &Array)
{
    for (INT i = 0; i < Array.Num(); i++) {
        delete Array(i);
    }
}

// Where an object begins or ends along an axis
enum {
    Edge_Begin = 1,
    Edge_End = 2,
    Edge_Flat = 3       // both at once
};
struct FObjectEdge {
    FLOAT Position;
    INT   Kind;

    FObjectEdge(FLOAT InPosition, INT InKind) : Position(InPosition), Kind(InKind) {}
};

// A place for a cut, with the number of objects there
struct FCutPlace {
    FLOAT Position;
    INT   Count;

    FCutPlace(FLOAT InPosition, INT InCount) : Position(InPosition), Count(InCount) {}
};

// The places along one axis at which a box can be cut
struct FCutFinder {
    FBuildNode          *Node;              // 0x00
    INT                  Axis;              // 0x04
    TArray<FCutPlace *>  Places;            // 0x08

    FCutFinder(FBuildNode *InNode, INT InAxis);                 // 0x1e18b0
    ~FCutFinder()                                               // 0x1e1c50
    {
        DeleteItems(Places);
    }
    UBOOL FindBest(FLOAT &Score, FLOAT &Position);              // 0x1e0450
    UBOOL HasFewerNearMin();                                    // 0x1e05c0
    UBOOL HasFewerNearMax();                                    // 0x1df6f0
};

// Builds a tree: 0x80 bytes
struct FTreeBuilder {
    AABT       *Tree;                       // 0x00
    FBuildNode *Root;                       // 0x04
    FVector     Min;                        // 0x08, the box around all objects
    FVector     Max;                        // 0x14
    INT         MaxDepth;                   // 0x20
    INT         MinObjects;                 // 0x24, a box with so few is not cut
    FLOAT       MinSize;                    // 0x28
    FLOAT       MinDistance;                // 0x2c, from a cut to the sides of its box
    FLOAT       SizeWeight;                 // 0x30
    FLOAT       CenterWeight;               // 0x34
    FLOAT       CountWeight;                // 0x38
    UBOOL       bSkipAxis[3];               // 0x3c
    INT         ObjectMemory;               // 0x48
    INT         LeafMemory;                 // 0x4c
    INT         ParentMemory;               // 0x50
    INT         TotalMemory;                // 0x54
    INT         NumObjects;                 // 0x58, in all leaves
    INT         SumOfSquares;               // 0x5c
    INT         NumLeaves;                  // 0x60
    INT         NumParentsX;                // 0x64
    INT         NumParentsY;                // 0x68
    INT         NumParentsZ;                // 0x6c
    INT         MostObjects;                // 0x70, in one leaf
    INT         FewestObjects;              // 0x74
    FLOAT       Average;                    // 0x78
    FLOAT       Deviation;                  // 0x7c

    FTreeBuilder(AABT *InTree);             // 0x1df570
    ~FTreeBuilder() { delete Root; }
    void ClearCounts()
    {
        NumObjects = 0;
        SumOfSquares = 0;
        NumLeaves = 0;
        NumParentsX = 0;
        NumParentsY = 0;
        NumParentsZ = 0;
        MostObjects = -1000000;
        FewestObjects = 1000000;
    }
    void Build(INT MaxMemory, INT DepthLimit, INT InMinObjects, UBOOL bSkipX, UBOOL bSkipY, UBOOL bSkipZ, FLOAT Size,
               FLOAT InSizeWeight, FLOAT InCenterWeight, FLOAT InCountWeight);              // 0x1e2250
};

// FTreeBuilder::FTreeBuilder
FTreeBuilder::FTreeBuilder(AABT *InTree) : Tree(InTree), Root(0), Min(GDefaultVector), Max(GDefaultVector)
{
    bSkipAxis[0] = 0;
    bSkipAxis[1] = 0;
    bSkipAxis[2] = 0;
    SizeWeight = 0.0f;
    CenterWeight = 0.0f;
    CountWeight = 0.0f;
    MinSize = 0.0f;
    MinDistance = 0.0f;
    MaxDepth = 0;
    MinObjects = 0;
    TotalMemory = 0;
    ClearCounts();
    Average = 0.0f;
    Deviation = 0.0f;
}

// FBuildNode::FBuildNode
FBuildNode::FBuildNode(FTreeBuilder *InBuilder, const FVector &InMin, const FVector &InMax)
{
    Builder = InBuilder;
    Objects = 0;
    Children[0] = 0;
    Children[1] = 0;
    Min = InMin;
    Max = InMax;
}

// FBuildNode::Count: adds the leaves and cuts below the box to the counts of the builder.
INT FBuildNode::Count()
{
    if (Objects) {
        Builder->NumLeaves++;
        INT Num = Objects->Num();
        Builder->NumObjects += Num;
        Builder->SumOfSquares += Num * Num;
        Builder->MostObjects = ::Max(Builder->MostObjects, Num);
        Builder->FewestObjects = ::Min(Builder->FewestObjects, Num);
        return 1;
    }
    switch (Axis) {
        case 0:
            Builder->NumParentsX++;
            break;
        case 1:
            Builder->NumParentsY++;
            break;
        case 2:
            Builder->NumParentsZ++;
            break;
    }
    if (Children[0]) {
        Children[0]->Count();
    }
    if (Children[1]) {
        Children[1]->Count();
    }
    return 1;
}

// FCutFinder::HasFewerNearMax: whether the objects grow fewer again within the margin at the upper side
UBOOL FCutFinder::HasFewerNearMax()
{
    UBOOL bResult = 0;
    UBOOL bFound = 0;
    INT MaxCount = 0;
    for (INT i = Places.Num() - 1; i >= 0; i--) {
        if (Places(i)->Position < Node->Max[Axis] - Node->Builder->MinDistance) {
            break;
        }
        if (bFound && Places(i)->Count < MaxCount) {
            bResult = 1;
            break;
        }
        if (Places(i)->Count > MaxCount) {
            bFound = 1;
            MaxCount = Places(i)->Count;
        }
    }
    return bResult;
}

// FCutFinder::FindBest: the place near the middle with few objects at it
UBOOL FCutFinder::FindBest(FLOAT &Score, FLOAT &Position)
{
    INT MaxCount = 0;
    for (TArrayIterator<FCutPlace *> It(Places); It; ++It) {
        if ((*It)->Count > MaxCount) {
            MaxCount = (*It)->Count;
        }
    }
    FLOAT HalfSize = (Node->Max[Axis] - Node->Min[Axis]) * 0.5f;
    FCutPlace *Best = 0;
    FLOAT BestScore = 0.0f;
    FLOAT CenterWeight = Node->Builder->CenterWeight;
    FLOAT CountWeight = Node->Builder->CountWeight;
    FLOAT MinDistance = Node->Builder->MinDistance;
    for (TArrayIterator<FCutPlace *> Place(Places); Place; ++Place) {
        FLOAT CountScore = (FLOAT)(MaxCount - (*Place)->Count) / (FLOAT)MaxCount * CountWeight;
        FLOAT Distance = Abs((*Place)->Position - (HalfSize + Node->Min[Axis]));
        FLOAT PlaceScore = (HalfSize - Distance) * (1.0f / HalfSize) * CenterWeight + CountScore;
        if (BestScore < PlaceScore && MinDistance + Node->Min[Axis] < (*Place)->Position
            && Node->Max[Axis] - MinDistance > (*Place)->Position) {
            BestScore = PlaceScore;
            Best = *Place;
        }
    }
    if (Best) {
        Score = BestScore;
        Position = Best->Position;
        return 1;
    }
    return 0;
}

// FCutFinder::HasFewerNearMin: whether the objects grow fewer again within the margin at the lower side
UBOOL FCutFinder::HasFewerNearMin()
{
    UBOOL bResult = 0;
    UBOOL bFound = 0;
    INT MaxCount = 0;
    for (TArrayIterator<FCutPlace *> It(Places); It; ++It) {
        if ((*It)->Position > Node->Min[Axis] + Node->Builder->MinDistance) {
            break;
        }
        if (bFound && (*It)->Count < MaxCount) {
            bResult = 1;
            break;
        }
        if ((*It)->Count > MaxCount) {
            bFound = 1;
            MaxCount = (*It)->Count;
        }
    }
    return bResult;
}

// FBuildNode::CreateNode: makes the box of the finished tree.
AABTNode *FBuildNode::CreateNode()
{
    if (Objects) {
        AABTLeafNode *Leaf = new AABTLeafNode;
        Leaf->Objects.Add(Objects->Num());
        for (INT i = 0; i < Objects->Num(); i++) {
            Leaf->Objects(i) = (*Objects)(i);
        }
        return Leaf;
    }
    AABTParentNode *Parent = 0;
    switch (Axis) {
        case 0:
            Parent = new AABTParentNodeX;
            break;
        case 1:
            Parent = new AABTParentNodeY;
            break;
        case 2:
            Parent = new AABTParentNodeZ;
            break;
    }
    Parent->Plane = Plane;
    for (INT i = 0; i < 2; i++) {
        if (Children[i]) {
            Parent->Children[i] = Children[i]->CreateNode();
        } else {
            Parent->Children[i] = 0;
        }
    }
    return Parent;
}

INT CompareObjectEdges(const void *A, const void *B);

// FCutFinder::FCutFinder: sorts the ends of the objects and counts the objects between them.
FCutFinder::FCutFinder(FBuildNode *InNode, INT InAxis)
{
    Node = InNode;
    Axis = InAxis;
    TArray<FObjectEdge> Edges;
    TArrayIterator<AABTObjectRef> It(*Node->Objects);
    if (It) {
        for (; It; ++It) {
            FVector Min;
            FVector Max;
            if ((*It).Object->Intersect(Min, Max, Node->Min, Node->Max)) {
                if (Min[Axis] == Max[Axis]) {
                    Edges.AddItem(FObjectEdge(Min[Axis], Edge_Flat));
                } else {
                    Edges.AddItem(FObjectEdge(Min[Axis], Edge_Begin));
                    Edges.AddItem(FObjectEdge(Max[Axis], Edge_End));
                }
            }
        }
    }
    appQsort(Edges.Data, Edges.Num(), sizeof(FObjectEdge), CompareObjectEdges);
    INT Count = 0;
    for (TArrayIterator<FObjectEdge> Edge(Edges); Edge; ++Edge) {
        Places.AddItem(new FCutPlace(Edge->Position, Count));
        INT NumEnd = 0;
        INT NumBegin = 0;
        INT NumFlat = 0;
        for (;;) {
            if (Edge->Kind == Edge_Begin) {
                NumBegin++;
            } else if (Edge->Kind == Edge_End) {
                NumEnd++;
            } else if (Edge->Kind == Edge_Flat) {
                NumFlat++;
            }
            INT Last = Edges.Num() - 1;
            INT Index = Edge.GetIndex();
            if (Index == Last || Edge->Position != Edges(Index < Last ? Index + 1 : 0).Position) {
                break;
            }
            ++Edge;
        }
        if (NumEnd) {
            Places.AddItem(new FCutPlace(Edge->Position, Count - NumEnd));
        }
        Count += NumBegin - NumEnd;
        if (NumFlat) {
            Places.AddItem(new FCutPlace(Edge->Position, Count + NumFlat));
        }
        Places.AddItem(new FCutPlace(Edge->Position, Count));
    }
}

// FBuildNode::Cut: cuts the box, or what is below it, once more.
void FBuildNode::Cut(INT Depth)
{
    INT NewDepth = Depth + 1;
    if (!Objects) {
        for (INT i = 0; i < 2; i++) {
            if (Children[i]) {
                Children[i]->Cut(NewDepth);
            }
        }
        return;
    }
    if (Objects->Num() > Builder->MinObjects && NewDepth <= Builder->MaxDepth) {
        FLOAT Largest = 0.0f;
        for (INT i = 0; i < 3; i++) {
            Largest = ::Max(Largest, Max[i] - Min[i]);
        }
        FLOAT Scale = 1.0f / Largest;
        INT BestAxis;
        {
            FLOAT Scores[3];
            FLOAT Positions[3];
            for (INT j = 0; j < 3; j++) {
                FLOAT Size = Max[j] - Min[j];
                FLOAT RelativeSize = Scale * Size;
                Scores[j] = RelativeSize * Builder->SizeWeight;
                if (Size <= Builder->MinSize || Builder->bSkipAxis[j]) {
                    Scores[j] = -1.0f;
                } else {
                    FCutFinder Finder(this, j);
                    FLOAT Score;
                    FLOAT Position;
                    if (Finder.FindBest(Score, Position)) {
                        Scores[j] += Score;
                        Positions[j] = Position;
                    } else if (Max[j] - Min[j] > Builder->MinSize + Builder->MinSize) {
                        if (Finder.HasFewerNearMin()) {
                            Scores[j] += 0.5f;
                            Positions[j] = Min[j];
                            Positions[j] += Builder->MinSize;
                        } else if (Finder.HasFewerNearMax()) {
                            Scores[j] += 0.5f;
                            Positions[j] = Max[j] - Builder->MinSize;
                        } else {
                            Scores[j] = -1.0f;
                        }
                    } else {
                        Scores[j] = -1.0f;
                    }
                }
            }
            if (Scores[0] == -1.0f && Scores[1] == -1.0f && Scores[2] == -1.0f) {
                return;
            }
            FLOAT BestScore = 0.0f;
            BestAxis = 0;
            for (INT k = 0; k < 3; k++) {
                if (BestScore < Scores[k]) {
                    BestAxis = k;
                    BestScore = Scores[k];
                }
            }
            Axis = BestAxis;
            Plane = Positions[BestAxis];
        }
        for (INT Side = 0; Side < 2; Side++) {
            FVector ChildMin = Min;
            FVector ChildMax = Max;
            (Side == 0 ? ChildMax[Axis] : ChildMin[Axis]) = Plane;
            Children[Side] = new FBuildNode(Builder, ChildMin, ChildMax);
            for (TArrayIterator<AABTObjectRef> It(*Objects); It; ++It) {
                FVector ObjectMin;
                FVector ObjectMax;
                if (It->Object->Intersect(ObjectMin, ObjectMax, ChildMin, ChildMax)) {
                    if (Side == 0) {
                        if (ObjectMin[Axis] < Plane) {
                            if (!Children[0]->Objects) {
                                Children[0]->Objects = new TArray<AABTObjectRef>;
                            }
                            Children[0]->Objects->AddItem(*It);
                        }
                    } else if (ObjectMax[Axis] >= Plane) {
                        if (!Children[Side]->Objects) {
                            Children[Side]->Objects = new TArray<AABTObjectRef>;
                        }
                        Children[Side]->Objects->AddItem(*It);
                    }
                }
            }
            if (Children[Side]->Objects) {
                Children[Side]->Cut(NewDepth);
            } else {
                delete Children[Side];
                Children[Side] = 0;
            }
        }
        delete Objects;
        Objects = 0;
    }
}

// FTreeBuilder::Build: cuts deeper and deeper until the tree would take more than MaxMemory bytes.
void FTreeBuilder::Build(INT MaxMemory, INT DepthLimit, INT InMinObjects, UBOOL bSkipX, UBOOL bSkipY, UBOOL bSkipZ,
                         FLOAT Size, FLOAT InSizeWeight, FLOAT InCenterWeight, FLOAT InCountWeight)
{
    MinObjects = InMinObjects;
    MinSize = Size * 0.1f;
    bSkipAxis[0] = bSkipX;
    bSkipAxis[1] = bSkipY;
    bSkipAxis[2] = bSkipZ;
    MinDistance = ::Max(0.01f, Size * 0.01f);
    SizeWeight = InSizeWeight;
    CenterWeight = InCenterWeight;
    CountWeight = InCountWeight;
    if (Tree->Objects.Num() == 0) {
        return;
    }
    Min.X = 1e20f;
    Min.Y = 1e20f;
    Min.Z = 1e20f;
    Max.X = -1e20f;
    Max.Y = -1e20f;
    Max.Z = -1e20f;
    for (INT i = 0; i < Tree->Objects.Num(); i++) {
        FVector ObjectMin;
        FVector ObjectMax;
        Tree->Objects(i)->GetBounds(ObjectMin, ObjectMax);
        Min.X = ::Min(Min.X, ObjectMin.X);
        Min.Y = ::Min(Min.Y, ObjectMin.Y);
        Min.Z = ::Min(Min.Z, ObjectMin.Z);
        Max.X = ::Max(Max.X, ObjectMax.X);
        Max.Y = ::Max(Max.Y, ObjectMax.Y);
        Max.Z = ::Max(Max.Z, ObjectMax.Z);
    }
    for (INT Axis = 0; Axis < 3; Axis++) {
        if (Max[Axis] - Min[Axis] == 0.0f) {
            Max[Axis] = Min[Axis] + MinSize;
        }
    }
    Root = new FBuildNode(this, Min, Max);
    Root->Objects = new TArray<AABTObjectRef>;
    for (INT j = 0; j < Tree->Objects.Num(); j++) {
        // guess: the element types of the two arrays are related, no copy is made for AddItem
        Root->Objects->AddItem((const AABTObjectRef &)Tree->Objects(j));
    }
    TotalMemory = 0;
    MaxDepth = 1;
    MostObjects = 10000000;
    INT LastMemory = -1;
    while (TotalMemory < MaxMemory && MostObjects > InMinObjects && MaxDepth <= DepthLimit
           && TotalMemory != LastMemory) {
        LastMemory = TotalMemory;
        // FAKEMATCH: something in the original names NumParentsZ before the counts are cleared. It decides the order
        // in which the sum below reads the three counts.
        NumParentsZ = 0;
        ClearCounts();
        Root->Cut(0);
        Root->Count();
        ObjectMemory = NumObjects * sizeof(AABTObjectRef);
        LeafMemory = (NumLeaves + 1) * sizeof(AABTLeafNode);
        ParentMemory = (NumParentsX + NumParentsY + NumParentsZ) * sizeof(AABTParentNode);
        TotalMemory = ObjectMemory + LeafMemory + ParentMemory;
        Average = (FLOAT)NumObjects / (FLOAT)NumLeaves;
        Deviation = appSqrt((FLOAT)SumOfSquares / (FLOAT)NumLeaves - Average * Average);
        MaxDepth++;
    }
    MaxDepth--;
    Tree->Root = Root->CreateNode();
    Tree->BoundsMin = Min;
    Tree->BoundsMax = Max;
}

// AABT::Build: makes the boxes anew from the list of objects.
void AABT::Build()
{
    DeleteNodes();
    INT Memory = 0;
    for (INT i = 0; i < Objects.Num(); i++) {
        Memory += Objects(i)->GetMemorySize();
    }
    FTreeBuilder Builder(this);
    Builder.Build((INT)(Memory * unk_2c), 100, 2, 0, 0, 0, unk_30, 1.0f, 1.0f, 1.0f);
    if (Root) {
        Root->SortObjects();
    }
    VirtualSlot0();
}
