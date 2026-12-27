// Work item 0242 (wave 3): Versus RVA 0xf1f20-0xf21c8.
// AController::execGotoState and five script event thunks (LTCG, this in ESI).
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../core/containers.h"
#include "../object/goto_state.h"
#include "../core/qword.h"

class UFunction;

#include "../core/name_table.h"
#include "../object/object.h"
#include "controller.h"
#include "../script/frame.h"
#include "../object/uclass.h"

#pragma pack(push, 4)
#pragma pack(pop)

void debugf(const TCHAR *Fmt, ...);   // 0x118d0

#define P_GET_NAME_OPTX(v, def) FName v = def; Stack.Step(Stack.Object, &v);
#define P_GET_UBOOL_OPTX(v, def) UBOOL v = def; Stack.Step(Stack.Object, &v);
#define P_FINISH Stack.Code++;

#define PROBE_BIT(N) ((QWORD)1 << ((N) - NAME_ProbeFirst))

// RVA 0xf1f20
void AController::execGotoState(FFrame &Stack, void *Result)
{
    FName CurrentStateName = (StateFrame && (UClass *)StateFrame->StateNode != Class) ? StateFrame->StateNode->GetFName() : FName(NAME_None);
    P_GET_NAME_OPTX(S, CurrentStateName);
    P_GET_NAME_OPTX(L, NAME_None);
    P_GET_UBOOL_OPTX(bKeepPrevious, 0);
    P_FINISH;

    INT Result2 = GOTOSTATE_Success;
    if (S != CurrentStateName)
        Result2 = GotoState(S);

    if (Result2 == GOTOSTATE_Success) {
        if (!bKeepPrevious)
            PreviousState = CurrentStateName;
        if (!GotoLabel(L == NAME_None ? FName(NAME_Begin) : L) && L != NAME_None)
            debugf(L"GotoState (%s %s): Label not found", *S, *L);
    } else if (Result2 == GOTOSTATE_NotFound) {
        if (S != NAME_None && S != NAME_Auto)
            debugf(L"GotoState (%s %s): State not found", *S, *L);
    }
}

// UObject::IsProbing
inline UBOOL UObject::IsProbing(FName ProbeName) const
{
    return !StateFrame || (StateFrame->ProbeMask & PROBE_BIT(ProbeName.GetIndex()));
}

#pragma auto_inline(off)
// RVA 0xf2070 (LTCG: this in ESI)
void AController::eventSeeMonster(APawn *A)
{
    if (IsProbing(NAME_SeeMonster)) {
        struct { APawn *A; } Parms;
        Parms.A = A;
        ProcessEvent(FindFunctionChecked(NAME_SeeMonster), &Parms);
    }
}

// RVA 0xf20c0 (LTCG: this in ESI)
void AController::eventSeePlayer(APawn *A)
{
    if (IsProbing(NAME_SeePlayer)) {
        struct { APawn *A; } Parms;
        Parms.A = A;
        ProcessEvent(FindFunctionChecked(NAME_SeePlayer), &Parms);
    }
}

// RVA 0xf2110 (LTCG: this in ESI)
void AController::eventEnemyNotVisible()
{
    if (IsProbing(NAME_EnemyNotVisible))
        ProcessEvent(FindFunctionChecked(NAME_EnemyNotVisible), 0);
}

// RVA 0xf2150 (LTCG: this in ESI)
void AController::eventHearNoise(FLOAT A, AActor *B)
{
    if (IsProbing(NAME_HearNoise)) {
        struct { FLOAT A; AActor *B; } Parms;
        Parms.A = A;
        Parms.B = B;
        ProcessEvent(FindFunctionChecked(NAME_HearNoise), &Parms);
    }
}

// RVA 0xf21a0 (LTCG: this in ESI, A in EAX)
void APlayerController::eventClientSetViewTarget(AActor *A)
{
    struct { AActor *A; } Parms;
    Parms.A = A;
    ProcessEvent(FindFunctionChecked(NAME_ClientSetViewTarget), &Parms);
}

#pragma auto_inline(on)

// ---- Scaffolding for the LTCG link, not part of the unit ----
void Driver_f2070(AController *C, APawn *A) { C->eventSeeMonster(A); }
void Driver_f20c0(AController *C, APawn *A) { C->eventSeePlayer(A); }
void Driver_f2110(AController *C) { C->eventEnemyNotVisible(); }
void Driver_f2150(AController *C, FLOAT A, AActor *B) { C->eventHearNoise(A, B); }
void Driver_f21a0(APlayerController *C, AActor *A) { C->eventClientSetViewTarget(A); }
void Escape(void *);
void Driver_f1f20() { Escape(&FName::Names); GNatives[0] = (Native)&AController::execGotoState; }
