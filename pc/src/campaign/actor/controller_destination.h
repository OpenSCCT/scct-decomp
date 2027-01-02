// controller_destination.h -- the poll function of the latent MoveToDestination
#ifndef CAMPAIGN_ACTOR_CONTROLLER_DESTINATION_H
#define CAMPAIGN_ACTOR_CONTROLLER_DESTINATION_H

#include "controllers.h"

// VIEW: part of AController, to be joined with controllers.h. The name follows that of execPollFinishAnim.
class AControllerDestination : public AController {
public:
    void execPollMoveToDestination(FFrame &Stack, void *const Result);      // 0x186f30
};

// Brings a pawn one frame nearer to its end and returns whether it still has a way to go. The name is invented.
bool IsPawnMoving(APawn *Pawn);                                             // 0x184de0

#endif // CAMPAIGN_ACTOR_CONTROLLER_DESTINATION_H
