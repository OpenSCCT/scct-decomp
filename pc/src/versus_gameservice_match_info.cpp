// versus_gameservice_match_info.cpp -- UGameServiceSubsystem::RequestMatchInfo
#include "versus_gameservice_travel.h"

extern INT     GServerPort;         // 0x10cbca54
extern FString GServerAddress;      // 0x10cbca5c

// UGameServiceSubsystem::RequestMatchInfo: asks the host at an address about its match. The
// launcher contacts it as if the player travelled there.
void UGameServiceSubsystem::RequestMatchInfo(const FString &Address, INT Port, INT Viewport)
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
    Service->UGameServiceSubsystem::RequestMatchInfo(Address, Values[0], Values[1]);
}
