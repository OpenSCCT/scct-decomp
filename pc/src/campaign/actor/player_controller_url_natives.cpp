// player_controller_url_natives.cpp -- script natives of APlayerController for the address of the map and the console

#include "../core/fstring_inline.h"
#include "../engine/engine.h"
#include "../engine/viewport.h"
#include "../level/level.h"
#include "../object/checked_cast.h"
#include "../script/script_frame.h"
#include "controllers.h"
#include "pawns.h"

// APlayerController::execUpdateURL: sets an option of the last address, and keeps it as a default if asked to
void APlayerController::execUpdateURL(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(NewOption);
    P_GET_STR(NewValue);
    P_GET_UBOOL(bSaveDefault);
    P_FINISH;

    UGameEngine *GameEngine = CastChecked<UGameEngine>(GetLevel()->Engine);
    GameEngine->LastURL.AddOption(*(NewOption + L"=" + NewValue));
    if (bSaveDefault)
        GameEngine->LastURL.SaveOption(L"DefaultPlayer", *NewOption, L"User");
}

// APlayerController::execGetDefaultURL: the value of an option in the player's defaults
void APlayerController::execGetDefaultURL(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Option);
    P_FINISH;

    FURL URL;
    URL.LoadOptions(L"DefaultPlayer", L"User");
    *(FString *)Result = FString(URL.GetOption(*(Option + FString(L"=")), L""));
}
