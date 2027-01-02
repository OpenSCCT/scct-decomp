// pattern_reaction.h -- how a pattern reacts to an AI event
#ifndef CAMPAIGN_GAME_AI_PATTERN_REACTION_H
#define CAMPAIGN_GAME_AI_PATTERN_REACTION_H

#include "pattern.h"

// VIEW: part of AEPattern, to be joined with pattern.h
class AEPatternReactions : public AEPattern {
public:
    // Whether the walk stored in the animation ends at a place the character can reach. EndLocation
    // receives that place. The name is invented.
    UBOOL CanPlayReaction(const FName &Anim, FVector &EndLocation);     // 0x292a30
    void Reaction(const FEAIEvent &AIEvent);                            // 0x2940a0
    void execReaction(FFrame &Stack, void *const Result);               // 0x295480
};

#endif
