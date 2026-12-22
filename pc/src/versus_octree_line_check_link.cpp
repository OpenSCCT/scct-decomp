// versus_octree_line_check_link.cpp -- bodies the octree line checks need in the link
//
// Not a reconstruction and never a unit: the link takes register conventions from these bodies.
#include "versus_level_collision_layout.h"

// 0x9e4d0
__declspec(noinline) void *operator new(unsigned int Size, FMemStack &Mem, INT Count, INT Align)
{
    return Mem.PushBytes(Size * Count, Align);
}

// 0x91be0
__declspec(noinline) FCheckResult::FCheckResult(const FCheckResult &Other)
    : Next(Other.Next), Actor(Other.Actor), Location(Other.Location), Normal(Other.Normal),
      Primitive(Other.Primitive), Time(Other.Time), Item(Other.Item), Material(Other.Material),
      unk_30(Other.unk_30), bNonBlocking(Other.bNonBlocking)
{
}

// 0x118240
__declspec(noinline) INT GetOverlappingChildren(const FOctreeNodeBounds *Bounds, const FBox *Box,
                                                INT *Out)
{
    INT Count = 0;
    if (Box->Max.X > Bounds->Center.X) {
        if (Box->Max.Y > Bounds->Center.Y) {
            if (Box->Max.Z > Bounds->Center.Z)
                Out[Count++] = 7;
            if (Box->Min.Z < Bounds->Center.Z)
                Out[Count++] = 6;
        }
        if (Box->Min.Y < Bounds->Center.Y) {
            if (Box->Max.Z > Bounds->Center.Z)
                Out[Count++] = 5;
            if (Box->Min.Z < Bounds->Center.Z)
                Out[Count++] = 4;
        }
    }
    if (Box->Min.X < Bounds->Center.X) {
        if (Box->Max.Y > Bounds->Center.Y) {
            if (Box->Max.Z > Bounds->Center.Z)
                Out[Count++] = 3;
            if (Box->Min.Z < Bounds->Center.Z)
                Out[Count++] = 2;
        }
        if (Box->Min.Y < Bounds->Center.Y) {
            if (Box->Max.Z > Bounds->Center.Z)
                Out[Count++] = 1;
            if (Box->Min.Z < Bounds->Center.Z)
                Out[Count++] = 0;
        }
    }
    return Count;
}

// 0x4f820
__declspec(noinline) FBox &FBox::operator+=(const FVector &Other)
{
    if (Min.X - Max.X != 1.f) {
        Min.X = ::Min(Min.X, Other.X);
        Min.Y = ::Min(Min.Y, Other.Y);
        Min.Z = ::Min(Min.Z, Other.Z);
        Max.X = ::Max(Max.X, Other.X);
        Max.Y = ::Max(Max.Y, Other.Y);
        Max.Z = ::Max(Max.Z, Other.Z);
    } else {
        Min = Max = Other;
    }
    return *this;
}

// 0x81ad0
__declspec(noinline) FBox::FBox(const FVector &InMin, const FVector &InMax)
    : Min(InMin), Max(InMax)
{
    Min = GMath_UnitX;
    Max = GMath_Zero;
    *this += InMin;
    *this += InMax;
}
