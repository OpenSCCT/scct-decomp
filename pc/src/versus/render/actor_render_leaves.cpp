// actor_render_leaves.cpp -- finds the BSP leaves an actor is drawn in and its ambient colour

#include "actor_render_leaves.h"
#include "../core/array_insert_zeroed.h"
#include "../core/array_add_zeroed.h"
#include "../math/core_math.h"

// The glow of the actor on top of the light of its zones.
__forceinline void AActor::UpdateAmbientColor()
{
    BYTE Glow = GetLightingActor()->AmbientGlow;
    if (Glow == 255)
        Glow = (INT)((appSin(Level->TimeSeconds * 8.f) * 0.2f + 0.25f) * 255.f);
    ActorRenderData->AmbientColor = ActorRenderData->ZoneAmbientColor + FColor(Glow, Glow, Glow);
}

// Enters an anti-portal in the list of every zone it is in.
__forceinline void AActor::UpdateAntiPortalZones()
{
    if (DrawType == DT_AntiPortal && AntiPortal) {
        for (INT i = 0; i < Leaves.Num(); i++)
            XLevel->ZoneAntiPortals(XLevel->Model->Leaves(Leaves(i)).iZone).AddUniqueItem(this);
    }
}

// AActor::UpdateRenderLeaves (invented name)
void AActor::UpdateRenderLeaves()
{
    if (bDeleteMe)
        return;

    ActorRenderData->Update();
    if (!ActorRenderData->BoundingBox.IsValid()) {
        Leaves.FArray::Empty(sizeof(INT), Leaves.Num());
        return;
    }

    // The leaves found last time will do while the actor stays inside the box they were found for.
    FBox &Box = ActorRenderData->BoundingBox;
    FBox &LeavesBox = ActorRenderData->LeavesBox;
    if (LeavesBox.IsValid() && FPointBoxIntersection(Box.Min, LeavesBox)
        && FPointBoxIntersection(Box.Max, LeavesBox)) {
        UpdateAmbientColor();
        UpdateAntiPortalZones();
        return;
    }

    if (Physics == PHYS_Rotating) {
        FVector Center, Extents;
        ActorRenderData->BoundingBox.GetCenterAndExtents(Center, Extents);
        ActorRenderData->LeavesBox = FBox(Center, Center);
        ActorRenderData->LeavesBox = ActorRenderData->LeavesBox.ExpandBy(Extents.Size() * 1.2f);
    } else if (Physics == PHYS_None) {
        ActorRenderData->LeavesBox = ActorRenderData->BoundingBox;
    } else {
        ActorRenderData->LeavesBox = ActorRenderData->BoundingBox;
        ActorRenderData->LeavesBox = ActorRenderData->LeavesBox.ExpandBy(LeavesBoxMargin);
    }
    XLevel->Model->GetBoxLeaves(Leaves, ActorRenderData->LeavesBox);

    if (ForcedVisibilityZoneTag != 0) {
        for (INT i = 0; i < Leaves.Num(); i++) {
            if (XLevel->GetZoneActor(XLevel->Model->Leaves(Leaves(i)).iZone)->Tag
                != ForcedVisibilityZoneTag)
                Leaves.FArray::Remove(i--, 1, sizeof(INT));
        }
    }

    FColor ZoneColor(0, 0, 0);
    for (INT i = 0; i < Leaves.Num(); i++) {
        FColor Color = XLevel->GetZoneActor(XLevel->Model->Leaves(Leaves(i)).iZone)->m_RefAmbientColor;
        ZoneColor.R = Max(ZoneColor.R, Color.R);
        ZoneColor.G = Max(ZoneColor.G, Color.G);
        ZoneColor.B = Max(ZoneColor.B, Color.B);
    }
    ActorRenderData->ZoneAmbientColor = ZoneColor;
    UpdateAmbientColor();
    UpdateAntiPortalZones();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_UpdateRenderLeaves(AActor *Actor)
{
    Actor->UpdateRenderLeaves();
    Escape(Actor);
    Escape((void *)&LeavesBoxMargin);
}

// The link reads the functions below as context. Other sources record them.

template<class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

// as in math/color_operators.cpp
__declspec(noinline) FColor FColor::operator+(FColor C) const
{
    return FColor((BYTE)Clamp((INT)R + (INT)C.R, 0, 255), (BYTE)Clamp((INT)G + (INT)C.G, 0, 255),
                  (BYTE)Clamp((INT)B + (INT)C.B, 0, 255), (BYTE)Clamp((INT)A + (INT)C.A, 0, 255));
}

// as in actor/actor_events_get_center_and_extents.cpp
__declspec(noinline) void FBox::GetCenterAndExtents(FVector &Center, FVector &Extents) const
{
    Extents = Max - Min;
    Extents *= 0.5f;
    Center = Min + Extents;
}

// as in math/box.cpp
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

// as in math/box_rotation_matrix_constructor.cpp
__declspec(noinline) FBox::FBox(const FVector &InMin, const FVector &InMax) : Min(InMin), Max(InMax)
{
    Min = GMath_UnitX;
    Max = GMath_Zero;
    AddPoint(*this, InMin);
    AddPoint(*this, InMax);
}

// as in math/box_rotation_matrix_constructor.cpp
__declspec(noinline) FBox FBox::ExpandBy(FLOAT W) const
{
    return FBox(Min - FVector(W, W, W), Max + FVector(W, W, W));
}

// TArray::AddUniqueItem
template<class T> __declspec(noinline) INT TArray<T>::AddUniqueItem(const T &Item)
{
    INT Index;
    for (Index = 0; Index < Num(); Index++)
        if ((*this)(Index) == Item)
            return Index;
    Index = FArray::Add(1, sizeof(T));
    (*this)(Index) = Item;
    return Index;
}
template class TArray<AActor *>;

void GatherLeaves(UModel *Model, INT iNode, const FVector &Extent, const FVector &Point,
                  TArray<INT> &Leaves);

// as in level/model_get_box_leaves.cpp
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
