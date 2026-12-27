// level_received_text.cpp -- how a level answers the control lines of its connections

#include "level_received_text.h"
#include "../core/array_destroy.h"
#include "../core/memory_allocator.h"

const TCHAR *GetLocalizedPackageName(FName Name);

enum { MIN_NET_VERSION = 2000, NET_VERSION = 2110 };    // names invented

// ULevel::WelcomePlayer. Its own unit is recorded from level/level_welcome_player.cpp.
void ULevel::WelcomePlayer(UNetConnection *Connection, const TCHAR *Optional)
{
    Connection->PackageMap->Copy(*Connection->Driver->MasterMap);
    Connection->SendPackageMap();
    if (*Optional)
        Connection->Logf(L"WELCOME LEVEL=%s LONE=%i %s",
                         GetLocalizedPackageName(GetOuter()->GetFName()),
                         ((ALevelInfo *)Actors(0))->bLonePlayer, Optional);
    else
        Connection->Logf(L"WELCOME LEVEL=%s LONE=%i",
                         GetLocalizedPackageName(GetOuter()->GetFName()),
                         ((ALevelInfo *)Actors(0))->bLonePlayer);
    Connection->FlushNet();
}

// ULevel::NotifyReceivedText
void ULevel::NotifyReceivedText(UNetConnection *Connection, const TCHAR *Text)
{
    if (ParseCommand(&Text, L"INVALIDCDKEY")) {
        ULANErrorHandler *Notify = GTravelNotifyObject;
        Notify->eventTravelError(TRAVELNOTICE_InvalidCDKey);
        return;
    }
    if (GTravelLauncher && GTravelLauncher->ReceivedText(Connection, Text))
        return;
    if (GTravelListener->ReceivedText(*URL.Map, Connection, Text))
        return;
    if (ParseCommand(&Text, L"USERFLAG")) {
        Connection->UserFlags = appAtoi(Text);
    } else if (NetDriver->ServerConnection) {
        if (ParseCommand(&Text, L"FAILURE"))
            Engine->SetClientTravel(Engine->Client->Viewports(0), L"?failed", 0, TRAVEL_Absolute);
    } else if (ParseCommand(&Text, L"HELLO")) {
        INT RemoteMinVer = 219, RemoteVer = 219;
        INT Reason = 1;
        Parse(Text, L"MINVER=", RemoteMinVer);
        Parse(Text, L"VER=", RemoteVer);
        Parse(Text, L"REASON=", Reason);
        if (RemoteVer < MIN_NET_VERSION || RemoteMinVer > NET_VERSION) {
            Connection->Logf(L"UPGRADE MINVER=%i VER=%i", MIN_NET_VERSION, NET_VERSION);
            Connection->FlushNet();
            Connection->State = USOCK_Closed;
            return;
        }
        Connection->NegotiatedVer = Min<INT>(RemoteVer, NET_VERSION);
        Connection->ClosedReason = Reason;
        INT Stats = GetLevelInfo()->Game->bEnableStatLogging;
        Connection->Challenge = appCycles();
        Connection->Logf(L"CHALLENGE VER=%i CHALLENGE=%i STATS=%i", Connection->NegotiatedVer,
                         Connection->Challenge, Stats);
        Connection->FlushNet();
    } else if (ParseCommand(&Text, L"NETSPEED")) {
        INT Rate = appAtoi(Text);
        if (Rate >= 500)
            Connection->CurrentNetSpeed = Clamp<INT>(Rate, 500, NetDriver->MaxClientRate);
    } else if (ParseCommand(&Text, L"HAVE")) {
        FGuid Guid(0, 0, 0, 0);
        Parse(Text, L"GUID=", Guid);
        for (TArrayIterator<FPackageInfo> It(Connection->PackageMap->List); It; ++It)
            if (GuidsEqual(It->Guid, Guid))
                Parse(Text, L"GEN=", It->RemoteGeneration);
    } else if (ParseCommand(&Text, L"SKIP")) {
        FGuid Guid(0, 0, 0, 0);
        Parse(Text, L"GUID=", Guid);
        if (Connection->PackageMap) {
            for (INT i = 0; i < Connection->PackageMap->List.Num(); i++) {
                if (GuidsEqual(Connection->PackageMap->List(i).Guid, Guid)) {
                    Connection->PackageMap->List.Remove(i);
                    break;
                }
            }
        }
    } else if (ParseCommand(&Text, L"LOGIN")) {
        INT Response = 0;
        if (!Parse(Text, L"RESPONSE=", Response)
            || Engine->ChallengeResponse(Connection->Challenge) != Response) {
            Connection->Logf(L"FAILURE CHALLENGE");
            Connection->FlushNet();
            Connection->State = USOCK_Closed;
            return;
        }
        if (!Connection->bJoined) {
            INT MaxClients = GConnectionAsServerOnly ? 4 : 3;
            if (NetDriver->LanClients != MaxClients) {
                if (_lan_mode == 1) {
                    NetDriver->LanClients++;
                    Connection->unk_eec = 1;
                }
            } else {
                for (INT i = 0; i < NetDriver->ClientConnections.Num(); i++) {
                    FString Host;
                    if (NetDriver->ClientConnections(i))
                        Host = NetDriver->ClientConnections(i)->URL.Host;
                    else
                        Host = "NULL";
                }
                Connection->Logf(L"FAILURE FULL");
                Connection->FlushNet();
                Connection->State = USOCK_Closed;
                return;
            }
        }
        TCHAR Request[1024] = L"";
        Parse(Text, L"URL=", Request, 1024);
        Connection->RequestURL = Request;
        const TCHAR *Options;
        for (Options = Request; *Options && *Options != '?'; Options++)
            ;
        FString Error;
        GetLevelInfo()->Game->eventPreLogin(Options, Connection->LowLevelGetRemoteAddress(), Error);
        if (Error.Len()) {
            Connection->Logf(L"FAILCODE %s", *Error);
            Connection->FlushNet();
            Connection->State = USOCK_Closed;
            return;
        }
        WelcomePlayer(Connection);
    } else if (ParseCommand(&Text, L"JOIN") && !Connection->Actor) {
        Connection->bJoined = 1;
        Connection->PackageMap->Copy(*Connection->Driver->MasterMap);
        FString Error;
        if (!SpawnPlayActor(Connection, ROLE_AutonomousProxy,
                            FURL(0, *Connection->RequestURL, TRAVEL_Absolute), Error)) {
            Connection->Logf(L"FAILURE %s", *Error);
            Connection->FlushNet();
            Connection->State = USOCK_Closed;
        }
    } else if (ParseCommand(&Text, L"CRITOBJCNT")) {
        INT Count = appAtoi(Text);
        Connection->GameStates = 0;
        Connection->CriticalObjects = Count;
    } else if (ParseCommand(&Text, L"GAMESTATE")) {
        TCHAR StateName[33];
        wcsncpy(StateName, Text, 33);
        Connection->GameStates++;
    }
}

