// ingredient_event_names.cpp -- makes the names of the script events of the EchelonIngredient package
#include "ingredient_event_names.h"

// RegisterIngredientEventNames: makes the name of each script event from its text. The name is invented.
void RegisterIngredientEventNames()
{
    INGREDIENT_Detection = FName(L"Detection", FNAME_Intrinsic);
    INGREDIENT_GetCurrentFOV = FName(L"GetCurrentFOV", FNAME_Intrinsic);
    INGREDIENT_GetHeightFactor = FName(L"GetHeightFactor", FNAME_Intrinsic);
    INGREDIENT_GetMaxFOV = FName(L"GetMaxFOV", FNAME_Intrinsic);
    INGREDIENT_GetVent = FName(L"GetVent", FNAME_Intrinsic);
    INGREDIENT_IsGranted = FName(L"IsGranted", FNAME_Intrinsic);
    INGREDIENT_PlayButtonSound = FName(L"PlayButtonSound", FNAME_Intrinsic);
    INGREDIENT_PlayClaw = FName(L"PlayClaw", FNAME_Intrinsic);
    INGREDIENT_PlayLilRail = FName(L"PlayLilRail", FNAME_Intrinsic);
    INGREDIENT_PlayOkSound = FName(L"PlayOkSound", FNAME_Intrinsic);
    INGREDIENT_PlayRail = FName(L"PlayRail", FNAME_Intrinsic);
    INGREDIENT_Push = FName(L"Push", FNAME_Intrinsic);
    INGREDIENT_ReleaseGaz = FName(L"ReleaseGaz", FNAME_Intrinsic);
    INGREDIENT_SetRelativeOffset = FName(L"SetRelativeOffset", FNAME_Intrinsic);
    INGREDIENT_SwitchLed = FName(L"SwitchLed", FNAME_Intrinsic);
    INGREDIENT_SwitchStart = FName(L"SwitchStart", FNAME_Intrinsic);
    INGREDIENT_UpdateDisplays = FName(L"UpdateDisplays", FNAME_Intrinsic);
    INGREDIENT_ValidateCoopUser = FName(L"ValidateCoopUser", FNAME_Intrinsic);
    INGREDIENT_ValidateUser = FName(L"ValidateUser", FNAME_Intrinsic);
}
