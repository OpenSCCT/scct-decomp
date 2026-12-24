// latent_actions.h -- what a waiting state function waits for: values of FStateFrame::LatentAction
#ifndef CAMPAIGN_ACTOR_LATENT_ACTIONS_H
#define CAMPAIGN_ACTOR_LATENT_ACTIONS_H

// Each value is the index of the native that asks whether the wait is over. The names follow the natives that set them.
enum ELatentAction {
    LATENT_FinishInterpolation = 302,
    LATENT_Sleep               = 384,
    LATENT_FinishAnim          = 385,
    LATENT_FinishSequence      = 386,
    LATENT_MoveTo              = 501,
    LATENT_MoveToward          = 503,
    LATENT_FinishRotation      = 509,
    LATENT_WaitForLanding      = 528,
    LATENT_MoveToDestination   = 1101
};

#endif // CAMPAIGN_ACTOR_LATENT_ACTIONS_H
