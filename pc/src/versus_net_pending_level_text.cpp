// versus_net_pending_level_text.cpp -- what the server tells a player who is joining
#include "versus_net_pending_level_text.h"

enum { ENGINE_NET_VERSION = 2110 };
enum { MAX_PATH_TEXT = 256 };

// Why joining failed, as the script is told.
enum ETravelNotice {
    TRAVELNOTICE_Failed = 6,
    TRAVELNOTICE_InvalidCDKey = 11,
    TRAVELNOTICE_ServerFull = 14,
    TRAVELNOTICE_Banned = 17,
    TRAVELNOTICE_NeedPassword = 18,
    TRAVELNOTICE_WrongPassword = 19
};

extern FTravelLauncher *GTravelLauncher;    // 0x10c8bbf4
extern FTravelListener *GTravelListener;    // 0x10c8bbf0

// UNetPendingLevel::NotifyReceivedText
void UNetPendingLevel::NotifyReceivedText(UNetConnection *Connection, const TCHAR *Text)
{
    if (ParseCommand(&Text, L"INVALIDCDKEY")) {
        GTravelNotifyObject->eventTravelError(TRAVELNOTICE_InvalidCDKey);
        return;
    }
    if (GTravelLauncher && GTravelLauncher->ReceivedText(Connection, Text))
        return;
    if (GTravelListener->ReceivedText(*URL.Map, Connection, Text))
        return;

    if (ParseCommand(&Text, L"UPGRADE")) {
        INT RemoteMinVer = 0, RemoteVer;
        Parse(Text, L"MINVER=", RemoteMinVer);
        Parse(Text, L"VER=", RemoteVer);
        if (RemoteMinVer > ENGINE_NET_VERSION)
            Engine->SetProgress(L"", L"", -1.f);
        else
            Engine->SetProgress(L"Connection failed", L"Server's version is outdated", 6.f);
    } else if (ParseCommand(&Text, L"FAILURE")) {
        GTravelNotifyObject->eventTravelError(TRAVELNOTICE_Failed);
        NetDriver->ServerConnection->State = USOCK_Closed;
    } else if (ParseCommand(&Text, L"FULL")) {
        GTravelNotifyObject->eventTravelError(TRAVELNOTICE_ServerFull);
        NetDriver->ServerConnection->State = USOCK_Closed;
    } else if (ParseCommand(&Text, L"FAILCODE")) {
        BYTE Reason;
        if (!appStrcmp(Text, L"BANNED"))
            Reason = TRAVELNOTICE_Banned;
        else if (!appStrcmp(Text, L"NEEDPW"))
            Reason = TRAVELNOTICE_NeedPassword;
        else if (!appStrcmp(Text, L"WRONGPW"))
            Reason = TRAVELNOTICE_WrongPassword;
        else
            Reason = TRAVELNOTICE_Failed;
        GTravelNotifyObject->eventTravelError(Reason);
        NetDriver->ServerConnection->State = USOCK_Closed;
    } else if (ParseCommand(&Text, L"USES")) {
        FPackageInfo &Info = *new (Connection->PackageMap->List) FPackageInfo;
        TCHAR PackageName[64] = L"";
        Parse(Text, L"GUID=", Info.Guid);
        Parse(Text, L"GEN=", Info.RemoteGeneration);
        Parse(Text, L"SIZE=", Info.FileSize);
        Parse(Text, L"FLAGS=", Info.PackageFlags);
        Parse(Text, L"PKG=", PackageName, 64);
        Parse(Text, L"FNAME=", Info.URL);
        ExtractNumberMarker_11960(PackageName);
        UObject *Package = UObject::CreatePackage(0, PackageName);
        Info.Parent = Package;
    } else if (ParseCommand(&Text, L"USERFLAG")) {
        Connection->UserFlags = appAtoi(Text);
    } else if (ParseCommand(&Text, L"CHALLENGE")) {
        Parse(Text, L"VER=", Connection->NegotiatedVer);
        Parse(Text, L"CHALLENGE=", Connection->Challenge);
        FURL PartialURL(URL);
        PartialURL.Host = L"";
        for (INT i = URL.Op.Num() - 1; i >= 0; i--)
            if (URL.Op(i).Left(5) == L"game=")
                URL.Op.Remove(i);
        NetDriver->ServerConnection->Logf(L"NETSPEED %i", Connection->CurrentNetSpeed);
        NetDriver->ServerConnection->Logf(L"LOGIN RESPONSE=%i URL=%s",
                                          Engine->ChallengeResponse(Connection->Challenge),
                                          *PartialURL.String());
        NetDriver->ServerConnection->FlushNet();
    } else if (ParseCommand(&Text, L"WELCOME")) {
        Parse(Text, L"LEVEL=", URL.Map);
        ParseUBOOL(Text, L"LONE=", bLonePlayer);
        Parse(Text, L"CHALLENGE=", Connection->Challenge);
        for (INT i = 0; i < Connection->PackageMap->List.Num(); i++) {
            TCHAR Filename[MAX_PATH_TEXT];
            FPackageInfo &Info = Connection->PackageMap->List(i);
            if (!appFindPackageFile(
                    GetLocalizedPackageName(Cast<UPackage>(Info.Parent)->GetFName()), &Info.Guid,
                    Filename)) {
                appSprintf(Filename, L"%s%s", Info.Parent->GetName(), L".dll");
                if (GFileManager->FileSize(Filename) <= 0)
                    return;
            }
        }
        bSuccess = 1;
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_net_pending_level_text(UNetPendingLevel *Level, UNetConnection *Connection,
                                   const TCHAR *Text)
{
    Level->UNetPendingLevel::NotifyReceivedText(Connection, Text);
}
