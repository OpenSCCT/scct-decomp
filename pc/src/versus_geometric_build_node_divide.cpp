// versus_geometric_build_node_divide.cpp -- splits a node of a geometric index's working tree
//
// A node scores a split across each axis, takes the best one, and hands its elements to two
// halves. Names are invented.
#include "versus_geometric_build_node.h"

template<class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }

// FGeometricBuildNode::Divide
// Splits the node across the axis with the best score, hands its elements to the halves, and
// divides those in turn.
void FGeometricBuildNode::Divide(INT Depth)
{
    INT i;
    INT ChildDepth = Depth + 1;

    if (!Elements) {
        for (i = 0; i < 2; i++)
            if (Children[i])
                Children[i]->Divide(ChildDepth);
        return;
    }
    if (Elements->Num() <= Builder->MaxLeafElements || ChildDepth > Builder->Depth)
        return;
    FLOAT Longest = 0.f;
    for (i = 0; i < 3; i++)
        Longest = ::Max(Longest, (&Max.X)[i] - (&Min.X)[i]);
    FLOAT Scale = 1.f / Longest;
    FLOAT Scores[3];
    FLOAT Splits[3];
    for (i = 0; i < 3; i++) {
        FLOAT Size = (&Max.X)[i] - (&Min.X)[i];
        FLOAT Share = Scale * Size;
        Scores[i] = Share * Builder->SizeWeight;
        if (!(Size <= Builder->MinSize) && !Builder->SkipAxis[i]) {
            FAxisProfile Profile(this, i);
            FLOAT Score, Position;
            if (Profile.FindBest(Score, Position)) {
                Scores[i] += Score;
                Splits[i] = Position;
            } else if ((&Max.X)[i] - (&Min.X)[i] > 2.f * Builder->MinSize) {
                if (Profile.ThinsAtMin()) {
                    Scores[i] += 0.5f;
                    Splits[i] = (&Min.X)[i] + Builder->MinSize;
                } else if (Profile.ThinsAtMax()) {
                    Scores[i] += 0.5f;
                    Splits[i] = (&Max.X)[i] - Builder->MinSize;
                } else
                    Scores[i] = -1.f;
            } else
                Scores[i] = -1.f;
        } else
            Scores[i] = -1.f;
    }
    if (Scores[0] == -1.f && Scores[1] == -1.f && Scores[2] == -1.f)
        return;
    FLOAT Best = 0.f;
    INT BestAxis = 0;
    for (i = 0; i < 3; i++)
        if (Best < Scores[i]) {
            BestAxis = i;
            Best = Scores[i];
        }
    Axis = BestAxis;
    Split = Splits[BestAxis];
    for (INT Side = 0; Side < 2; Side++) {
        FVector ChildMin = Min;
        FVector ChildMax = Max;
        (Side == 0 ? (&ChildMax.X)[Axis] : (&ChildMin.X)[Axis]) = Split;
        Children[Side] = new FGeometricBuildNode(Builder, ChildMin, ChildMax);
        for (TArrayIterator<FGeometricElement *> It(*Elements); It; ++It) {
            FVector First, Second;
            if ((*It)->Clip(First, Second, ChildMin, ChildMax)) {
                if (Side == 0) {
                    if ((&First.X)[Axis] < Split) {
                        if (!Children[0]->Elements)
                            Children[0]->Elements = new TArray<FGeometricElement *>;
                        Children[0]->Elements->AddItem(*It);
                    }
                } else {
                    if ((&Second.X)[Axis] >= Split) {
                        if (!Children[Side]->Elements)
                            Children[Side]->Elements = new TArray<FGeometricElement *>;
                        Children[Side]->Elements->AddItem(*It);
                    }
                }
            }
        }
        if (Children[Side]->Elements)
            Children[Side]->Divide(ChildDepth);
        else {
            delete Children[Side];
            Children[Side] = 0;
        }
    }
    delete Elements;
    Elements = 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *Address);

void Driver_GeometricBuildNodeDivide(FGeometricBuildNode **Nodes)
{
    Nodes[0]->Divide(0);
    Nodes[1]->Divide(0);
    delete Nodes[2];
    delete Nodes[3];
    Nodes[4]->FGeometricBuildNode::~FGeometricBuildNode();
    Escape(&GMalloc);
}
