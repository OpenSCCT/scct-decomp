// travel_launcher_constructor.cpp -- asking a host to let a player travel to it
#include "travel_launch.h"
#include "../object/stock_class_objects.h"

extern "C" __declspec(dllimport) int __cdecl wcscmp(const TCHAR *A, const TCHAR *B);

inline INT appStrcmp(const TCHAR *A, const TCHAR *B) { return wcscmp(A, B); }

// The class record's constructor function lies past the members the shared header has.
struct FClassConstructorView {
    BYTE unk_0[0x104];
    void (__cdecl *ClassConstructor)(void *);
};

template <class T> inline T *ConstructObject(UClass *Class, UObject *Outer,
                                             FName Name = NAME_None, DWORD Flags = 0)
{
    T *Result = (T *)StaticAllocateObject(Class, Outer, Name, Flags, 0, GError, 0, 0);
    if (Result)
        ((FClassConstructorView *)Class)->ClassConstructor(Result);
    return Result;
}

// FTravelLauncher::FTravelLauncher: connects to the host of the URL and asks it to let the player
// in. A URL without a host needs no asking.
FTravelLauncher::FTravelLauncher(UPlayer *InPlayer, FString InURL, UBOOL bInItems,
                                 ETravelType InTravelType, UEngine *InEngine,
                                 UGameServiceSubsystem *InGameService)
    : bOwnNetDriver(false), unk_2d(false)
{
    Player = InPlayer;
    URL = InURL;
    bItems = bInItems;
    TravelType = InTravelType;
    Engine = InEngine;
    Actor = InPlayer->Actor;
    GameService = InGameService;
    Connection = 0;
    bMasterDriver = false;
    NetDriver = 0;
    Level = 0;

    FURL Target(&((UGameEngine *)InEngine)->LastURL, *InURL, InTravelType);
    FString AuthID = Target.GetOption(L"AUTHID=", L"");
    if (appStrcmp(*Target.Host, L"") == 0) {
        Launch(0, 0);
        bAnswered = true;
        return;
    }

    UGameEngine *Game = GEngine;
    NetDriver = Actor->XLevel->NetDriver ? Actor->XLevel->NetDriver : NetDriver;
    if (NetDriver) {
        Level = Actor->XLevel;
    } else if (Game) {
        NetDriver = Game->GLevel ? Game->GLevel->NetDriver : 0;
        if (!NetDriver && Game->GameService && Game->GameService->Client) {
            NetDriver = Game->GameService->Client->AddressDriver;
            if (NetDriver)
                bMasterDriver = true;
        }
    }
    if (NetDriver)
        NetDriver->Notify = this;

    if (!NetDriver) {
        bOwnNetDriver = true;
        unk_2d = true;
        UClass *Class = StaticLoadClass(&UNetDriver_PrivateStaticClass, 0, NAME_IpDrv,
                                        NAME_None, NAME_TcpNetDriver, 0, 1, 0);
        NetDriver = ConstructObject<UNetDriver>(Class, UObject::GObjTransientPkg);
        FString Error;
        if (!NetDriver->InitConnect(this, Target, Error)) {
            bOwnNetDriver = false;
            unk_2d = false;
            delete NetDriver;
            NetDriver = 0;
        }
    } else {
        bOwnNetDriver = false;
    }

    if (NetDriver) {
        if (!NetDriver->ServerConnection) {
            unk_2d = true;
            FString Error;
            if (!NetDriver->InitConnect(!bOwnNetDriver ? NetDriver->Notify : this, Target, Error))
                unk_2d = false;
        } else {
            if (NetDriver->ServerConnection->URL.Host != Target.Host) {
                sockaddr_in Addr;
                Addr.sin_addr.S_un.S_un_b.s_b1 = 0;
                Addr.sin_addr.S_un.S_un_b.s_b2 = 0;
                Addr.sin_addr.S_un.S_un_b.s_b3 = 0;
                Addr.sin_addr.S_un.S_un_b.s_b4 = 0;
                Addr.sin_family = AF_INET;
                Addr.sin_port = htons(Target.Port);
                if (((UTcpNetDriver *)NetDriver)->SpareSocket == -1)
                    Connection = new (UObject::GObjTransientPkg) UTcpipConnection(
                        ((UTcpNetDriver *)NetDriver)->Socket, NetDriver, Addr, USOCK_Pending, 1,
                        Target);
                else
                    Connection = new (UObject::GObjTransientPkg) UTcpipConnection(
                        GSpareSockets[((UTcpNetDriver *)NetDriver)->SpareSocket], NetDriver, Addr,
                        USOCK_Pending, 1, Target);
                ((UTcpipConnection *)Connection)->CreateChannel(CHTYPE_Control, 1, -1);
            }
            unk_2d = false;
        }

        if (Connection || NetDriver->ServerConnection) {
            UNetConnection *Conn = Connection;
            if (!Conn)
                Conn = NetDriver->ServerConnection;
            if (Target.HasOption(L"IdentifiedTravel"))
                Conn->Logf(L"%s %s %s %s", L"TRAVELLAUNCHER", L"REQUEST", L"ASKED", AuthID);
            else if (Target.HasOption(L"INFOREQUEST"))
                Conn->Logf(L"%s %s", L"TRAVELLAUNCHER", L"INFOREQUEST");
            else {
                FString Name = Target.GetOption(L"Name=", L"");
                Conn->Logf(L"%s %s %s %s", L"TRAVELLAUNCHER", L"REQUEST", *Name, AuthID);
            }
            Conn->FlushNet();
        }
    }
    StartTime = appSeconds();
    bAnswered = false;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_travel_launcher_constructor(UPlayer **Players, const TCHAR *Text, UEngine *Engine)
{
    Escape(new FTravelLauncher(Players[0], FString(Text), 0, TRAVEL_Absolute, Engine,
                               ((UGameEngine *)Engine)->GameService));
    Escape(new FTravelLauncher(Players[1], FString(Text + 1), 1, TRAVEL_Absolute, Engine, 0));
    Escape(&GMalloc);
}
