// versus_sbase_camera_presence.cpp -- the surveillance camera of SBase looks for an attacker
#include "versus_sbase_devices_layout.h"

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

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_CameraPresence(Native *Natives)
{
    Escape((void *)&GMath_Zero);
    Natives[0] = (Native)&ASCamera::execCheckPresence;
}
