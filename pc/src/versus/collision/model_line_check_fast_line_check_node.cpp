// model_line_check_fast_line_check_node.cpp -- UModel::FastLineCheck and FastLineCheckNode

#include "../build.h"
#include "../../unreal_types.h"
#include "../render/render_globals.h"
#include "../math/core_math.h"
#include "../core/containers.h"

#define MAXWORD 0xffff
#define NF_NotCsg 0x01

struct FBspNode {
    FPlane Plane;
    BYTE unk_10[0x20];
    INT iChild[2];
    BYTE unk_38[0x23];
    BYTE NodeFlags;
};

class UModel {
public:
    BYTE unk_00[0x54];
    TArray<FBspNode> Nodes;
    BYTE unk_60[0xa4];
    UBOOL RootOutside;

    BYTE FastLineCheck(const FVector &End, const FVector &Start);
};

// File-static in UnModel.cpp; declared extern so the verifier can bind 0x10c8bc0c.

// FastLineCheckNode -- recursive BSP traversal for UModel::FastLineCheck
BYTE FastLineCheckNode(_WORD iNode, FVector End, const FVector &Start, BYTE Outside)
{
    while (iNode < MAXWORD) {
        FBspNode *Node = &GFastLineCheckNodes[iNode];
        BYTE NotCsg = Node->NodeFlags & NF_NotCsg;
        FLOAT Dist1 = Node->Plane.PlaneDot(Start);
        INT Front1 = (*(INT *)&Dist1 >= 0);
        FLOAT Dist2 = Node->Plane.PlaneDot(End);
        INT Front2 = (*(INT *)&Dist2 >= 0);

        if (Front1 != Front2) {
            FLOAT Alpha = Dist1 / (Dist1 - Dist2);
            FVector Mid;
            Mid.X = Start.X + (End.X - Start.X) * Alpha;
            Mid.Y = Start.Y + (End.Y - Start.Y) * Alpha;
            Mid.Z = Start.Z + (End.Z - Start.Z) * Alpha;
            if (!FastLineCheckNode(
                    (_WORD)Node->iChild[Front2],
                    Mid,
                    End,
                    ((Outside ^ Front2) & NotCsg) ^ Front2)) {
                return 0;
            }
            End = Mid;
        }
        iNode = (_WORD)Node->iChild[Front1];
        Outside = ((Outside ^ Front1) & NotCsg) ^ Front1;
    }
    return Outside;
}

// UModel::FastLineCheck
__declspec(noinline) BYTE UModel::FastLineCheck(const FVector &End, const FVector &Start)
{
    GFastLineCheckNodes = &Nodes(0);
    return Nodes.Num() ? FastLineCheckNode(0, End, Start, RootOutside) : RootOutside;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
BYTE Driver_141ef0(UModel *M, const FVector &End, const FVector &Start)
{
    Escape(&GFastLineCheckNodes);
    return M->FastLineCheck(End, Start);
}
