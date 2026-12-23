// game_replication.cpp -- the replication lists of the game's mission, team and interaction classes
//
// GetOptimizedRepList adds the index of every property that changed since the channel last sent it.
// Each class adds its own properties to the list of its base class.
#include "../../build.h"
#include "objective_replication.h"
#include "mission_replication.h"
#include "alarm_replication.h"
#include "s_team_info_replication.h"
#include "interact_object_replication.h"
#include "weapon_attaque_replication.h"
#include "cam_network_replication.h"

// ASObjective::GetOptimizedRepList
INT *ASObjective::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel)
{
    if (Role == ROLE_Authority) {
        DOREP(ASObjective, ObjectiveTaken);
        DOREP(ASObjective, MinTriggerTime);
        DOREP(ASObjective, iSimulatedObjectiveIsBeingTookUntil);
    }
    return Ptr;
}

// ASMission::GetOptimizedRepList
INT *ASMission::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                    UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = ASObjective::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(ASMission, ObjectivesLeft);
        DOREP(ASMission, TotalObjectivesLeft);
    }
    return Ptr;
}

// ASAlarm::GetOptimizedRepList
INT *ASAlarm::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                  UPackageMap *Map, UActorChannel *Channel)
{
    if (Role == ROLE_Authority) {
        if (bNetInitial) {
            DOREP(ASAlarm, Duration);
            DOREP(ASAlarm, MessagePriority);
        }
        DOREP(ASAlarm, bAlarmOn);
        DOREP(ASAlarm, StartTime);
    }
    return Ptr;
}

// ASTeamInfo::GetOptimizedRepList
INT *ASTeamInfo::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = ATeamInfo::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(ASTeamInfo, iNbObjectivesTaken);
        DOREP(ASTeamInfo, iNBGadgets);
        DOREP(ASTeamInfo, bDisallowedInv);
    }
    return Ptr;
}

// ASInteractObject::GetOptimizedRepList
INT *ASInteractObject::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                           UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(ASInteractObject, bInUse);
        DOREP(ASInteractObject, bUsable);
        DOREP(ASInteractObject, bPresenceDetected);
        DOREP(ASInteractObject, bInteractInFront);
        DOREP(ASInteractObject, bInteractInFrontWithCollisions);
        DOREP(ASInteractObject, iLastUsedTime);
        DOREP(ASInteractObject, iReusableTime);
        if (bNetInitial) {
            DOREP(ASInteractObject, ItRadius);
            DOREP(ASInteractObject, ItHeight);
        }
    }
    return Ptr;
}

// ASWeaponAttaque::GetOptimizedRepList
INT *ASWeaponAttaque::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                          UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = ASWeapon::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(ASWeaponAttaque, MuzzleCount);
        DOREP(ASWeaponAttaque, bLaserOn);
    }
    return Ptr;
}

// ASCamNetwork::GetOptimizedRepList
INT *ASCamNetwork::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                       UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = ASStickyCam::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(ASCamNetwork, aUsedByPawn);
        DOREP(ASCamNetwork, MuzzleCount);
    }
    return Ptr;
}

// ASStickyCam::GetOptimizedRepList
INT *ASStickyCam::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = ASOrientableObject::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(ASStickyCam, Smoke_NbDoses);
    }
    return Ptr;
}
