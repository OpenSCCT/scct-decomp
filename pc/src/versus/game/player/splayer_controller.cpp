// splayer_controller.cpp -- the per-frame work of the game's player controller

#include "tick_layout.h"
#include "../../service/travel_globals.h"
#include "../../service/travel_classes.h"
#include "../../math/core_math.h"

#define GLOBAL_ID_SIZE 16

extern INT _lan_mode;
enum { LANMODE_Online = 3 };

// What InfoEventLAN reports, by who is ready. Names invented.
enum { LANINFO_ServerReady = 0, LANINFO_ClientReady = 1, LANINFO_OtherReady = 2 };

class ULANErrorHandler : public UObject {
public:
    void eventInfoEventLAN(BYTE Info);
};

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

#define NUM_CHATS 3     // the size of PCChattingWith

inline FLOAT Dist(const FVector &A, const FVector &B)
{
    return appSqrt((A - B).SizeSquared());
}

struct ASPlayerController_eventHearPC_Parms {
    ASPlayerController *PCToTalkWith;
    UBOOL               bHear;
};

// SBase.SPlayerController.HearPC
inline void ASPlayerController::eventHearPC(ASPlayerController *PCToTalkWith, UBOOL bHear)
{
    ASPlayerController_eventHearPC_Parms Parms;
    Parms.PCToTalkWith = PCToTalkWith;
    Parms.bHear = bHear;
    ProcessEvent(FindFunctionChecked(NAME_HearPC, 0), &Parms, 0);
}

// Whether this player already talks with Other. Name invented; retail only has it inline.
inline UBOOL ASPlayerController::IsChattingWith(ASPlayerController *Other)
{
    for (INT i = 0; i < NUM_CHATS; i++)
        if (PCChattingWith[i] && Other == PCChattingWith[i])
            return 1;
    return 0;
}

// Starts and ends the talks with the players of the other side near this one's pawn, 0x1b11c0.
// Name invented.
void ASPlayerController::UpdatePlayersHeard()
{
    INT i;
    for (i = 0; i < NUM_CHATS; i++) {
        ASPlayerController *Other = PCChattingWith[i];
        if (Other && Other->Pawn && Pawn && Other->SPawnType != SPawnType
                && (Dist(Other->Pawn->Location, Pawn->Location) > fDistToTalkWhenOnGround
                    || !Other->bSpecialsChat)) {
            eventHearPC(Other, 0);
            PCChattingWith[i] = 0;
        }
    }

    for (i = 0; i < XLevel->ActorLists[1].Actors.Num(); i++) {
        ASPlayerController *Other = (ASPlayerController *)XLevel->ActorLists[1].Actors(i);
        if (Other && Other->SPawnType != SPawnType && Other->Pawn && Pawn && Pawn->Health > 0
                && Dist(Other->Pawn->Location, Pawn->Location) < fDistToTalkWhenOnGround
                && Other->bSpecialsChat > 0) {
            if (IsChattingWith(Other))
                continue;
            for (INT j = 0; j < NUM_CHATS; j++)
                if (!PCChattingWith[j]) {
                    PCChattingWith[j] = Other;
                    eventHearPC(Other, 1);
                    break;
                }
        }
    }
}

// Scaffolding for the link, not part of the units.
void Driver_1b0b20(ASPlayerController *Controller, FLOAT DeltaTime, ELevelTick TickType)
{
    Controller->ASPlayerController::Tick(DeltaTime, TickType);
}

void Driver_HearPlayers(ASPlayerController *Controller)
{
    Controller->UpdatePlayersHeard();
}

// Linked beside game/player/splayer_controller.cpp, whose code depends on where these functions
// take their arguments. The events are those of the recorded units in
// script/script_event_thunks.cpp and its siblings, on the classes whose scripts declare them. Never
// a unit.

// The link reads the functions below as context. Other sources record them.

struct APlayerController_eventPunkBusterCheckPlayer_Parms {
    FString _globalId;
};

// Engine.PlayerController.PunkBusterCheckPlayer, 0x1b2750
void ASPlayerController::eventPunkBusterCheckPlayer(const FString &_globalId)
{
    APlayerController_eventPunkBusterCheckPlayer_Parms Parms;
    Parms._globalId = _globalId;
    ProcessEvent(FindFunctionChecked(NAME_PunkBusterCheckPlayer, 0), &Parms, 0);
}

struct ASPlayerController_eventtravelFinished_Parms {
    INT key1;
    INT key2;
};

// SBase.SPlayerController.travelFinished, 0x1b2720
void ASPlayerController::eventtravelFinished(INT key1, INT key2)
{
    ASPlayerController_eventtravelFinished_Parms Parms;
    Parms.key1 = key1;
    Parms.key2 = key2;
    ProcessEvent(FindFunctionChecked(NAME_travelFinished, 0), &Parms, 0);
}

struct ASPlayerController_eventPlayerAreReady_Parms {
    ASPlayerController *Other;
};

// SBase.SPlayerController.PlayerAreReady, 0x1b26f0
void ASPlayerController::eventPlayerAreReady(ASPlayerController *Other)
{
    ASPlayerController_eventPlayerAreReady_Parms Parms;
    Parms.Other = Other;
    ProcessEvent(FindFunctionChecked(NAME_PlayerAreReady, 0), &Parms, 0);
}

struct ULANErrorHandler_eventInfoEventLAN_Parms {
    BYTE Info;
};

// The travel notice event InfoEventLAN, 0xedce0
__declspec(noinline) void ULANErrorHandler::eventInfoEventLAN(BYTE Info)
{
    ULANErrorHandler_eventInfoEventLAN_Parms Parms;
    Parms.Info = Info;
    ProcessEvent(FindFunctionChecked(NAME_InfoEventLAN, 0), &Parms, 0);
}

// SBase.SBasePawn.SendActions, which retail only has inside ASPlayerController::Tick
void ASBasePawn::eventSendActions()
{
    ProcessEvent(FindFunctionChecked(NAME_SendActions, 0), 0, 0);
}

// ASBasePawn::ActionsWereSent, 0x1d67a0
void ASBasePawn::ActionsWereSent()
{
    if (iNbAction > 0) {
        fRepTimeOfLastActionChange = Level->TimeSeconds;
        if (Controller && Controller->RemoteRole != ROLE_AutonomousProxy)
            iNbActionForDistantClient = iNbActionInTable;
        else
            iNbActionForDistantClient = iNbAction;
    }
    iNbActionsSent = iNbActionInTable;
    iNbAction = 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_SPlayerTickLink(ASPlayerController *A, ULANErrorHandler *N, const FString *Text, INT K)
{
    A->eventPunkBusterCheckPlayer(Text[0]);
    A[1].eventPunkBusterCheckPlayer(Text[1]);
    A->eventtravelFinished(K, K + 1);
    A->eventPlayerAreReady(A + 1);
    N->eventInfoEventLAN((BYTE)K);
    A->SBPawn->ActionsWereSent();
}
