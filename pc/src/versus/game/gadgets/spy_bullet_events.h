// spy_bullet_events.h -- the classes a spy bullet reaches, for the launcher's functions
#ifndef VERSUS_GAME_GADGETS_SPY_BULLET_EVENTS_H
#define VERSUS_GAME_GADGETS_SPY_BULLET_EVENTS_H

#include "launchers_layout.h"

// SBase.SProjMarqueurSpy: 0x358 bytes, the marker a spy bullet leaves on a wall
class ASProjMarqueurSpy : public ASBasicGamePlayObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    void eventRemoveActorInList(ASPAWNDEFENSE *ActorToRemove);

    INT TempsMarqueur;
    FLOAT fDetectionRadius;
    TArray<ASPAWNDEFENSE *> DetectedActor;
};

// Classes of which only the class object and one event are used.
class ASGameInfo : public UObject {
public:
    void eventBroadcastTeamLocalizedMessage(BYTE Team, UClass *MessageClass, INT Switch,
                                            APlayerReplicationInfo *RelatedPRI_1,
                                            APlayerReplicationInfo *RelatedPRI_2,
                                            UObject *OptionalObject);
};

class ASGameMessages {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SBasePawn.HitBySpyBullet, sent to a pawn as to an object
class ASBasePawnEvents : public UObject {
public:
    void eventHitBySpyBullet(INT Team);
};

#endif
