// versus_game_engine_viewport_actors.cpp -- a player for every viewport of the client
#include "versus_game_engine_layout.h"

// Gives every viewport of the client a player in the level. What goes wrong is not reported.
void SpawnViewportActors(UClient *Client, ULevel *Level, const FURL &URL)
{
    for (INT i = 0; i < Client->Viewports.Num(); i++) {
        FString Error;
        UViewport *Viewport = Client->Viewports(i);
        Level->SpawnPlayActor(Viewport, ROLE_SimulatedProxy, URL, Error);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_SpawnActors(UClient *Client, ULevel *Level, const FURL &URL)
{
    SpawnViewportActors(Client, Level, URL);
    SpawnViewportActors(Client, (ULevel *)Level->NetDriver, Level->URL);
}
