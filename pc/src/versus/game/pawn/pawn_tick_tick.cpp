// pawn_tick_tick.cpp -- what a pawn does each frame

#include "pawn_tick.h"
#include "../../core/core_globals.h"

enum { MAX_CARRIED_GADGETS = 4 };       // name invented

// SBase.SGadTorche: a flashlight. Its own members are not needed here.
class ASGadTorche : public ASGadget {
public:
    static UClass PrivateStaticClass;
};

// Engine.ERainVolume: 0x340 bytes
class AERainVolume : public AActor {
public:
    static UClass PrivateStaticClass;

    FVector m_RainSize;
    FLOAT   m_RainFalloff;
    FLOAT   m_RainFadeScale;
};

UObject *__stdcall FindFieldInHash(UStruct *Struct, FFieldHash *Hash, FName InName);

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    if (!SomeBase || Class == SomeBase)
        return 1;
    return Class->PrimeProduct % SomeBase->Prime == 0;
}

inline UBOOL UObject::IsProbing(FName ProbeName) const
{
    return ProbeName.Index < NAME_ProbeFirst || ProbeName.Index >= NAME_ProbeEnd || !StateFrame
        || (StateFrame->ProbeMask & ((unsigned __int64)1 << (ProbeName.Index - NAME_ProbeFirst)));
}

inline UFunction *CastFunction(UObject *Found)
{
    if (Found && (Found->GetClass()->ClassCastFlags & CLASS_IsAUFunction))
        return (UFunction *)Found;
    return 0;
}

inline UObject *UObject::FindInStateOrClass(FName InName, INT Global)
{
    if (StateFrame && StateFrame->StateNode && !Global) {
        UObject *Found = FindFieldInHash(StateFrame->StateNode, &StateFrame->StateNode->FieldHash,
                                         InName);
        if (Found)
            return Found;
    }
    return FindFieldInHash(Class, &Class->FieldHash, InName);
}

// FindFunction: the inline twin of FindFunctionChecked. Name invented.
inline UFunction *FindFunction(UObject *Object, FName Name)
{
    if (!GIsScriptable)
        return 0;
    return CastFunction(Object->FindInStateOrClass(Name, 0));
}

inline void eventBeginWetSkin(ASBasePawn *Pawn)
{
    Pawn->ProcessEvent(FindFunction(Pawn, NAME_BeginWetSkin), 0, 0);
}
inline void eventRestoreSkins(ASBasePawn *Pawn)
{
    Pawn->ProcessEvent(Pawn->FindFunctionChecked(NAME_RestoreSkins, 0), 0, 0);
}
inline void eventTick(AActor *Actor, FLOAT DeltaTime)
{
    struct {
        FLOAT DeltaTime;
    } Parms;
    Parms.DeltaTime = DeltaTime;
    Actor->ProcessEvent(Actor->FindFunctionChecked(NAME_Tick, 0), &Parms, 0);
}

// Actor as a player controller, if it is one. Name invented.
inline APlayerController *AsPlayerController(AActor *Actor)
{
    if (Actor->bIsAPlayerController) {
        for (UStruct *C = Actor->GetClass(); C; C = C->GetSuperStruct())
            if (C == &APlayerController::PrivateStaticClass)
                return (APlayerController *)Actor;
    }
    return 0;
}