// Scaffolding for the link, not part of the units.
inline void *operator new(UINT, void *Mem) { return Mem; }
void Escape(void *Pointer);
ULevel::ULevel() : URL(0, L"", TRAVEL_Absolute) {}
void Driver_level_received_text(void *Mem)
{
    Escape(new (Mem) ULevel);
}

// The body follows the retail function. Never a unit of its own.

// The link reads the functions below as context. Other sources record them.

extern "C" __declspec(dllimport) UINT __cdecl wcslen(const TCHAR *Text);
void __cdecl appMemcpy(void *Dest, const void *Src, INT Count);

// FString::operator=
__declspec(noinline) FString &FString::operator=(const TCHAR *Other)
{
    if ((const void *)Other != (const TCHAR *)Data) {
        if (*Other == 0) {
            if (Data) {
                ArrayNum = 0;
                ArrayMax = 0;
                GMalloc->Free(Data);
                Data = 0;
            }
        } else {
            if (Data == 0) {
                ArrayMax = ArrayNum = (INT)wcslen(Other) + 1;
                Data = GMalloc->Malloc(ArrayMax * sizeof(TCHAR), L"FString::=");
            } else {
                ArrayMax = ArrayNum = (INT)wcslen(Other) + 1;
                Data = GMalloc->Realloc(Data, ArrayMax * sizeof(TCHAR), L"FArray");
            }
            appMemcpy(Data, Other, ArrayNum * sizeof(TCHAR));
        }
    }
    return *this;
}
