// versus_can_see_me.cpp -- whether a player can see an actor
#include "versus_build.h"
#include "unreal_object.h"

inline FLOAT Square(FLOAT Value) { return Value * Value; }

struct FVector {
    FLOAT X;
    FLOAT Y;
    FLOAT Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
};

struct FRotator {
    INT Pitch;
    INT Yaw;
    INT Roll;

    FVector Vector();                                       // RVA 0x41330
};

class AActor : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual AActor *GetViewTarget();                        // slot 79

    BYTE unk_28[0x80 - 0x28];
    FVector Location;
    BYTE unk_8c[0xe0 - 0x8c];
    FRotator Rotation;
    BYTE unk_ec[0x268 - 0xec];
    FLOAT CollisionRadius;
};

class AController : public AActor {
public:
    UBOOL LineOfSightTo(AActor *Other, INT bUseLOSFlag = 0);    // RVA 0xf14a0

    BYTE unk_26c[0x504 - 0x26c];
    AActor *ViewTarget;                                     // APlayerController's from here on
    BYTE unk_508[0x5f0 - 0x508];
    DWORD bBehindView : 1;
};

// TestCanSeeMe
// Whether a player looks at Actor: near enough for its size, in front of the view unless the
// camera is behind the player, and not hidden by the level.
UBOOL TestCanSeeMe(AController *Player, AActor *Actor)
{
    if (!Player)
        return 0;
    if (Player->GetViewTarget() == Actor)
        return 1;
    FLOAT DistSq = (Actor->Location - Player->ViewTarget->Location).SizeSquared();
    return (DistSq < 100000.0 * (Actor->CollisionRadius + 3.6))
        && (Player->bBehindView
            || Square(Player->Rotation.Vector() | (Actor->Location - Player->ViewTarget->Location))
                >= 0.25f * DistSq)
        && Player->LineOfSightTo(Actor);
}

// Scaffolding for the link, not part of the unit.
UBOOL CheckLine(AController *Player, AActor *Other, AActor *View, FVector *Point);
// FAKEMATCH: the original is the 1456-byte function at 0xf14a0. This body and CheckLine are
// invented and only give the call the register convention retail has.
UBOOL AController::LineOfSightTo(AActor *Other, INT bUseLOSFlag)
{
    if (!Other)
        return 0;
    AActor *View = GetViewTarget();
    FVector ViewPoint = View->Location;
    if (View == ViewTarget)
        ViewPoint.Z += View->CollisionRadius;
    FVector *Point = &Other->Location;
    for (INT i = 0; i < 3; i++) {
        if (CheckLine(this, Other, View, Point + i))
            return i;
    }
    return CheckLine(this, View, Other, Point);
}
void Driver_TestCanSeeMe(AController **Players, AActor *Actor, INT *Out)
{
    Out[0] = TestCanSeeMe(Players[0], Actor);
    Out[1] = TestCanSeeMe(Players[1], Players[2]);
    Out[2] = Players[1]->LineOfSightTo(Players[2], 1);
}