// ASBasePawn::Tick
UBOOL ASBasePawn::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (bStasis && (Physics == PHYS_None || Physics == PHYS_Rotating)
        && GetLevel()->TimeSeconds - LastRenderTime > 5.0 && Level->NetMode == 0) {
        bTicked = GetLevel()->Ticked;
        return 1;
    }

    INT NumVolumes = GetLevel()->RainVolumes.Num();
    if (CurrentRainVolume && CurrentRainVolume->IsA(&AERainVolume::PrivateStaticClass))
        CurrentRainVolume = 0;
    for (INT i = 0; i < NumVolumes; i++) {
        if (GetLevel()->RainVolumes(i)
            && ((UERainPrimitive *)GetLevel()->RainVolumes(i)->GetPrimitive())
                   ->PointInside(Location)) {
            CurrentRainVolume = GetLevel()->RainVolumes(i);
            break;
        }
    }

    if (Role == ROLE_Authority) {
        if (CurrentRainVolume) {
            // The volume's own rate stands in brackets: the shipped editor's copy, 0x11206102,
            // loads it before DeltaTime too, and this compiler without a link gives that order
            // only with them.
            if (CurrentRainVolume->IsA(&AERainVolume::PrivateStaticClass))
                HeatIntensity = Clamp(
                    HeatIntensity - DeltaTime * (((AERainVolume *)CurrentRainVolume)->m_RainFalloff)
                        / (HeatTransitionTime / (1.f - InRainHeatIntensity) * 100.f),
                    InRainHeatIntensity, 1.f);
            else
                HeatIntensity = Clamp(HeatIntensity - DeltaTime * 2.f
                                          / (HeatTransitionTime / (1.f - InRainHeatIntensity)),
                                      InRainHeatIntensity, 1.f);
        } else {
            HeatIntensity = Clamp(HeatIntensity + DeltaTime
                                      / (HeatTransitionTime / (1.f - InRainHeatIntensity)),
                                  InRainHeatIntensity, 1.f);
        }

        INT Slot = 0;
        for (ASGadget *Gadget = MyGadget; Gadget; Gadget = Gadget->MyGadget) {
            if (!Gadget->IsA(&ASGadTorche::PrivateStaticClass)
                && !Gadget->IsA(&ASGadTorcheLaser::PrivateStaticClass)
                && Slot < MAX_CARRIED_GADGETS) {
                if (aGadgetType[Slot] != Gadget->GetUniqueIDByClass())
                    aGadgetType[Slot] = Gadget->GetUniqueIDByClass();
                switch (Slot) {
                case 0:
                    if (aNbChargesGad0 != Gadget->Charge)
                        aNbChargesGad0 = Gadget->Charge;
                    break;
                case 1:
                    if (aNbChargesGad1 != Gadget->Charge)
                        aNbChargesGad1 = Gadget->Charge;
                    break;
                case 2:
                    if (aNbChargesGad2 != Gadget->Charge)
                        aNbChargesGad2 = Gadget->Charge;
                    break;
                case 3:
                    if (aNbChargesGad3 != Gadget->Charge)
                        aNbChargesGad3 = Gadget->Charge;
                    break;
                }
                Slot++;
            }
        }
    }

    if (CurrentRainVolume) {
        if (!bWet) {
            eventBeginWetSkin(this);
            bWet = 1;
        }
    } else if (bWet && HeatIntensity == 1.f) {
        eventRestoreSkins(this);
        bWet = 0;
    }

    SelfIllumFactor = 255 - (BYTE)((HeatIntensity - InRainHeatIntensity)
                                   * (255.0 / (1.f - InRainHeatIntensity)));
    m_prevPos = Location;
    if (!VirtualSlot52())
        return 0;

    bTicked = GetLevel()->Ticked;
    if (TickType == LEVELTICK_ViewportsOnly && !VirtualSlot56())
        return 1;

    UpdateAnimation(DeltaTime);
    if (RemoteRole == ROLE_AutonomousProxy) {
        AActor *Top = GetTopOwner();
        APlayerController *Player = AsPlayerController(Top);
        if (!Player || !Player->LocalPlayerController()) {
            if (IsProbing(NAME_Tick))
                eventTick(this, DeltaTime);
            ProcessState(DeltaTime);
            UpdateTimers(DeltaTime);
            if (Physics == PHYS_RootMotion || Physics == PHYS_FollowParent
                || (Physics == PHYS_Repositionnal && bServerControlsRepos)) {
                if (Velocity.X != 0.f || Velocity.Y != 0.f || Velocity.Z != 0.f
                    || Physics == PHYS_RootMotion || Physics == PHYS_FollowParent
                    || (Physics == PHYS_Repositionnal && bServerControlsRepos))
                    performPhysics(Level->TimeSeconds - Player->ServerTimeStamp);
                Player->ServerTimeStamp = Level->TimeSeconds;
            } else if (Physics == PHYS_Falling) {
                FLOAT Elapsed = Level->TimeSeconds - Player->ServerTimeStamp;
                if (Elapsed > 0.1f && Player->ServerTimeStamp != 0.f) {
                    performPhysics(Elapsed);
                    Player->CurrentTimeStamp += Level->TimeSeconds - Player->ServerTimeStamp;
                    Player->ServerTimeStamp = Level->TimeSeconds;
                }
            }
        } else {
            TickAuthoritative(DeltaTime);
        }
    } else if (Role > ROLE_SimulatedProxy) {
        TickAuthoritative(DeltaTime);
    } else if (Role == ROLE_SimulatedProxy) {
        TickSimulated(DeltaTime);
    }

    if (!bDeleteMe)
        TickSpecial(DeltaTime);
    return 1;
}

// The link reads the functions below as context. Other sources record them.

UBOOL TestPoint(const FVector &Point);
UBOOL TestBounds(UERainPrimitive *Primitive);

// PointInside (retail 0x104ba0), cut down to what decides its registers.
__declspec(noinline) bool UERainPrimitive::PointInside(const FVector &Point)
{
    TestPoint(Point);
    TestPoint(Point);
    TestBounds(this);
    return TestBounds(this) ? true : false;
}
