// interact_locations.cpp -- where the player stands while he uses an object
#include "../../core/app_text.h"
#include "../../actor/level_infos.h"
#include "../../actor/pawns.h"
#include "../../math/scaled_vector.h"
#include "../objects/cryo_tank.h"
#include "../objects/cryo_tank_side.h"
#include "../objects/cruise_missile.h"
#include "../objects/cruise_missile_head.h"
#include "../objects/detonator.h"
#include "../objects/dual_lock.h"
#include "../objects/key_pad.h"
#include "../objects/med_kit.h"
#include "../objects/telemetric_device.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "cryo_tank_interaction.h"
#include "detonator_interaction.h"
#include "key_pad_interaction.h"
#include "med_kit_interaction.h"
#include "missile_interaction.h"
#include "telemetric_lock_interaction.h"

// AECryoTankInteraction::SetInteractLocation: overrides the function of AEInteractObject. The player stands
// before the tank and looks at it.
void AECryoTankInteraction::SetInteractLocation(APawn *interactPawn)
{
    FCoords Coords = GMath.UnitCoords / Rotation;
    FVector MovePos = Location;
    FLOAT Distance = interactPawn->CollisionRadius * 1.3f;
    MovePos += ScaledVector(Distance, Coords.XAxis);
    eventAdjustPawnPosition(interactPawn, MovePos);
    ((AEPawn *)interactPawn)->m_orientationEnd = (-Coords.XAxis).Rotation();
}

// AEDetonatorInteraction::SetInteractLocation: overrides the function of AEInteractObject. The player stands
// before the detonator and looks at it.
void AEDetonatorInteraction::SetInteractLocation(APawn *interactPawn)
{
    FCoords Coords = GMath.UnitCoords / Detonator->Rotation;
    FVector MovePos = Detonator->Location;
    FLOAT Distance = interactPawn->CollisionRadius * 1.3f;
    MovePos += ScaledVector(Distance, Coords.XAxis);
    eventAdjustPawnPosition(interactPawn, MovePos);
    ((AEPawn *)interactPawn)->m_orientationEnd = (-Coords.XAxis).Rotation();
}

// AEKeyPadInteraction::SetInteractLocation: overrides the function of AEInteractObject. The player stands
// before the key pad and looks at it.
void AEKeyPadInteraction::SetInteractLocation(APawn *interactPawn)
{
    FCoords Coords = GMath.UnitCoords / MyKeyPad->Rotation;
    FVector MovePos = MyKeyPad->Location;
    FLOAT Distance = interactPawn->CollisionRadius * 1.3f;
    MovePos += ScaledVector(Distance, Coords.XAxis);
    eventAdjustPawnPosition(interactPawn, MovePos);
    ((AEPawn *)interactPawn)->m_orientationEnd = (-Coords.XAxis).Rotation();
}

// AEMissileInteraction::SetInteractLocation: overrides the function of AEInteractObject. The player stands
// before the missile and looks at it.
void AEMissileInteraction::SetInteractLocation(APawn *interactPawn)
{
    FCoords Coords = GMath.UnitCoords / Rotation;
    FVector MovePos = Location;
    FLOAT Distance = interactPawn->CollisionRadius * 1.3f;
    MovePos += ScaledVector(Distance, Coords.YAxis);
    eventAdjustPawnPosition(interactPawn, MovePos);
    ((AEPawn *)interactPawn)->m_orientationEnd = (-Coords.YAxis).Rotation();
}

// AETelemetricLockInteraction::SetInteractLocation: overrides the function of AEInteractObject. The player stands
// before the lock and looks at it.
void AETelemetricLockInteraction::SetInteractLocation(APawn *interactPawn)
{
    FCoords Coords = GMath.UnitCoords / LockedDevice->Rotation;
    FVector MovePos = LockedDevice->Location;
    FLOAT Distance = interactPawn->CollisionRadius * 1.3f;
    MovePos += ScaledVector(Distance, Coords.XAxis);
    eventAdjustPawnPosition(interactPawn, MovePos);
    ((AEPawn *)interactPawn)->m_orientationEnd = (-Coords.XAxis).Rotation();
}

// AEMedKitInteraction::SetInteractLocation: overrides the function of AEInteractObject. The player stands
// before the cabinet and looks at it.
void AEMedKitInteraction::SetInteractLocation(APawn *interactPawn)
{
    FCoords Coords = GMath.UnitCoords / Owner->Rotation;
    FVector MovePos = Owner->Location;
    FLOAT Distance = interactPawn->CollisionRadius * 1.7f;
    MovePos += ScaledVector(Distance, Coords.XAxis);
    eventAdjustPawnPosition(interactPawn, MovePos);
    ((AEPawn *)interactPawn)->m_orientationEnd = (-Coords.XAxis).Rotation();
}
