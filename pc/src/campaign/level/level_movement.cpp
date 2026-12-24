// level_movement.cpp -- ULevel: moving actors to another place
#include "../actor/lights.h"
#include "../engine/editor_globals.h"
#include "../mesh/skeletal_mesh.h"
#include "level.h"

// ULevel::FarMoveActor
//
// Puts an actor somewhere else at once, with what is attached to it, when it fits there. The name is that of the
// Versus executable's function.
UBOOL ULevel::FarMoveActor(AActor *Actor, FVector DestLocation, UBOOL bTest, UBOOL bNoCheck, UBOOL bAttachedMove)
{
    if (GIsEditor ? !Actor->bMovable : Actor->bStatic) {
        return 0;
    }
    if (Actor->Location == DestLocation) {
        return 1;
    }
    if (Actor->bInvalidateLightCachingIfMoved && ((ALight *)Actor)->LightEffect >= 2) {
        Actor->bLightCachingValid = 0;
    }
    if (Actor->bUseCollision && Hash) {
        Hash->RemoveActor(Actor);
    }
    FVector NewLocation = DestLocation;
    UBOOL Result = 1;
    if (!bNoCheck && (Actor->bCollides || Actor->bCollideWhenPlacing)) {
        DWORD TraceFlags = 4;
        if (Actor->bIsPlayerPawn) {
            TraceFlags = 0x8004;
        } else if (Actor->bIsNPCPawn) {
            TraceFlags = 0x10004;
        } else if (Actor->bIsProjectile) {
            TraceFlags = 0x20004;
        }
        Result = FindSpot(Actor, Actor->GetCylinderExtent(), NewLocation, TraceFlags);
    }
    if (Result && !bTest && !bNoCheck) {
        Result = !CheckEncroachment(Actor, NewLocation, Actor->Rotation, 1);
    }
    if (Result) {
        Actor->Location = NewLocation;
        if (!bTest) {
            Actor->bJustTeleported = 1;
            if (!bAttachedMove) {
                Actor->SetBase(0);
            }
            if (Actor->Attached.Num() > 0) {
                FCoords ActorCoords = Actor->ToLocal();
                for (INT i = 0; i < Actor->Attached.Num(); i++) {
                    AActor *Other = Actor->Attached(i);
                    if (Other && Other->AttachmentBone == NAME_None && Other->AttachmentAnimation == INDEX_NONE) {
                        FCoords Coords = GMath.UnitCoords / Other->RelativeRotation / Other->RelativeLocation;
                        FCoords NewCoords = Coords * ActorCoords;
                        FarMoveActor(Other, NewCoords.Origin, 0, bNoCheck, 1);
                    }
                }
            }
        }
        if (Actor->HavokData && Actor->Physics < PHYS_Havok) {
            Actor->VirtualSlot34();
        }
    }
    if (Actor->bUseCollision && Hash) {
        Hash->AddActor(Actor);
    }
    if (Result) {
        Actor->SetZone(bTest, 0);
    }
    if (!bTest) {
        Actor->ClearRenderData();
    }
    return Result;
}
