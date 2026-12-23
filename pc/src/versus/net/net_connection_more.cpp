// Work item 0337 (wave 3): Versus RVA 0x10ed60. LTCG script event thunk
// (this in ESI, the single parameter in EAX). It runs ProcessEvent on the
// function named by FName index 0x83f93; the event and class names are not
// recovered from the code; the scripts declare the event in PlayerController.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../object/object.h"


class UFunction;

class APlayerController : public UObject {
public:
    __declspec(noinline) void eventRecoveredServerConnection(INT A);
};

// RVA 0x10ed60
void APlayerController::eventRecoveredServerConnection(INT A)
{
    struct { INT A; } Parms;
    Parms.A = A;
    ProcessEvent(FindFunctionChecked(NAME_RecoveredServerConnection), &Parms);
}

// Scaffolding for the LTCG link, not part of the unit.
void Driver_10ed60(APlayerController *O, INT X) { O->eventRecoveredServerConnection(X); }
