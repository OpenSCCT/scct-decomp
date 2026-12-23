// versus_gameservice_text.cpp -- names and messages of the ubi.com client that the menus show
#include "versus_gameservice.h"

// FUbiClient::GetLobbyName
FString FUbiClient::GetLobbyName(INT Index)
{
    return FString((*Lobbies)(Index).Name);
}

// FUbiClient::GetUbiMOTD: every line break becomes a bar.
FString FUbiClient::GetUbiMOTD()
{
    INT Length = wcslen(UbiMOTD);
    for (INT i = 0; i < Length; i++) {
        if (i < Length - 1
            && ((UbiMOTD[i] == '\n' && UbiMOTD[i + 1] == '\r') || (UbiMOTD[i] == '\r' && UbiMOTD[i + 1] == '\n'))) {
            UbiMOTD[i] = '|';
            memmove(&UbiMOTD[i + 1], &UbiMOTD[i + 2], (Length - i - 1) * sizeof(TCHAR));
        } else if (UbiMOTD[i] == '\n' || UbiMOTD[i] == '\r') {
            UbiMOTD[i] = '|';
        }
    }
    return FString(UbiMOTD);
}

// FUbiClient::GetGameMOTD: every line break becomes a bar.
FString FUbiClient::GetGameMOTD()
{
    INT Length = wcslen(GameMOTD);
    for (INT i = 0; i < Length; i++) {
        if (i < Length - 1
            && ((GameMOTD[i] == '\n' && GameMOTD[i + 1] == '\r') || (GameMOTD[i] == '\r' && GameMOTD[i + 1] == '\n'))) {
            GameMOTD[i] = '|';
            memmove(&GameMOTD[i + 1], &GameMOTD[i + 2], (Length - i - 1) * sizeof(TCHAR));
        } else if (GameMOTD[i] == '\n' || GameMOTD[i] == '\r') {
            GameMOTD[i] = '|';
        }
    }
    return FString(GameMOTD);
}

// UGameServiceSubsystem::GetLobbyName
FString UGameServiceSubsystem::GetLobbyName(INT Index)
{
    return Client->GetLobbyName(Index);
}

// UGameServiceSubsystem::MatchQueryGetMapPublicName
FString UGameServiceSubsystem::MatchQueryGetMapPublicName(INT Index, INT Unused)
{
    return FString(Matches(Index).MapPublicName);
}

// UGameServiceSubsystem::GetUbiMOTD
FString UGameServiceSubsystem::GetUbiMOTD()
{
    return Client->GetUbiMOTD();
}

// UGameServiceSubsystem::GetGameMOTD
FString UGameServiceSubsystem::GetGameMOTD()
{
    return Client->GetGameMOTD();
}

// Scaffolding for the link, not part of the unit.
void Driver_Text(UGameServiceSubsystem *Service, FString *Result, INT Index)
{
    *Result = Service->UGameServiceSubsystem::GetLobbyName(Index);
    *Result = Service->UGameServiceSubsystem::MatchQueryGetMapPublicName(Index, 0);
    *Result = Service->UGameServiceSubsystem::GetUbiMOTD();
    *Result = Service->UGameServiceSubsystem::GetGameMOTD();
}
