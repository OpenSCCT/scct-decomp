// versus_sbase_mine_interaction.cpp -- taking back a proximity mine or a sticky camera
#include "versus_sbase_items_helpers.h"
#include "versus_sbase_items_layout.h"

enum { TRACE_InteractionBlocks = 0x286 };   // name invented

// Square: the square of a number
inline FLOAT Square(FLOAT A) { return A * A; }

// SBase.SMineProxInteraction: 0x364 bytes
class ASMineProxInteraction : public ASInteractObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual UBOOL CanUse(ASPlayerController *TheController);
};

// SBase.SStickyCamInteraction: 0x364 bytes
class ASStickyCamInteraction : public ASMineProxInteraction {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SGadStickyCam; only its class is used.
class ASGadStickyCam : public ASGadget {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SGadMultiPresDetectorLauncher; only its class is used.
class ASGadMultiPresDetectorLauncher : public ASGadMultiMinesLauncher {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SMines: 0x36c bytes
class ASMines : public ASBasicGamePlayObject {
public:
    AMover *MoverWhereIAm;
    INT TempsActivation;
    INT MyDamageRange;
    USound *SND_PoseMine;
    USound *SND_PrendMine;
    BITFIELD bExploding : 1;
    ASPlayerController *PcOwner;
    BYTE MyDamageType;
    FLOAT fSpawnedTime;
    BYTE iMineType;
};

// SBase.SPresDetector: 0x394 bytes
class ASPresDetector : public ASMines {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    USound *Snd_ScanPresDec;
    FLOAT fDetectionRadius;
    FLOAT fWarningDuration;
    FLOAT fDetectionTime;
    ASBasePawn *DetectedPawn[2];
    BITFIELD bChaffed : 1;
    BITFIELD bDetected : 1;
    FLOAT DetectionPeriod;
    FLOAT fLastScanTime;
    INT VitesseMin;
};
typedef char SizeOfASMines[sizeof(ASMines) == 0x36c ? 1 : -1];
typedef char SizeOfASPresDetector[sizeof(ASPresDetector) == 0x394 ? 1 : -1];

// Dot: the dot product of two vectors, X and Y summed before Z is added. The name is ours.
// FAKEMATCH: the original is most likely FVector's own operator|, whose plain X + Y + Z sum adds
// the terms in another order here.
inline FLOAT Dot(const FVector &A, const FVector &B)
{
    return A.Z * B.Z + (A.X * B.X + A.Y * B.Y);
}

// FindGadget: the first gadget of a class in the pawn's list, or 0. The name is ours.
inline ASGadget *FindGadget(ASBasePawn *Pawn, UClass *GadgetClass)
{
    for (ASGadget *G = Pawn->MyGadget; G; G = G->MyGadget)
        if (G->GetClass() == GadgetClass)
            return G;
    return 0;
}

// ASMineProxInteraction::CanUse: the player needs a gadget of the right kind that is not full, must
// look at the device and see it. A presence detector that has found a pawn cannot be taken.
UBOOL ASMineProxInteraction::CanUse(ASPlayerController *TheController)
{
    ASPresDetector *Detector = Cast<ASPresDetector>(Owner);
    if (Detector && Detector->bDetected)
        return 0;

    ASBasePawn *Pawn = (ASBasePawn *)TheController->Pawn;
    const FVector &Here = Location;
    FVector Direction;
    Direction.X = Here.X - Pawn->Location.X;
    Direction.Y = Here.Y - Pawn->Location.Y;
    Direction.Z = Here.Z - Pawn->Location.Z;
    Direction.Normalize();

    ASGadget *Gadget;
    if (TheController->SPawnType == SPAWNOFFENSE) {
        if (GetClass() == ASStickyCamInteraction::StaticClass()) {
            Gadget = FindGadget(Pawn, ASGadStickyCam::StaticClass());
            if (!Gadget)
                return 0;
            if (Gadget->Charge == ((ASGadget *)Gadget->GetClass()->GetDefaultObject())->Charge)
                return 0;
        }
    } else {
        if (GetClass() == ASMineProxInteraction::StaticClass()) {
            Gadget = FindGadget(Pawn, ASGadMultiMinesLauncher::StaticClass());
        } else {
            Gadget = FindGadget(Pawn, ASGadMultiPresDetectorLauncher::StaticClass());
        }
        if (!Gadget)
            return 0;
        if (Gadget->Charge == ((ASGadget *)Gadget->GetClass()->GetDefaultObject())->Charge)
            return 0;
    }

    FVector Axis = Rotation.Vector();
    if (Axis.Z <= 0.6f)
        Direction.Z = 0.0f;
    if (bInteractInFrontWithCollisions && MaxDistToInteract[0] == -1.0f)
        VirtualSlot79();

    FVector View;
    if (TheController->SPawnType == SPAWNOFFENSE)
        View = TheController->Pawn->Rotation.Vector();
    else
        View = TheController->Rotation.Vector();

    FVector End = TheController->Pawn->Location;
    if (Square(End.Z - Location.Z) < Square(TheController->Pawn->CollisionHeight))
        End.Z = Location.Z;

    FCheckResult Hit;
    if (GetClass() == ASStickyCamInteraction::StaticClass()) {
        return !bInUse && bUsable && Dot(View, Direction) > 0.0f
            && GetLevel()->SingleLineCheck(Hit, this, End, Location, TRACE_InteractionBlocks,
                                           GMath_Zero);
    } else {
        return !bPresenceDetected && !bInUse && bUsable && Dot(View, Direction) > 0.4f
            && GetLevel()->SingleLineCheck(Hit, this, End, Location, TRACE_InteractionBlocks,
                                           GMath_Zero);
    }
}
