// versus_game_engine_save_game.cpp -- UGameEngine::SaveGame
#include "versus_game_engine_layout.h"

#define MAX_PATH_TEXT 256

// UGameEngine::SaveGame: writes the level to a numbered file and copies the files of the levels
// that wait on the hub stack next to it. Movers must not take their saved position for a current
// one afterwards.
void UGameEngine::SaveGame(INT Position)
{
    TCHAR Filename[MAX_PATH_TEXT];

    GFileManager->MakeDirectory(*GPlatformInfo->SavePath);
    appSprintf(Filename, L"%s\\Save%i.usa", *GPlatformInfo->SavePath, Position);
    GLevel->GetLevelInfo()->LevelAction = LEVACT_Saving;
    PaintProgress();
    SlowTasks()->BeginSlowTask(L"Saving", 1);
    GLevel->CleanupDestroyed(1);
    if (SavePackage(GLevel->GetOuter(), GLevel, 0, Filename, GLog, 0)) {
        INT i;
        for (i = 0; i < GLevel->GetLevelInfo()->HubStackLevel; i++) {
            TCHAR Src[MAX_PATH_TEXT], Dest[MAX_PATH_TEXT];
            appSprintf(Src, L"%s\\Game%i.usa", *GPlatformInfo->SavePath, i);
            appSprintf(Dest, L"%s\\Save%i%i.usa", *GPlatformInfo->SavePath, Position, i);
            GFileManager->Copy(Src, Dest);
        }
        for (;;) {
            appSprintf(Filename, L"%s\\Save%i%i.usa", *GPlatformInfo->SavePath, Position, i++);
            if (GFileManager->FileSize(Filename) <= 0)
                break;
            GFileManager->Delete(Filename);
        }
    }
    for (INT i = 0; i < GLevel->Actors.Num(); i++) {
        if (Cast<AMover>(GLevel->Actors(i)))
            Cast<AMover>(GLevel->Actors(i))->SavedPos = FVector(-1.f, -1.f, -1.f);
    }
    SlowTasks()->EndSlowTask();
    GLevel->GetLevelInfo()->LevelAction = LEVACT_None;
    GCache.Flush();
}

// Scaffolding for the link, not part of the unit.
void Driver_SaveGame(UGameEngine *Engine) { Engine->UGameEngine::SaveGame(1); }
