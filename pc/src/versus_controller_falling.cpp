// versus_controller_falling.cpp -- whether a controller lets its pawn step off a ledge
typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;
typedef unsigned int BITFIELD;

enum { LATENT_MoveToward = 503 };   // name inferred: the move whose target is MoveTarget
enum { PHYS_Falling = 2 };

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
};

struct FStateFrame {
    BYTE unk_0[0x24];
    INT  LatentAction;              // +0x24
};

class UObject {
public:
    virtual void QueryInterface();

    BYTE         unk_4[0xc - 0x4];
    FStateFrame *StateFrame;        // +0x0c: set while the object runs state code
};

class AActor : public UObject {
public:
    FVector SuggestFallVelocity(const FVector &Dest, const FVector &Start, FLOAT XYSpeed,
                                FLOAT BaseZ, FLOAT JumpZ, FLOAT MaxXYSpeed);

    BYTE    unk_10[0x80 - 0x10];
    FVector Location;               // +0x80
    BYTE    unk_8c[0x2d8 - 0x8c];
    BYTE    Physics;                // +0x2d8
    BYTE    unk_2d9[0x2f8 - 0x2d9];
};

class APawn : public AActor {
public:
    BYTE     unk_2f8[0x3cc - 0x2f8];
    FLOAT    GroundSpeed;           // +0x3cc
    BYTE     unk_3d0[0x3dc - 0x3d0];
    FLOAT    JumpZ;                 // +0x3dc
    BYTE     unk_3e0[0x4a8 - 0x3e0];
    BITFIELD unk_4a8_0 : 11;        // +0x4a8
    BITFIELD bCanJump : 1;
    BITFIELD bCanWalk : 1;
    BITFIELD bCanFly : 1;
    BITFIELD bCanStrafe : 1;
    BITFIELD bAvoidLedges : 1;
    BITFIELD bStopAtLedges : 1;
};

class AController : public AActor {
public:
    BYTE    unk_2f8[0x2fc - 0x2f8];
    APawn  *Pawn;                   // +0x2fc
    BYTE    unk_300[0x32c - 0x300];
    FLOAT   MoveTimer;              // +0x32c
    AActor *MoveTarget;             // +0x330

    // FAKEMATCH: the originals are virtual, slots 81 and 82.
    UBOOL CanStepOffLedge();
    UBOOL AbandonMove();
};

// AController virtual 81 (name invented): whether walking off a ledge is allowed. A pawn on its way
// to a target may not when falling there takes less than its jump.
UBOOL AController::CanStepOffLedge()
{
    if (!Pawn)
        return 0;
    if (Pawn->bCanJump && MoveTarget && StateFrame->LatentAction == LATENT_MoveToward &&
        MoveTarget->Physics != PHYS_Falling) {
        FVector Velocity = Pawn->SuggestFallVelocity(MoveTarget->Location, Pawn->Location,
                                                     Pawn->GroundSpeed, 0.f, Pawn->JumpZ * 2.f,
                                                     Pawn->GroundSpeed);
        if (Velocity.Z < Pawn->JumpZ)
            return 0;
    }
    return !Pawn->bCanFly;
}

// AController virtual 82 (name invented): gives up the current move unless the pawn may jump and
// does not stop at ledges.
UBOOL AController::AbandonMove()
{
    if (Pawn->bCanJump && !Pawn->bStopAtLedges)
        return 0;
    MoveTimer = -1.f;
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_Falling(AController *Controller)
{
    UBOOL (AController::*Functions[2])() = {
        &AController::CanStepOffLedge, &AController::AbandonMove
    };
    Escape(Functions);
}
