// versus_spy_bullet_events_link.cpp -- the events a spy bullet sends, linked in as context
//
// Never a unit of its own: retail's script events are recorded elsewhere as thunks.
#include "versus_spy_bullet_events.h"

struct ASProjMarqueurSpy_eventRemoveActorInList_Parms {
    ASPAWNDEFENSE *ActorToRemove;
};

struct ASGameInfo_eventBroadcastTeamLocalizedMessage_Parms {
    BYTE Team;
    UClass *MessageClass;
    INT Switch;
    APlayerReplicationInfo *RelatedPRI_1;
    APlayerReplicationInfo *RelatedPRI_2;
    UObject *OptionalObject;
};

struct ASBasePawn_eventHitBySpyBullet_Parms {
    INT Team;
};

// FAKEMATCH: the original is ASProjMarqueurSpy::eventRemoveActorInList, 0x1a2c40
__declspec(noinline) void ASProjMarqueurSpy::eventRemoveActorInList(ASPAWNDEFENSE *ActorToRemove)
{
    ASProjMarqueurSpy_eventRemoveActorInList_Parms Parms;
    Parms.ActorToRemove = ActorToRemove;
    ProcessEvent(FindFunctionChecked(NAME_RemoveActorInList, 0), &Parms, 0);
}

// FAKEMATCH: the original is ASGameInfo::eventBroadcastTeamLocalizedMessage, 0x1a2c70
__declspec(noinline) void ASGameInfo::eventBroadcastTeamLocalizedMessage(
    BYTE Team, UClass *MessageClass, INT Switch, APlayerReplicationInfo *RelatedPRI_1,
    APlayerReplicationInfo *RelatedPRI_2, UObject *OptionalObject)
{
    ASGameInfo_eventBroadcastTeamLocalizedMessage_Parms Parms;
    Parms.Team = Team;
    Parms.MessageClass = MessageClass;
    Parms.Switch = Switch;
    Parms.RelatedPRI_1 = RelatedPRI_1;
    Parms.RelatedPRI_2 = RelatedPRI_2;
    Parms.OptionalObject = OptionalObject;
    ProcessEvent(FindFunctionChecked(NAME_BroadcastTeamLocalizedMessage, 0), &Parms, 0);
}

// FAKEMATCH: the original is ASBasePawn::eventHitBySpyBullet, 0x1a2cc0
__declspec(noinline) void ASBasePawnEvents::eventHitBySpyBullet(INT Team)
{
    ASBasePawn_eventHitBySpyBullet_Parms Parms;
    Parms.Team = Team;
    ProcessEvent(FindFunctionChecked(NAME_HitBySpyBullet, 0), &Parms, 0);
}

// Scaffolding for the link, not part of the unit.
void Driver_SpyBulletEvents(UObject **O, INT *I, APlayerReplicationInfo **P, ASPAWNDEFENSE **D)
{
    ((ASProjMarqueurSpy *)O[0])->eventRemoveActorInList(D[0]);
    ((ASProjMarqueurSpy *)O[1])->eventRemoveActorInList(D[1]);
    ((ASGameInfo *)O[2])->eventBroadcastTeamLocalizedMessage(I[0], (UClass *)O[3], I[1], P[0],
                                                             P[1], O[4]);
    ((ASGameInfo *)O[5])->eventBroadcastTeamLocalizedMessage(I[2], (UClass *)O[6], I[3], P[2],
                                                             P[3], O[7]);
    ((ASBasePawnEvents *)O[8])->eventHitBySpyBullet(I[4]);
    ((ASBasePawnEvents *)O[9])->eventHitBySpyBullet(I[5]);
}
