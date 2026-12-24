// ai_event_names.h -- the names of the script events that the EchelonAI package calls or looks for
#ifndef CAMPAIGN_GAME_AI_AI_EVENT_NAMES_H
#define CAMPAIGN_GAME_AI_AI_EVENT_NAMES_H

#include "../../object/name.h"

// The spelling comes from the strings that RegisterAIEventNames makes the names from. The prefix is invented.
extern FName ECHELONAI_GetOpenDoorType;
extern FName ECHELONAI_LookForPlayer;

void RegisterAIEventNames();

#endif // CAMPAIGN_GAME_AI_AI_EVENT_NAMES_H
