// sbase_pawn_replication_link.cpp -- the functions ASBasePawn::GetOptimizedRepList calls,
// as link context: their bodies give the caller its register conventions
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "sbase_pawn_moves.h"

// Six 9-bit action values and a 3-bit value in two words. The structure and member names are
// invented; the widths come from the masks.
struct FCompressedActions {
    DWORD ActionA : 9;
    DWORD ActionB : 9;
    DWORD ActionC : 9;
    DWORD Extra : 3;
    DWORD ActionD : 9;
    DWORD ActionE : 9;
    DWORD ActionF : 9;
};

// ASBasePawn::CompressActions
__declspec(noinline) void ASBasePawn::CompressActions(INT &Low, INT &High, INT ActionA,
                                                      INT ActionB, INT ActionC, INT ActionD,
                                                      INT ActionE, INT ActionF, BYTE Extra)
{
    FCompressedActions Packed;

    Packed.ActionA = ActionA;
    Packed.ActionB = ActionB;
    Packed.ActionC = ActionC;
    Packed.ActionD = ActionD;
    Packed.ActionE = ActionE;
    Packed.ActionF = ActionF;
    Packed.Extra = Extra;
    Low = ((INT *)&Packed)[0];
    High = ((INT *)&Packed)[1];
}

struct ASPlayerController_eventSendPawnActions_Parms {
    ASBasePawn *WhichPawn;
    INT Val0;
    INT Val1;
    FLOAT fRepTimeOfLastActionChange;
    BYTE ZoneConfigForClient;
    AActor *Target;
    AActor *AttackedBy;
    INT iSpecialYaw;
};

// ASPlayerController::eventSendPawnActions
__declspec(noinline) void ASPlayerController::eventSendPawnActions(
    ASBasePawn *WhichPawn, INT Val0, INT Val1, FLOAT fRepTimeOfLastActionChange,
    BYTE ZoneConfigForClient, AActor *Target, AActor *AttackedBy, INT iSpecialYaw)
{
    ASPlayerController_eventSendPawnActions_Parms Parms;
    Parms.WhichPawn = WhichPawn;
    Parms.Val0 = Val0;
    Parms.Val1 = Val1;
    Parms.fRepTimeOfLastActionChange = fRepTimeOfLastActionChange;
    Parms.ZoneConfigForClient = ZoneConfigForClient;
    Parms.Target = Target;
    Parms.AttackedBy = AttackedBy;
    Parms.iSpecialYaw = iSpecialYaw;
    ProcessEvent(FindFunctionChecked(NAME_SendPawnActions, 0), &Parms, 0);
}

struct ASPlayerController_eventSendPawnPosition_Parms {
    ASBasePawn *WhichPawn;
    FCompressedPosition CompPosition;
};

// ASPlayerController::eventSendPawnPosition
__declspec(noinline) void ASPlayerController::eventSendPawnPosition(
    ASBasePawn *WhichPawn, FCompressedPosition CompPosition)
{
    ASPlayerController_eventSendPawnPosition_Parms Parms;
    Parms.WhichPawn = WhichPawn;
    Parms.CompPosition = CompPosition;
    ProcessEvent(FindFunctionChecked(NAME_SendPawnPosition, 0), &Parms, 0);
}

struct ASPlayerController_eventSendPawnPositionAndActions_Parms {
    ASBasePawn *WhichPawn;
    FCompressedPosition CompPosition;
    INT Val0;
    INT Val1;
    FLOAT fRepTimeOfLastActionChange;
    BYTE ZoneConfigForClient;
    AActor *Target;
    AActor *AttackedBy;
    INT iSpecialYaw;
};

// ASPlayerController::eventSendPawnPositionAndActions
__declspec(noinline) void ASPlayerController::eventSendPawnPositionAndActions(
    ASBasePawn *WhichPawn, FCompressedPosition CompPosition, INT Val0, INT Val1,
    FLOAT fRepTimeOfLastActionChange, BYTE ZoneConfigForClient, AActor *Target,
    AActor *AttackedBy, INT iSpecialYaw)
{
    ASPlayerController_eventSendPawnPositionAndActions_Parms Parms;
    Parms.WhichPawn = WhichPawn;
    Parms.CompPosition = CompPosition;
    Parms.Val0 = Val0;
    Parms.Val1 = Val1;
    Parms.fRepTimeOfLastActionChange = fRepTimeOfLastActionChange;
    Parms.ZoneConfigForClient = ZoneConfigForClient;
    Parms.Target = Target;
    Parms.AttackedBy = AttackedBy;
    Parms.iSpecialYaw = iSpecialYaw;
    ProcessEvent(FindFunctionChecked(NAME_SendPawnPositionAndActions, 0), &Parms, 0);
}

struct ASPlayerController_eventReliableSendPawnPositionAndActions_Parms {
    ASBasePawn *WhichPawn;
    FCompressedPosition CompPosition;
    INT Val0;
    INT Val1;
    FLOAT fRepTimeOfLastActionChange;
    BYTE ZoneConfigForClient;
    AActor *Target;
    AActor *AttackedBy;
    INT iSpecialYaw;
};

// ASPlayerController::eventReliableSendPawnPositionAndActions
__declspec(noinline) void ASPlayerController::eventReliableSendPawnPositionAndActions(
    ASBasePawn *WhichPawn, FCompressedPosition CompPosition, INT Val0, INT Val1,
    FLOAT fRepTimeOfLastActionChange, BYTE ZoneConfigForClient, AActor *Target,
    AActor *AttackedBy, INT iSpecialYaw)
{
    ASPlayerController_eventReliableSendPawnPositionAndActions_Parms Parms;
    Parms.WhichPawn = WhichPawn;
    Parms.CompPosition = CompPosition;
    Parms.Val0 = Val0;
    Parms.Val1 = Val1;
    Parms.fRepTimeOfLastActionChange = fRepTimeOfLastActionChange;
    Parms.ZoneConfigForClient = ZoneConfigForClient;
    Parms.Target = Target;
    Parms.AttackedBy = AttackedBy;
    Parms.iSpecialYaw = iSpecialYaw;
    ProcessEvent(FindFunctionChecked(NAME_ReliableSendPawnPositionAndActions, 0), &Parms, 0);
}
