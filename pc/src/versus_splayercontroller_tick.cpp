// versus_splayercontroller_tick.cpp -- the per-frame work of the game's player controller
#include "versus_splayercontroller_tick_layout.h"

#define GLOBAL_ID_SIZE 16

extern INT _lan_mode;
enum { LANMODE_Online = 3 };

// What InfoEventLAN reports, by who is ready. Names invented.
enum { LANINFO_ServerReady = 0, LANINFO_ClientReady = 1, LANINFO_OtherReady = 2 };

class UTravelNotify : public UObject {
public:
    void eventInfoEventLAN(BYTE Info);
};
extern UTravelNotify *GTravelNotifyObject;
extern INT GTravelKey1;
extern INT GTravelKey2;

// The host's side of travelling, as in versus_travel.h
class FTravelListener {
public:
    INT  unk_0;
    INT  unk_4;
    bool bLetIn;
};
extern FTravelListener *GTravelListener;    // 0x10c8bbf0

struct FGlobalFlags {
    BYTE  unk_0[0x58];
    DWORD bUnk0 : 1;
    DWORD bUnk1 : 1;
    DWORD bRefuse : 1;                      // name invented
};
struct FGlobalContext {
    BYTE          unk_0[0x184];
    FGlobalFlags *Flags;                    // name invented

    FGlobalFlags *GetFlags() { return Flags; }
};
extern FGlobalContext *GGlobalContext;

// ASPlayerController::Tick, 0x1b0b20: APlayerController::Tick with the game's own additions and
// without the physics.
UBOOL ASPlayerController::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    bTicked = GetLevel()->Ticked;
    TimeSinceLastFogChange += DeltaTime;

    if (Role == ROLE_Authority) {
        // The sign that shows a player typing goes away a fifth of a second after the last key.
        if (PlayerReplicationInfo
                && PlayerReplicationInfo->ChattingTime + 0.2 < Level->TimeSeconds)
            PlayerReplicationInfo->IsChatting = 0;

        if (SBPawn && SBPawn->bLyingOnGround)
            UpdatePlayersHeard();

        if (!m_bPBPlayerChecked && Level->NetMode != NM_Standalone
                && _lan_mode == LANMODE_Online) {
            UNetConnection *Connection = Cast<UNetConnection>(Player);
            UGameServiceSubsystem *Service = GetLevel()->Engine->GameService;
            if (Connection && Connection->URL.Valid && Service && PlayerReplicationInfo) {
                FString Name = PlayerReplicationInfo->PlayerName;
                BYTE GlobalId[32];      // the game service fills half of it
                if (Service->GetPlayerGlobalId(Name, GlobalId)) {
                    m_szGlobalID = FormatBytes(GlobalId, GLOBAL_ID_SIZE);
                    eventPunkBusterCheckPlayer(m_szGlobalID);
                    m_bPBPlayerChecked = 1;
                }
            }
        }
    }

    GetViewTarget();
    if (RemoteRole == ROLE_AutonomousProxy && !IsLocalPlayerController()) {
        ProcessState(DeltaTime);
        UpdateTimers(DeltaTime);
    } else if (Role >= ROLE_SimulatedProxy) {
        if (Player) {
            if (!PlayerInput)
                eventInitInputSystem();
            if (PlayerInput) {
                if (GameReplicationInfo && PlayerReplicationInfo && !PlayerReady) {
                    PlayerReady = 1;
                    if (bIAmClient) {
                        PlayerReplicationInfo->bIAmClient = 1;
                        GTravelNotifyObject->eventInfoEventLAN(LANINFO_ClientReady);
                        eventtravelFinished(GTravelKey1, GTravelKey2);
                    } else if (PlayerReplicationInfo->bIAmServer) {
                        GTravelNotifyObject->eventInfoEventLAN(LANINFO_ServerReady);
                        if (!GGlobalContext->GetFlags()->bRefuse)
                            GTravelListener->bLetIn = true;
                    } else {
                        GTravelNotifyObject->eventInfoEventLAN(LANINFO_OtherReady);
                    }
                    eventPlayerAreReady(this);
                }
                Player->ReadInput(DeltaTime);
                eventPlayerTick(DeltaTime);
                Player->ReadInput(-1.f);
            }
        }
        ProcessState(DeltaTime);
        UpdateTimers(DeltaTime);
        if (bDeleteMe)
            return 1;
    }

    if (Role == ROLE_Authority && TickType == LEVELTICK_All) {
        if (SightCounter < 0.f)
            SightCounter += 0.2f;
        SightCounter -= DeltaTime;
        if (Pawn && !Pawn->bHidden)
            ShowSelf();
    }

    if (SBPawn) {
        if (SBPawn->Role == ROLE_AutonomousProxy)
            SBPawn->eventSendActions();
        else if (SBPawn->Role == ROLE_Authority)
            SBPawn->ActionsWereSent();
    }
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Driver_1b0b20(ASPlayerController *Controller, FLOAT DeltaTime, ELevelTick TickType)
{
    Controller->ASPlayerController::Tick(DeltaTime, TickType);
}
