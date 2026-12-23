// actor_render_leaves_link.cpp -- link context for render/actor_render_leaves.cpp: its direct
// callees under the class names of render/actor_render_leaves.h, for their register conventions.
// Nothing here is counted.
#include "actor_render_leaves.h"
#include "../math/core_math.h"

template<class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

// 0x7ac20 (math/color_operators.cpp)
__declspec(noinline) FColor FColor::operator+(FColor C) const
{
    return FColor((BYTE)Clamp((INT)R + (INT)C.R, 0, 255), (BYTE)Clamp((INT)G + (INT)C.G, 0, 255),
                  (BYTE)Clamp((INT)B + (INT)C.B, 0, 255), (BYTE)Clamp((INT)A + (INT)C.A, 0, 255));
}

// 0x92880 (actor/actor_events_get_center_and_extents.cpp)
__declspec(noinline) void FBox::GetCenterAndExtents(FVector &Center, FVector &Extents) const
{
    Extents = Max - Min;
    Extents *= 0.5f;
    Center = Min + Extents;
}

// 0x4f820 (math/box.cpp)
static __declspec(noinline) void AddPoint(FBox &Box, const FVector &Other)
{
    if (Box.Min.X - Box.Max.X != 1.f) {
        Box.Min.X = Min(Box.Min.X, Other.X);
        Box.Min.Y = Min(Box.Min.Y, Other.Y);
        Box.Min.Z = Min(Box.Min.Z, Other.Z);
        Box.Max.X = Max(Box.Max.X, Other.X);
        Box.Max.Y = Max(Box.Max.Y, Other.Y);
        Box.Max.Z = Max(Box.Max.Z, Other.Z);
    } else {
        Box.Min = Box.Max = Other;
    }
}

// 0x81ad0 (math/box_rotation_matrix_constructor.cpp)
__declspec(noinline) FBox::FBox(const FVector &InMin, const FVector &InMax) : Min(InMin), Max(InMax)
{
    Min = GMath_UnitX;
    Max = GMath_Zero;
    AddPoint(*this, InMin);
    AddPoint(*this, InMax);
}

// 0x81a70 (math/box_rotation_matrix_constructor.cpp)
__declspec(noinline) FBox FBox::ExpandBy(FLOAT W) const
{
    return FBox(Min - FVector(W, W, W), Max + FVector(W, W, W));
}

// 0xc9bb0
template<class T> __declspec(noinline) INT TArray<T>::AddUniqueItem(const T &Item)
{
    INT Index;
    for (Index = 0; Index < Num(); Index++)
        if ((*this)(Index) == Item)
            return Index;
    Index = Add(1, sizeof(T));
    (*this)(Index) = Item;
    return Index;
}
template class TArray<AActor *>;

void GatherLeaves(UModel *Model, INT iNode, const FVector &Extent, const FVector &Point,
                  TArray<INT> &Leaves);

// 0x1085d0 (level/model_get_box_leaves.cpp)
__declspec(noinline) void UModel::GetBoxLeaves(TArray<INT> &OutLeaves, const FBox &Box)
{
    if (((INT *)unk_00)[0x58 / 4]) {
        OutLeaves.FArray::Empty(sizeof(INT), OutLeaves.ArrayMax);
        FVector Center, Extent;
        Box.GetCenterAndExtents(Center, Extent);
        GatherLeaves(this, 0, Extent, Center, OutLeaves);
    } else {
        OutLeaves.ArrayNum = 0;
    }
}

void Escape(void *);
FBox *GetSourceBox(AActor *Actor);
// FAKEMATCH: the original is the update of an actor's render data, 0x114c40
__declspec(noinline) void FDynamicActor::Update()
{
    AActor *Owner = Actor;
    FBox *Source = GetSourceBox(Owner);
    BoundingBox = *Source;
    LeavesBox = *GetSourceBox(Owner->Base);
    if (Owner->Base) {
        FBox *Other = GetSourceBox(Owner->Base->Base);
        for (INT i = 0; i < Owner->Leaves.Num(); i++) {
            Other[i] = *Source;
            Escape(Other + Owner->Leaves(i));
        }
    }
    LeavesBox.ExpandBy(BoundingBox.Min.X * Source->Min.X);
    Escape(Owner);
}

void Driver_ActorRenderLeaves(FBox *Box, FVector *A, FVector *B, FColor *C, UModel *Model,
                              TArray<INT> *Leaves, FLOAT W, FDynamicActor *RenderData)
{
    Escape((void *)&GMath_UnitX);
    Escape((void *)&GMath_Zero);
    Box[1] = Box->ExpandBy(W);
    Box[2] = FBox(*A, *B);
    Box->GetCenterAndExtents(*A, *B);
    C[0] = C[1] + C[2];
    if (FPointBoxIntersection(*A, *Box))
        Escape(Box);
    Model->GetBoxLeaves(*Leaves, *Box);
    RenderData[1].Update();
}
