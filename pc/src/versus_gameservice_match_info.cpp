// versus_gameservice_match_info.cpp -- UGameServiceSubsystem::RequestServerWithIp
#include "versus_gameservice_travel.h"
#include "versus_lan_settings.h"
#include "versus_ubi_globals.h"

// UGameServiceSubsystem::RequestServerWithIp: asks the host at an address about its match. The
// launcher contacts it as if the player travelled there.
void UGameServiceSubsystem::RequestServerWithIp(const FString &Address, INT Port, INT Viewport)
{
    GServerAddress = Address;
    GServerPort = Port;
    TCHAR URL[0x100];
    appSprintf(URL, L"%s:%i?INFOREQUEST", Address.Num() ? (const TCHAR *)Address.Data : L"", Port);
    GTravelLauncher = new FTravelLauncher((UPlayer *)Viewport, FString(URL), 0, TRAVEL_Absolute,
                                          (UEngine *)unk_3923c0, (UBOOL)this);
}

// Scaffolding for the link, not part of the unit.
void Driver_MatchInfo(UGameServiceSubsystem *Service, const FString &Address, const INT *Values)
{
    Service->UGameServiceSubsystem::RequestServerWithIp(Address, Values[0], Values[1]);
}
