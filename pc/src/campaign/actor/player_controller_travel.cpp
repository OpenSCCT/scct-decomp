// player_controller_travel.cpp -- APlayerController: natives that change the map and read the clipboard
#include "../core/clipboard.h"
#include "../engine/engine.h"
#include "../level/level.h"
#include "../script/script_frame.h"
#include "controllers.h"

// APlayerController::execClientTravel: sends the player to another map. The name comes from the native table.
void APlayerController::execClientTravel(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(URL);
    P_GET_BYTE(TravelType);
    P_GET_UBOOL(bItems);
    P_FINISH;

    if (Player) {
        UEngine *Engine = XLevel->Engine;
        Engine->SetClientTravel(Player, *URL, bItems, TravelType, 0);
    }
}

// APlayerController::execPasteFromClipboard: returns the text of the clipboard. The name comes from the native table.
void APlayerController::execPasteFromClipboard(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Text);
    P_FINISH;

    *(FString *)Result = appClipboardPaste();
}
