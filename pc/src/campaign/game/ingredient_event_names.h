// ingredient_event_names.h -- the names of the script events that the EchelonIngredient package calls or looks for
#ifndef CAMPAIGN_GAME_INGREDIENT_EVENT_NAMES_H
#define CAMPAIGN_GAME_INGREDIENT_EVENT_NAMES_H

#include "../object/name.h"

// One name for each event of the package, in alphabetical order (0x1122fed8 on). The spelling comes from
// the strings that RegisterIngredientEventNames makes them from. The prefix is invented.
extern FName INGREDIENT_Detection;
extern FName INGREDIENT_GetCurrentFOV;
extern FName INGREDIENT_GetHeightFactor;
extern FName INGREDIENT_GetMaxFOV;
extern FName INGREDIENT_GetVent;
extern FName INGREDIENT_IsGranted;
extern FName INGREDIENT_PlayButtonSound;
extern FName INGREDIENT_PlayClaw;
extern FName INGREDIENT_PlayLilRail;
extern FName INGREDIENT_PlayOkSound;
extern FName INGREDIENT_PlayRail;
extern FName INGREDIENT_Push;
extern FName INGREDIENT_ReleaseGaz;
extern FName INGREDIENT_SetRelativeOffset;
extern FName INGREDIENT_SwitchLed;
extern FName INGREDIENT_SwitchStart;
extern FName INGREDIENT_UpdateDisplays;
extern FName INGREDIENT_ValidateCoopUser;
extern FName INGREDIENT_ValidateUser;

void RegisterIngredientEventNames();

#endif // CAMPAIGN_GAME_INGREDIENT_EVENT_NAMES_H
