// versus_cam_network_fire.cpp -- the shot of a network camera's shocker
#include "versus_cam_network_fire.h"

extern "C" __declspec(dllimport) int __cdecl rand();
extern const FLOAT InvRandMax;    // 1 / 32768, kept in a variable; name invented

// appFrand: a random number from 0 to 1.
inline FLOAT appFrand()
{
    return rand() * InvRandMax;
}

// ServerFire: hurts what the camera points at; anything of the world also shows an impact.
void ASCamNetwork::execServerFire(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Unused);    // the script passes a value of four bytes that nothing reads
    P_FINISH;

    FVector Start = Location;
    FCoords Coords = GMath.UnitCoords / Rotation;
    *(UBOOL *)Result = 1;
    if (aUsedByPawn) {
        if (((ASPAWNDEFENSE *)aUsedByPawn)->bLaserOn)
            Start += Coords.XAxis * 20.0f - Coords.YAxis * 11.0f + Coords.ZAxis * 11.0f;
        else
            Start += Coords.XAxis * 20.0f;

        FVector End = Start + Rotation.Vector() * 15000.0f;
        FCheckResult Hit = TraceBone(End, Start, 1, 1);
        if (Hit.Actor) {
            if (Hit.Actor->bWorldGeometry) {
                if (Hit.Actor->IsA(ASBasicGamePlayObject::StaticClass())
                    && ((ASBasicGamePlayObject *)Hit.Actor)->bDamageable)
                    Hit.Actor->eventTakeDamage(BaseDamage, aUsedByPawn, Hit.Location,
                                               -Hit.Normal * 1000.0f, SDTStickyShocker,
                                               Hit.PillTag);
                FRotator Facing = Hit.Normal.Rotation();
                Facing.Roll = (INT)(appFrand() * 65536.0f);
                if (Hit.Material) {
                    switch (((UMaterial *)Hit.Material)->SurfaceType) {
                    default:
                        Level->ImpactManager->eventAddImpact(ASImpactEffectShocker::StaticClass(),
                                                             Hit.Location + Hit.Normal, Facing);
                        break;
                    case SURFACE_MetalHard:
                    case SURFACE_MetalReverb:
                    case SURFACE_MetalSheet:
                        Level->ImpactManager->eventAddImpact(
                            ASImpactEffectShockerMetal::StaticClass(), Hit.Location + Hit.Normal,
                            Facing);
                        break;
                    }
                }
            } else if (!Hit.Actor->IsA(ASBasePawn::StaticClass())) {
                Hit.Actor->eventTakeDamage(BaseDamage, aUsedByPawn, Hit.Location,
                                           -Hit.Normal * 1000.0f, SDTStickyShocker, Hit.PillTag);
            } else {
                ((APawn *)Hit.Actor)->Controller->eventPawnTakeDamage(
                    0, aUsedByPawn, Hit.Location, (Hit.Location - Start) * 1000.0f,
                    SDTStickyShocker, Hit.PillTag, 0);
            }
        }
    }
}
