// ai_volume.cpp -- script natives of AEAIVolume, AEAIZone and AVolume
#include "../math/core_math.h"
#include "../script/script_frame.h"
#include "../script/script_params.h"
#include "pawns.h"
#include "volumes.h"

// AEAIVolume::execLeavingEAIZonePortal: a player leaves a portal. The side he leaves on tells whether
// his zone sleeps or wakes. The name comes from the native table.
void AEAIVolume::execLeavingEAIZonePortal(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(APawn, PlayerPawn);
    P_FINISH;

    FVector Direction;
    Direction = (PlayerPawn->Location - Location).SafeNormal();
    FVector Forward = (GMath.UnitCoords / Rotation).XAxis;
    if ((Direction | Forward) >= 0.0f)
        AssociatedEAIZone->EnableZone(1, PlayerPawn);
    else
        AssociatedEAIZone->EnableZone(0, PlayerPawn);
}

// AEAIVolume::execNPCLeavingEAIZonePortal: a character leaves a portal towards the zone, which becomes
// his own if he is a member. The name comes from the native table.
void AEAIVolume::execNPCLeavingEAIZonePortal(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(APawn, NPCPawn);
    P_FINISH;

    FVector Direction;
    Direction = (NPCPawn->Location - Location).SafeNormal();
    FVector Forward = (GMath.UnitCoords / Rotation).XAxis;
    if ((Direction | Forward) >= 0.0f) {
        AEAIZone *Zone = AssociatedEAIZone;
        for (INT i = 0; i < Zone->Members.Num(); i++) {
            if (Zone->Members(i) == NPCPawn) {
                NPCPawn->CurrentEAIZone = Zone;
                break;
            }
        }
    }
}

// AEAIZone::execStartAlarm: the script door to StartAlarm. The name comes from the native table.
void AEAIZone::execStartAlarm(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(APawn, Starter);
    P_GET_VECTOR_OPTX(Loc, GDefaultVector);
    P_GET_BYTE(bForceAlarm);
    P_GET_OBJECT(AActor, InstigatorActor);
    P_FINISH;

    StartAlarm(0, Starter, Loc, bForceAlarm, InstigatorActor);
}

// AVolume::execEncompLoc: whether a place lies in the volume. The name comes from the native table.
void AVolume::execEncompLoc(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(_Loc);
    P_FINISH;

    *(UBOOL *)Result = Encompasses(_Loc);
}
