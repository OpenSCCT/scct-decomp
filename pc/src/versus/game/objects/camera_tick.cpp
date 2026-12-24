// camera_tick.cpp -- the tick of the surveillance camera of SBase: its light, its
// watch over an attacker and its patrol

// Retail calls FVector::operator- here and expands it elsewhere.
#define VERSUS_VECTOR_CALL __declspec(noinline)
#define VERSUS_ROTATION_ELSEWHERE
#define VERSUS_VECTOR_SUBTRACT_CALLED   // retail calls the copy out of line
#include "devices_layout.h"

// Retail calls this copy here; the link would expand it.
__declspec(noinline) inline FVector FVector::operator-(const FVector &V) const
{
    return FVector(X - V.X, Y - V.Y, Z - V.Z);
}

#define ANY_PACKAGE ((UObject *)-1)

extern "C" int __cdecl abs(int Value);
#pragma intrinsic(abs)

// The states of the camera's light; names invented.
enum {
    LIGHT_Broken,
    LIGHT_Off,
    LIGHT_Watching,
    LIGHT_Alert
};

#define ROTATOR_PER_HALF_DEGREE 91          // units of FRotator; names invented
#define PITCH_DISABLED          -12000
#define PITCH_VELOCITY          10000
#define PATROL_END_MARGIN       100

template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

// Brings an angle between -0x7fff and 0x8000.
#define NORMALIZE_ANGLE(Angle) \
    Angle &= 0xffff; \
    if (Angle > 0x7fff) \
        Angle -= 0x10000;

// ASCamera::Tick
UBOOL ASCamera::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AActor::Tick(DeltaTime, TickType))
        return 0;

    if (LightState != LocalLightState) {
        LocalLightState = LightState;
        if (LightState == LIGHT_Watching) {
            Skins(1) = LightGreen;
            AmbientSound = 0;
        } else if (LightState == LIGHT_Alert) {
            Skins(1) = LightRed;
            AmbientSound = CamBipbip;
        } else if (LightState < LIGHT_Watching) {
            Skins(1) = LightOff;
            AmbientSound = 0;
        }
        if (LocalLightState == LIGHT_Broken) {
            if (!MalfunctionEmitter)
                MalfunctionEmitter = (AEmitter *)GetLevel()->SpawnActor(
                    Cast<UClass>(StaticFindObject(UClass::StaticClass(), ANY_PACKAGE, NAME_SBase,
                                                  NAME_None, NAME_SMalfunctionEmitter, 0)),
                    NAME_None, Location, Rotation, 0, 0, 0, this, 0);
        } else if (MalfunctionEmitter) {
            MalfunctionEmitter->VirtualSlot80();
            MalfunctionEmitter = 0;
        }
    }

    FRotator Turn;
    if (Role == ROLE_Authority) {
        if (LightState > LIGHT_Off) {
            if (bSomethingIsDetected && DetectedPawn) {
                FVector ToPawn = DetectedLocation - Location;
                FRotator ToPawnRotation = ToPawn.Rotation();
                Turn = ToPawnRotation - InitialRotation;
                NORMALIZE_ANGLE(Turn.Yaw);
                if (abs(Turn.Yaw) < PatrolAngle * ROTATOR_PER_HALF_DEGREE) {
                    CameraDesiredRotation = ToPawnRotation;
                    CameraDesiredRotation.Pitch = InitialRotation.Pitch;
                }
                if (GetLevel()->TimeSeconds - fDetectionTime > DetectionDelay) {
                    if (CheckPresence()) {
                        eventTriggerEvent(Event, this, DetectedPawn);
                        fDetectionTime = GetLevel()->TimeSeconds;
                    } else {
                        bSomethingIsDetected = 0;
                        LightState = LIGHT_Watching;
                        Turn = Rotation - InitialRotation;
                        NORMALIZE_ANGLE(Turn.Yaw);
                        if (Turn.Yaw > 0)
                            PatrolDirection = -1;
                        else
                            PatrolDirection = 1;
                        CameraDesiredRotation = InitialRotation;
                        CameraDesiredRotation.Yaw
                            += PatrolDirection * PatrolAngle * ROTATOR_PER_HALF_DEGREE;
                        NORMALIZE_ANGLE(CameraDesiredRotation.Pitch);
                        NORMALIZE_ANGLE(CameraDesiredRotation.Yaw);
                        fCheckPeriode = 0.5f;
                    }
                }
            } else {
                Turn = Rotation - InitialRotation;
                NORMALIZE_ANGLE(Turn.Yaw);
                if (PatrolAngle > 0
                    && abs(Turn.Yaw - PatrolDirection * PatrolAngle * ROTATOR_PER_HALF_DEGREE)
                        < PATROL_END_MARGIN) {
                    PatrolDirection = -PatrolDirection;
                    CameraDesiredRotation = InitialRotation;
                    CameraDesiredRotation.Yaw
                        += PatrolDirection * PatrolAngle * ROTATOR_PER_HALF_DEGREE;
                    NORMALIZE_ANGLE(CameraDesiredRotation.Pitch);
                    NORMALIZE_ANGLE(CameraDesiredRotation.Yaw);
                }
            }
        } else {
            CameraDesiredRotation = InitialRotation;
            CameraDesiredRotation.Pitch = PITCH_DISABLED;
            NORMALIZE_ANGLE(CameraDesiredRotation.Pitch);
            NORMALIZE_ANGLE(CameraDesiredRotation.Yaw);
        }
    }

    Turn = CameraDesiredRotation - Rotation;
    NORMALIZE_ANGLE(Turn.Pitch);
    NORMALIZE_ANGLE(Turn.Yaw);
    if (Turn.Yaw)
        Turn.Yaw = Clamp<FLOAT>(Turn.Yaw / abs(Turn.Yaw) * RotationVelocity * DeltaTime,
                                -abs(Turn.Yaw), abs(Turn.Yaw));
    if (Turn.Pitch)
        Turn.Pitch = Clamp<FLOAT>(Turn.Pitch / abs(Turn.Pitch) * PITCH_VELOCITY * DeltaTime,
                                  -abs(Turn.Pitch), abs(Turn.Pitch));
    FCheckResult Hit(1.0f, 0);
    GetLevel()->MoveActor(this, GMath_Zero, Rotation + Turn, Hit, 0, 0, 0, 0, 0);
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Driver_CameraTick(ASCamera *Camera, FVector *V)
{
    Camera->ASCamera::Tick(V->X, LEVELTICK_All);
}

#include "devices_layout.h"

// AActor::eventTriggerEvent (retail 0x186500)
struct AActor_eventTriggerEvent_Parms {
    FName   EventName;
    AActor *Other;
    APawn  *EventInstigator;
};

__declspec(noinline) void AActor::eventTriggerEvent(FName EventName, AActor *Other,
                                                    APawn *EventInstigator)
{
    AActor_eventTriggerEvent_Parms Parms;
    Parms.EventName = EventName;
    Parms.Other = Other;
    Parms.EventInstigator = EventInstigator;
    ProcessEvent(FindFunctionChecked(NAME_TriggerEvent, 0), &Parms, 0);
}
