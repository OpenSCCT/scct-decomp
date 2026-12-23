// versus_sbase_motion_tracking_actors.cpp -- which actors the motion tracking vision of SBase locks
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_core_math.h"

#include "versus_sbase_mission_types.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

inline FLOAT Square(FLOAT A) { return A * A; }

enum { TRACE_MotionBlocks = 0x86 };     // name invented
enum { SF_No3D = 0x10 };

class UViewport;

class UAudioSubsystem : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void SetViewport(UViewport *Viewport);
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual UBOOL PlaySound(AActor *Actor, INT Id, USound *Sound, const FVector &Location,
                            FLOAT Volume, FLOAT Radius, FLOAT Pitch, INT Flags,
                            FLOAT FadeDuration, FLOAT Priority, INT Bone);
};

class UEngine : public UObject {
public:
    BYTE             unk_28[0x34 - 0x28];
    UAudioSubsystem *Audio;
};

// Engine.Projectile; only its class is used here.
class AProjectile : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// ASMotionTrackingVision::execGetActors: locks what moves fast enough near the viewer with nothing
// solid between them, and lets go of what no longer does.
void ASMotionTrackingVision::execGetActors(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    if (!PlayerOwner || !PlayerOwner->Pawn)
        return;

    for (INT i = 0; i < LockedObjects.Num(); i++)
        LockedObjects(i).bRemove = 1;

    FVector ViewLocation;
    FName State = PlayerOwner->StateFrame->StateNode->GetFName();
    if (State == NAME_s_UseObject_CamNetwork && ((ASBasePawn *)PlayerOwner->Pawn)->UsedObject)
        ViewLocation = ((ASBasePawn *)PlayerOwner->Pawn)->UsedObject->Location;
    else if (PlayerOwner->ViewTarget
             && (State == NAME_s_MultiSpectating || State == NAME_s_Spectating_Visitor
                 || State == NAME_s_MultiSpectating_WhenKilled))
        ViewLocation = PlayerOwner->Location;
    else
        ViewLocation = PlayerOwner->Pawn->Location;

    for (INT i = 0; i < GetLevel()->Actors.Num(); i++) {
        AActor *Actor = GetLevel()->Actors(i);
        if (!Actor || Actor->bHidden)
            continue;
        if (!((Actor->Location - ViewLocation).SizeSquared()
              < Square(MaxDetectedDistance + Actor->CollisionRadius)))
            continue;
        if (!(appSqrt(Actor->Velocity.SizeSquared()) >= MinDetectedVelocity))
            continue;
        if (!IsKindOf(Actor, AProjectile::StaticClass())
            && (!IsKindOf(Actor, APawn::StaticClass()) || PlayerOwner->Pawn == Actor))
            continue;
        FCheckResult Hit;
        GetLevel()->SingleLineCheck(Hit, this, Actor->Location, ViewLocation, TRACE_MotionBlocks,
                                    GMath_Zero);
        while (Hit.Actor && Hit.Actor->bSeeThroughInMotionVision) {
            if (Hit.Next) {
                Hit = *Hit.Next;
            } else {
                Hit.Actor = 0;
                break;
            }
        }
        if (Hit.Actor && Hit.Actor != Actor)
            continue;
        INT Found;
        for (Found = 0; Found < LockedObjects.Num(); Found++)
            if (LockedObjects(Found).Actor == Actor)
                break;
        if (Found == LockedObjects.Num()) {
            LockedObjects.Insert(0, 1);
            FLockedObject &Locked = LockedObjects(0);
            Locked.Actor = Actor;
            Locked.StartTime = Level->TimeSeconds;
            Locked.EndTime = 0;
            Locked.bRemove = 0;
            Locked.ItsMyFriend = 0;
            if (GetLevel()->Engine->Audio)
                GetLevel()->Engine->Audio->PlaySound(PlayerOwner->Pawn, 1, detectsound,
                                                     ViewLocation, 1.0f, 64.0f, 1.0f, SF_No3D, 0,
                                                     0, -1);
        } else {
            LockedObjects(Found).bRemove = 0;
        }
    }

    for (INT i = 0; i < LockedObjects.Num();) {
        FLockedObject &Locked = LockedObjects(i);
        if (!Locked.bRemove) {
            i++;
            continue;
        }
        if (Locked.EndTime == 0.0) {
            Locked.EndTime = Level->TimeSeconds + KeepLockTime;
        } else if (Locked.EndTime + OutTime < Level->TimeSeconds) {
            LockedObjects.Remove(i);
            continue;
        }
        i++;
    }
}

// Scaffolding for the link, not part of the unit.
void RegisterNative(Native Function);
void Driver_GetActors()
{
    RegisterNative((Native)&ASMotionTrackingVision::execGetActors);
}
