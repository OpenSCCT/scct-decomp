// level_rain_volumes.cpp -- whether a point of the level is in the rain

#include "../collision/level_collision_layout.h"

// The shape rain falls in. Only what this file calls.
class UERainPrimitive : public UPrimitive {
public:
    bool PointInside(const FVector &Point);
};

// ULevel: the slots of its vtable up to 13 and the list of the rain volumes. Names invented.
class ULevelRain {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual bool IsRainingAt(const FVector &Point);

    BYTE             unk_4[0x4a68 - 0x4];
    TArray<AActor *> RainVolumes;
};

// ULevel::IsRainingAt (name invented)
bool ULevelRain::IsRainingAt(const FVector &Point)
{
    INT Count = RainVolumes.Num();
    for (INT i = 0; i < Count; i++)
        if (RainVolumes(i) && ((UERainPrimitive *)RainVolumes(i)->GetPrimitive())->PointInside(Point))
            return true;
    return false;
}

UBOOL TestPoint(const FVector &Point);
UBOOL TestBounds(UERainPrimitive *Primitive);

// FAKEMATCH: the original is UERainPrimitive::PointInside, 0x104ba0; this body only touches the two
// arguments as often as the original does
__declspec(noinline) bool UERainPrimitive::PointInside(const FVector &Point)
{
    TestPoint(Point);
    TestPoint(Point);
    TestBounds(this);
    return TestBounds(this) ? true : false;
}
