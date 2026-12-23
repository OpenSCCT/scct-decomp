// versus_gameservice_keys.cpp -- the game service's CD keys, identities and version
#include "versus_gameservice.h"

extern "C" __declspec(dllimport) char *__cdecl _itoa(int Value, char *Text, int Radix);

#define GAME_VERSION 167

// UGameServiceSubsystem::GetCurrentVersion
FString UGameServiceSubsystem::GetCurrentVersion()
{
    ANSICHAR Version[0x21];
    _itoa(GAME_VERSION, Version, 10);
    return FString(Version);
}

// UGameServiceSubsystem::ActivateCdKey
void UGameServiceSubsystem::ActivateCdKey(FString Value)
{
    Client->ActivateCDKey(Value, 0);
}

// UGameServiceSubsystem::GetCdKeyGlobalId
FString UGameServiceSubsystem::GetCdKeyGlobalId()
{
    return Client->GetGlobalIdText();
}

// UGameServiceSubsystem::AuthorizeServerCdKey
void UGameServiceSubsystem::AuthorizeServerCdKey()
{
    Client->AuthorizeServerCDKey();
}

// UGameServiceSubsystem::GetAuthState
INT UGameServiceSubsystem::GetAuthState(FString AuthIdText)
{
    return Client->GetAuthState(AuthIdText);
}

// UGameServiceSubsystem::GetPlayerGlobalId
BYTE UGameServiceSubsystem::GetPlayerGlobalId(FString PlayerName, void *GlobalId)
{
    return Client->GetPlayerGlobalId(PlayerName, (FGlobalId *)GlobalId);
}

// Scaffolding for the link, not part of the unit.
void Driver_Keys(UGameServiceSubsystem *Service, FString *Texts, void *GlobalId)
{
    Texts[0] = Service->UGameServiceSubsystem::GetCurrentVersion();
    Texts[1] = Service->UGameServiceSubsystem::GetCdKeyGlobalId();
    Service->UGameServiceSubsystem::ActivateCdKey(Texts[2]);
    Service->UGameServiceSubsystem::AuthorizeServerCdKey();
    Service->UGameServiceSubsystem::GetAuthState(Texts[3]);
    Service->UGameServiceSubsystem::GetPlayerGlobalId(Texts[4], GlobalId);
}
