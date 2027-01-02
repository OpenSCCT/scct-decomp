// civilian_views.h -- methods of ABaseCivilian and AEPattern that their shared headers do not declare
#ifndef CAMPAIGN_GAME_AI_CIVILIAN_VIEWS_H
#define CAMPAIGN_GAME_AI_CIVILIAN_VIEWS_H

#include "base_civilian.h"

// VIEW: part of ABaseCivilian, to be joined with base_civilian.h
// It adds no members. The names of the methods are invented where no script native has them.
class ABaseCivilianView : public ABaseCivilian {
public:
    // 0x2f9e0
    UBOOL SameNPCPortalZone(AEPawn *npc);
    // 0x29a4f0: a method of AEPattern
    void StopScriptedPatterns(AEAIController *Controller);
    // 0x3b200
    void ShareTeamStress();
    // 0x3b920
    void SetSearchAwareness();
    // 0x3fff0
    UBOOL AmIAloneInTeam();
    // 0x40cf0
    FLOAT GetNearestTeamMemberDist(FVector Loc, UBOOL bOnlyInAttack);
};

#endif // CAMPAIGN_GAME_AI_CIVILIAN_VIEWS_H
