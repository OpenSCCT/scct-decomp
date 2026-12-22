// versus_level_received_text_link.cpp -- what ULevel::NotifyReceivedText calls, linked in as context
//
// The bodies follow the retail functions at the addresses given; the marked ones are stand-ins.
// Never a unit of its own.
#include "versus_level_received_text.h"

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

extern "C" __declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Src);

void Escape(void *Pointer);

typedef char *va_list;
#define va_start(List, Last) (List = (va_list)&Last + sizeof(Last))

extern "C" __declspec(dllimport) int __cdecl _vsnwprintf(TCHAR *Buffer, UINT Count,
                                                         const TCHAR *Format, va_list Args);

const TCHAR *appStrfind(const TCHAR *Text, const TCHAR *Find);

// 0x121c0
UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param)
{
    const TCHAR *Start = Stream;
    if (*Stream) {
        while ((Start = appStrfind(Start + 1, Param)) != 0) {
            if (Start > Stream && (Start[-1] == '-' || Start[-1] == '/'))
                return 1;
        }
    }
    return 0;
}

struct FNameEntry {
    INT   Index;
    DWORD Flags;
    BYTE  unk_8[0x4];
    TCHAR Name[1];
};
extern TArray<FNameEntry *> FName_Names;
extern UBOOL GNamesInitialized;
extern TCHAR GCmdLine[];

enum { NAME_Log = 588, NameFlag_Suppressed = 0x1000 };

// 0x118d0
void FOutputDevice::Logf(const TCHAR *Format, ...)
{
    if (!GNamesInitialized || !(FName_Names(NAME_Log)->Flags & NameFlag_Suppressed)) {
        TCHAR *Buffer = (TCHAR *)GMalloc->Malloc(0x10000, L"new");
        va_list Args;
        va_start(Args, Format);
        _vsnwprintf(Buffer, 0x8000, Format, Args);
        Serialize(Buffer, (EName)NAME_Log);
        GMalloc->Free(Buffer);
    }
    if (!ParseParam(GCmdLine, L"NOFLUSH"))
        Flush();
}

extern "C" __declspec(dllimport) UINT __cdecl wcslen(const TCHAR *Text);
void __cdecl appMemcpy(void *Dest, const void *Src, INT Count);

// 0x4750
__declspec(noinline) FString &FString::operator=(const TCHAR *Other)
{
    if ((const void *)Other != Data) {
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

// 0xf8810
UBOOL GuidsEqual(const FGuid &First, const FGuid &Second)
{
    return First.A == Second.A && First.B == Second.B && First.C == Second.C && First.D == Second.D;
}

// 0x40220
template <> void TArray<FPackageInfo>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~FPackageInfo();
    FArray::Remove(Index, Count, sizeof(FPackageInfo));
}

struct AGameInfo_eventPreLogin_Parms {
    FString Options;
    FString Address;
    FString Error;

    ~AGameInfo_eventPreLogin_Parms();
};
__declspec(noinline) AGameInfo_eventPreLogin_Parms::~AGameInfo_eventPreLogin_Parms() {}

// 0xf8750
void AGameInfo::eventPreLogin(const FString &Options, const FString &Address, FString &Error)
{
    AGameInfo_eventPreLogin_Parms Parms;
    Parms.Options = Options;
    Parms.Address = Address;
    Parms.Error = Error;
    ProcessEvent(FindFunctionChecked(NAME_PreLogin), &Parms);
    Error = Parms.Error;
}

// FURL::~FURL, 0xa7d70
__declspec(noinline) FURL::~FURL()
{
}

// FAKEMATCH: stands for retail's constructor at 0x133560, which parses the text.
__declspec(noinline) FURL::FURL(FURL *Base, const TCHAR *TextURL, ETravelType Type)
    : Protocol(L"unreal"), Host(L""), Port(Type), Map(TextURL), Portal(L""), Valid(1)
{
    try {
        if (Base) {
            Protocol = Base->Protocol;
            Host = Base->Host;
        }
    } catch (...) {
        Valid = 0;
    }
}

UBOOL Escaped(INT Position);

// FAKEMATCH: stands for retail's function at 0x10d0b0, which strips the folders from each package's
// address and writes one line for it.
__declspec(noinline) void UNetConnection::SendPackageMap()
{
    for (INT i = 0; i < PackageMap->List.Num(); i++) {
        FString Name = *PackageMap->List(i).URL;
        while (Escaped(Name.Len()))
            Name = *Name + 1;
        Logf(L"USES GUID=%s PKG=%s", *Name, *Name);
    }
}

// FAKEMATCH: the original is ULevel::SpawnPlayActor (0x11ac30), which also asks whether the player
// is a connection or a viewport before it touches either.
APlayerController *ULevel::SpawnPlayActor(UPlayer *Player, ENetRole RemoteRole, const FURL &URL,
                                          FString &Error)
{
    Error = L"";
    TCHAR Options[1024] = L"";
    for (INT i = 0; i < URL.Op.Num(); i++) {
        wcscat(Options, L"?");
        wcscat(Options, *URL.Op(i));
    }
    APlayerController *Actor = GetLevelInfo()->Game->eventLogin(*URL.Portal, Options, Error);
    if (!Actor)
        return 0;
    if (Player->Actor)
        Player->Actor->Player = 0;
    Actor->Player = Player;
    Player->Actor = Actor;
    Actor->eventInitInputSystem();
    Actor->RemoteRole = (BYTE)RemoteRole;
    Actor->Role = ROLE_Authority;
    Actor->ShowFlags = 0x4000;
    Actor->RendMap = 5;
    GetLevelInfo()->Game->eventPostLogin(Actor);
    if (Actor->Pawn)
        Actor->eventTravelPostAccept();
    return Actor;
}
