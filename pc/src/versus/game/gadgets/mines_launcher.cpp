// mines_launcher.cpp -- ASGadMultiMinesLauncher::execUseMine

#include "../camera/level.h"
#include "../objects/actor_layout.h"

extern "C" double __cdecl fabs(double Value);

enum {
    TRACE_VisBlocking = 0x86,   // names invented
    TRACE_MineSurface = 0x496
};

class AMover : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class ASMines : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class ASComputerObjectiveTrigger : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// ASGadMultiMinesLauncher::execUseMine: finds the surface in front of the player and which of the
// mines can be placed on it
void ASGadMultiMinesLauncher::execUseMine(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    APawn *Pawn = (APawn *)Owner;
    HitActor = 0;
    FVector Start;
    FVector End;
    if (Pawn) {
        FCoords View = GMath.UnitCoords / Pawn->GetViewRotation();
        if (!(View.XAxis.Z > 0.4)) {
            FVector Eye(0, 0, Pawn->EyeHeight);
            Eye += Pawn->WalkBob;
            FLOAT Z = Eye.Z + Pawn->Location.Z;
            FLOAT Y = Eye.Y + Pawn->Location.Y;
            Start.X = Eye.X + Pawn->Location.X;
            Start.Y = Y;
            Start.Z = Z;
            FVector Reach = View.XAxis * 55.0f;
            End.X = Start.X + Reach.X;
            End.Y = Y + Reach.Y;
            End.Z = Z + Reach.Z;
            FCheckResult Hit(1.0f);
            INT i;
            XLevel->SingleLineCheck(Hit, Owner, End, Start, TRACE_MineSurface);
            if ((Hit.Actor && Hit.Actor->IsA(AMover::StaticClass()))
                || (FLOAT)fabs(Hit.Normal.Z) > 0.5f) {
                HitLocation = GMath_Zero;
                HitNormal = GMath_Zero;
                HitActor = 0;
                return;
            }
            if (Hit.Time != 1.0) {
                for (i = 0; i < XLevel->Actors.Num(); i++) {
                    AActor *Actor = XLevel->Actors(i);
                    if (Actor
                        && ((Actor->IsA(ASMines::StaticClass())
                             && (Actor->Location - Hit.Location).SizeSquared() < 156.25f)
                            || (Actor->IsA(ASComputerObjectiveTrigger::StaticClass())
                                && (Actor->Location - Hit.Location).SizeSquared() < 2025.0f))) {
                        Hit.Actor = Actor;
                        break;
                    }
                }
            }
            HitLocation = Hit.Location;
            HitNormal = (Hit.Normal | View.XAxis) < 0.0f ? Hit.Normal : -Hit.Normal;
            HitActor = Hit.Actor;
            for (i = 0; i < NbIT - 2; i++) {
                CanUse[i] = 1;
                if (fMaxOppositeWallDistance[i] > 0.0f) {
                    XLevel->SingleLineCheck(Hit, Owner,
                                            HitLocation + HitNormal * fMaxOppositeWallDistance[i],
                                            HitLocation + HitNormal * 2.0f, TRACE_VisBlocking);
                    if (Hit.Time == 1.0f)
                        CanUse[i] = 0;
                }
            }
        }
    }
}

// Never a unit of its own.

// The link reads the functions below as context. Other sources record them.

// UObject::IsA: whether the object is of a class or of one made from it. The real body, which
// ends in '% SomeBase->Prime == 0', leaves the register of 'this' alone and the link then keeps
// values in it across the call. Retail does not. The shift makes this body use that register.
// FAKEMATCH: the original is UObject::IsA, 0x92b40, recorded from versus_leaf_092b40.cpp
__declspec(noinline) UBOOL UObject::IsA(UClass *SomeBase) const
{
    if (!SomeBase || Class == SomeBase)
        return 1;
    return Class->PrimeProduct % SomeBase->Prime == Class->PrimeProduct >> (SomeBase->Prime & 31);
}
