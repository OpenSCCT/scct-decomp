// net_pending_level_text.cpp -- what the server tells a player who is joining

#include "net_pending_level_text.h"
#include "../service/travel_globals.h"
#include "../core/localize_globals.h"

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

// The functions of the units at the addresses given, under the names the handler calls them by.
// They give it retail's register conventions. Never a unit of its own.

// The link reads the functions below as context. Other sources record them.

extern "C" __declspec(dllimport) unsigned long __cdecl wcstoul(const TCHAR *Text, TCHAR **End,
                                                               int Base);

extern "C" __declspec(dllimport) TCHAR *__cdecl wcsncpy(TCHAR *Dest, const TCHAR *Src,
                                                        unsigned int Count);

extern "C" __declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);

template <class T> inline T Clamp(T X, T Min, T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

inline TCHAR *appStrncpy(TCHAR *Dest, const TCHAR *Src, INT MaxLen)
{
    wcsncpy(Dest, Src, MaxLen);
    Dest[MaxLen - 1] = 0;
    return Dest;
}

inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src) { return wcscpy(Dest, Src); }
inline INT appStrlen(const TCHAR *Text) { return (INT)wcslen(Text); }

const TCHAR *appStrfind(const TCHAR *Text, const TCHAR *Find);

// 0x12210
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FString &Value)
{
    TCHAR Text[4096] = L"";
    if (Parse(Stream, Match, Text, 4096)) {
        Value = Text;
        return 1;
    }
    return 0;
}

// 0x12370
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, DWORD &Value)
{
    const TCHAR *Found = appStrfind(Stream, Match);
    if (Found) {
        TCHAR *End;
        Value = wcstoul(Found + appStrlen(Match), &End, 10);
        return 1;
    }
    return 0;
}

// 0x12480
UBOOL ParseUBOOL(const TCHAR *Stream, const TCHAR *Match, UBOOL &Value)
{
    TCHAR Text[16];
    if (Parse(Stream, Match, Text, 16)) {
        Value = !appStricmp(Text, L"On") || !appStricmp(Text, L"True") || !appStricmp(Text, GTrue)
                || !appStricmp(Text, L"1");
        return 1;
    }
    return 0;
}

// 0x12520
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FGuid &Guid)
{
    TCHAR Text[256];
    if (!Parse(Stream, Match, Text, 256))
        return 0;
    Guid.A = Guid.B = Guid.C = Guid.D = 0;
    if (wcslen(Text) == 32) {
        TCHAR *End;
        Guid.D = wcstoul(Text + 24, &End, 16);
        Text[24] = 0;
        Guid.C = wcstoul(Text + 16, &End, 16);
        Text[16] = 0;
        Guid.B = wcstoul(Text + 8, &End, 16);
        Text[8] = 0;
        Guid.A = wcstoul(Text, &End, 16);
    }
    return 1;
}

// 0x4af0
FString::FString(INT Count, const TCHAR *Text) : TArray<TCHAR>(Count ? Count + 1 : 0)
{
    if (ArrayNum)
        appStrncpy((TCHAR *)Data, Text, Count + 1);
}

// 0xf7d0
FString FString::Left(INT Count) const
{
    return FString(Clamp(Count, 0, Len()), **this);
}

// 0xc550
template <class T> TArray<T>::TArray(const TArray &Other) : FArray(Other.ArrayNum, sizeof(T))
{
    ArrayNum = 0;
    for (INT i = 0; i < Other.ArrayNum; i++)
        new (*this) T(Other(i));
}

// 0xca9b0
FURL::FURL(const FURL &Other)
    : Protocol(Other.Protocol), Host(Other.Host), Port(Other.Port), Map(Other.Map), Op(Other.Op),
      Portal(Other.Portal), Valid(Other.Valid)
{
}

// 0xa7d70
FURL::~FURL()
{
}

// FAKEMATCH: the original is FString::operator+= (0x4930), which the link expands at some calls of
// FURL::String and calls at the others.
inline void AppendInPlace(FString &Text, const TCHAR *Str)
{
    if (*Str) {
        if (Text.ArrayNum) {
            INT Index = Text.ArrayNum - 1;
            Text.FArray::Add(appStrlen(Str), sizeof(TCHAR));
            appStrcpy((TCHAR *)Text.Data + Index, Str);
        } else {
            Text.FArray::Add(appStrlen(Str) + 1, sizeof(TCHAR));
            appStrcpy((TCHAR *)Text.Data, Str);
        }
    }
}

// 0x134050
FString FURL::String(UBOOL bFullyQualified) const
{
    FString Result;

    if (Protocol != DefaultProtocol || bFullyQualified) {
        Result += *Protocol;
        Result += L":";
        if (Host != DefaultHost)
            Result += L"//";
    }
    if (Host != DefaultHost || Port != DefaultPort) {
        Result += *Host;
        if (Port != DefaultPort) {
            Result += L":";
            Result += *FString::Printf(L"%i", Port);
        }
        Result += L"/";
    }
    if (Map.Num())
        Result += *Map;
    for (INT i = 0; i < Op.Num(); i++) {
        AppendInPlace(Result, L"?");
        AppendInPlace(Result, *Op(i));
    }
    if (Portal.Num()) {
        AppendInPlace(Result, L"#");
        Result += *Portal;
    }
    return Result;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_net_pending_level_link(const TCHAR *Text, FURL *URL, INT *Values, DWORD *Flags,
                                   FGuid *Guid)
{
    Escape((void *)Parse(Text, Text + 1, URL->Map));
    Escape((void *)Parse(Text, Text + 2, *Values));
    Escape((void *)Parse(Text, Text + 3, *Flags));
    Escape((void *)Parse(Text, Text + 4, *Guid));
    Escape((void *)ParseUBOOL(Text, Text + 4, *Flags));
    FURL Local(*URL);
    Escape(&Local);
    FURL Second(Local);
    Escape(&Second);
    Escape(&Local.String());
    Escape(&Second.String(1));
    if (Local.Map.Left(*Values) == Text)
        Local.Op.Remove(Values[1], Values[2]);
}
