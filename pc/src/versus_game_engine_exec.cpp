// versus_game_engine_exec.cpp -- UGameEngine::Exec, the console commands of the game engine
#include "versus_game_engine_exec_layout.h"

#define MAX_CLASS_NAME 256

// UGameEngine::Exec: carries out a console command, or hands it to the level, the game rules and
// the engine. Returns whether anyone knew the command.
UBOOL UGameEngine::Exec(const TCHAR *Cmd, FOutputDevice &Ar)
{
    const TCHAR *Str = Cmd;

    if (ParseCommand(&Str, L"OPEN")) {
        FString Error;
        UBOOL bHasViewport = Client && Client->Viewports.Num();
        if (bHasViewport)
            SetClientTravel(Client->Viewports(0), Str, 0, TRAVEL_Partial);
        else if (!Browse(FURL(&LastURL, Str, TRAVEL_Partial), 0, Error) && Error != L"")
            Ar.Logf(L"Open failed: %s", *Error);
        return 1;
    } else if (ParseCommand(&Str, L"START")) {
        FString Error;
        UBOOL bHasViewport = Client && Client->Viewports.Num();
        if (bHasViewport)
            SetClientTravel(Client->Viewports(0), Str, 0, TRAVEL_Absolute);
        else if (!Browse(FURL(&LastURL, Str, TRAVEL_Absolute), 0, Error) && Error != L"")
            Ar.Logf(L"Start failed: %s", *Error);
        return 1;
    } else if (ParseCommand(&Str, L"SERVERTRAVEL") && GIsServer && !GIsClient) {
        GLevel->GetLevelInfo()->eventServerTravel(Str, 0);
        return 1;
    } else if (GIsServer && !GIsClient && ParseCommand(&Str, L"SAY")) {
        GLevel->GetLevelInfo()->Game->eventBroadcast(0, Str);
        return 1;
    } else if (ParseCommand(&Str, L"DISCONNECT")) {
        FString Error;
        UBOOL bHasViewport = Client && Client->Viewports.Num();
        if (bHasViewport) {
            if (GLevel && GLevel->NetDriver && GLevel->NetDriver->ServerConnection
                && GLevel->NetDriver->ServerConnection->Channels[0]) {
                GLevel->NetDriver->ServerConnection->Channels[0]->Close();
                GLevel->NetDriver->ServerConnection->FlushNet();
            }
            if (GPendingLevel && GPendingLevel->NetDriver
                && GPendingLevel->NetDriver->ServerConnection
                && GPendingLevel->NetDriver->ServerConnection->Channels[0]) {
                GPendingLevel->NetDriver->ServerConnection->Channels[0]->Close();
                GPendingLevel->NetDriver->ServerConnection->FlushNet();
            }
            SetClientTravel(Client->Viewports(0), L"?failed", 0, TRAVEL_Absolute);
        } else if (!Browse(FURL(&LastURL, L"?failed", TRAVEL_Absolute), 0, Error) && Error != L"")
            Ar.Logf(L"Disconnect failed: %s", *Error);
        return 1;
    } else if (ParseCommand(&Str, L"RECONNECT")) {
        FString Error;
        UBOOL bHasViewport = Client && Client->Viewports.Num();
        if (bHasViewport)
            SetClientTravel(Client->Viewports(0), *LastURL.String(), 0, TRAVEL_Absolute);
        else if (!Browse(LastURL, 0, Error) && Error != L"")
            Ar.Logf(L"Reconnect failed: %s", *Error);
        return 1;
    } else if (ParseCommand(&Cmd, L"EXIT") || ParseCommand(&Cmd, L"QUIT")) {
        if (GLevel && GLevel->NetDriver && GLevel->NetDriver->ServerConnection
            && GLevel->NetDriver->ServerConnection->Channels[0]) {
            GLevel->NetDriver->ServerConnection->Channels[0]->Close();
            GLevel->NetDriver->ServerConnection->FlushNet();
        }
        if (GPendingLevel && GPendingLevel->NetDriver && GPendingLevel->NetDriver->ServerConnection
            && GPendingLevel->NetDriver->ServerConnection->Channels[0]) {
            GPendingLevel->NetDriver->ServerConnection->Channels[0]->Close();
            GPendingLevel->NetDriver->ServerConnection->FlushNet();
        }
        Ar.Log(L"Closing by request");
        appRequestExit();
        return 1;
    } else if (ParseCommand(&Str, L"GETCURRENTTICKRATE")) {
        Ar.Logf(L"%f", CurrentTickRate);
        return 1;
    } else if (ParseCommand(&Str, L"GETMAXTICKRATE")) {
        Ar.Logf(L"%f", GetMaxTickRate());
        return 1;
    } else if (ParseCommand(&Str, L"SAVEGAME")) {
        if (appIsDigit(Str[0]))
            SaveGame(appAtoi(Str));
        return 1;
    } else if (ParseCommand(&Cmd, L"SOUND_REBOOT")) {
        if (Audio) {
            UViewport *Viewport = Audio->GetViewport();
            delete Audio;
            InitAudio();
            if (Audio)
                Audio->SetViewport(Viewport);
        }
        return 1;
    } else if (GLevel && GLevel->Exec(Cmd, Ar)) {
        return 1;
    } else if (GLevel && GLevel->GetLevelInfo()->Game
               && GLevel->GetLevelInfo()->Game->ScriptConsoleExec(Cmd, Ar, 0)) {
        return 1;
    } else {
        // A client of a network game may not change the properties of actors.
        UBOOL bForbidden = 0;
        if (GLevel && GLevel->GetLevelInfo()->NetMode == NM_Client) {
            Str = Cmd;
            if (ParseCommand(&Str, L"SET")) {
                TCHAR ClassName[MAX_CLASS_NAME];
                if (ParseToken(Str, ClassName, MAX_CLASS_NAME, 1)) {
                    UClass *Class = FindObject<UClass>(ANY_PACKAGE, ClassName);
                    if (Class && Class->IsChildOf(AActor::StaticClass())
                        && !Class->IsChildOf(AGameInfo::StaticClass()))
                        bForbidden = 1;
                }
            }
        }
        if (!bForbidden && UEngine::Exec(Cmd, Ar))
            return 1;
        else
            return 0;
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_Exec(UGameEngine *Engine, const TCHAR *Cmd, FOutputDevice &Ar)
{
    Engine->UGameEngine::Exec(Cmd, Ar);
}
