// versus_game_engine_level_change.cpp -- UGameEngine::NotifyLevelChange
#include "versus_game_engine_layout.h"

// UGameEngine::NotifyLevelChange: before another level takes over, every viewport forgets what it
// showed and the music stops.
void UGameEngine::NotifyLevelChange()
{
    if (Client && Client->Viewports.Num()) {
        for (INT i = 0; i < Client->Viewports.Num(); i++)
            Client->Viewports(i)->unk_114 = 0;
    }
    if (Audio)
        Audio->Exec(L"StopMusic", *GLog);
}
