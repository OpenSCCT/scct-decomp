// viewport_players.cpp -- ActorInputSelector: makes a player the current one of the viewport
#include "../actor/controllers.h"
#include "viewport.h"

// ActorInputSelector::SelectPlayer: gives the viewport the controller, the input and the size of a player's picture.
// The name is invented.
UBOOL ActorInputSelector::SelectPlayer(BYTE Player)
{
    if (Player >= Players.Num()) {
        return 0;
    }
    FViewportPlayer *Entry = Players(Player);
    if (!Entry || !Entry->Actor) {
        return 0;
    }
    Viewport->Input = Entry->Input;
    Viewport->Actor = Entry->Actor;
    Viewport->SizeX = (INT)Entry->Actor->fViewportResX;
    Viewport->SizeY = (INT)Entry->Actor->fViewportResY;
    return 1;
}

// ActorInputSelector::SelectPlayer: the same, on request only for a player of one kind. The name is invented.
UBOOL ActorInputSelector::SelectPlayer(BYTE Player, UBOOL bOnlyMarked)
{
    if (Player >= Players.Num()) {
        return 0;
    }
    FViewportPlayer *Entry = Players(Player);
    if (!Entry || !Entry->Actor || (bOnlyMarked && !(Entry->unk_2 & 2))) {
        return 0;
    }
    Viewport->Input = Entry->Input;
    Viewport->Actor = Entry->Actor;
    Viewport->SizeX = (INT)Entry->Actor->fViewportResX;
    Viewport->SizeY = (INT)Entry->Actor->fViewportResY;
    return 1;
}
