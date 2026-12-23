// devices.cpp -- the devices that watch: spy mine, camera, torch, presence detector and their
// replication
#include "devices_list_helpers.h"
#include "devices_layout.h"

// ASMinePiegeSpy::GetOptimizedRepList
INT *ASMinePiegeSpy::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                         UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = ASBasicGamePlayObject::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(ASMinePiegeSpy, bLaserHidden);
    }
    return Ptr;
}

// ASCamera::GetOptimizedRepList; the base class's list is left out.
INT *ASCamera::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                   UPackageMap *Map, UActorChannel *Channel)
{
    if (Role == ROLE_Authority) {
        DOREP(AActor, bEMFIsOn);
        DOREP(AActor, EMFOpacity);
        DOREP(AActor, EMFIntensity);
        DOREP(AActor, HeatIntensity);
        DOREP(ASCamera, RotationVelocity);
        DOREP(ASCamera, CameraDesiredRotation);
        DOREP(ASCamera, LightState);
        if (bNetInitial) {
            DOREP(AActor, Location);
            DOREP(AActor, bIgnoreEchelonLighting);
            DOREP(AActor, bIgnoreDynamicEchelonLighting);
            DOREP(AActor, bSpecialLit);
        }
    }
    return Ptr;
}

// ASGadTorche::GetOptimizedRepList
INT *ASGadTorche::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = ASGadget::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(ASGadTorche, bInUse);
    }
    return Ptr;
}

// ASProjGrenade::GetOptimizedRepList
INT *ASProjGrenade::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                        UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(ASProjGrenade, QuickLaunch);
    }
    return Ptr;
}

#define CAMERA_TRACE_FLAGS 0x286
#define ROTATOR_PER_HALF_DEGREE 91.0f       // half of the cone's angle, in units of FRotator

extern "C" int __cdecl abs(int Value);
#pragma intrinsic(abs)

// ASCamera::CheckPresence: whether an attacker stands in the cone the camera sees.
__declspec(noinline) UBOOL ASCamera::CheckPresence()
{
    for (INT i = 0; i < GetLevel()->DynamicActors.Num(); i++) {
        ASBasePawn *Pawn = (ASBasePawn *)GetLevel()->DynamicActors(i);
        if (Pawn && IsKindOf(Pawn, ASPawnAttaque::StaticClass()) && Pawn->Health > 0) {
            FCheckResult Hit;
            GetLevel()->SingleLineCheck(Hit, this, Pawn->Location, Location, CAMERA_TRACE_FLAGS,
                                        GMath_Zero);
            if (!Hit.Actor || Hit.Actor == Pawn) {
                FVector ToPawn = Pawn->Location - Location;
                FRotator Turn = ToPawn.Rotation() - Rotation;
                Turn.Pitch &= 0xffff;
                if (Turn.Pitch > 0x7fff)
                    Turn.Pitch -= 0x10000;
                Turn.Yaw &= 0xffff;
                if (Turn.Yaw > 0x7fff)
                    Turn.Yaw -= 0x10000;
                if (abs(Turn.Yaw) < VisibilityConeAngle * ROTATOR_PER_HALF_DEGREE
                    && abs(Turn.Pitch) < VisibilityConeAngle * ROTATOR_PER_HALF_DEGREE
                    && ToPawn.Size() < VisibilityMaxDistance) {
                    DetectedPawn = Cast<APawn>(Pawn);
                    DetectedLocation = Pawn->Location;
                    return 1;
                }
            }
        }
    }
    return 0;
}

// ASCamera::CheckPresence
void ASCamera::execCheckPresence(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    *(UBOOL *)Result = CheckPresence();
}

// guess: the error event's type for an unplugged cable
#define LAN_ERROR_CABLE 4

// ASRJ45Checker::TimerNative: reports a lost connection once.
void ASRJ45Checker::execTimerNative(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    if (PreviousState != 1)
        GTravelNotifyObject->eventErrorEventLAN(LAN_ERROR_CABLE);
    PreviousState = 1;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_CameraPresence(Native *Natives)
{
    Escape((void *)&GMath_Zero);
    Natives[0] = (Native)&ASCamera::execCheckPresence;
}
