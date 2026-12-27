// w4_item_0039.cpp -- Versus RVA 0x12a6a0-0x12aa2c (6 functions)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../core/archive.h"
#include "../core/output_device.h"
#include "../render/render_globals.h"
#include "../math/core_math.h"
#include "../lib/crt/kept_text.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/qword.h"
#include "../actor/placed_actors.h"
#include "../actor/controller.h"
#include "../script/frame.h"


struct FGuid;
class UFunction;

#pragma pack(push, 4)

// UObject::IsProbing
inline UBOOL UObject::IsProbing(FName ProbeName) const
{
    return (ProbeName.GetIndex() < NAME_ProbeFirst ||
            ProbeName.GetIndex() >= NAME_ProbeEnd ||
            !StateFrame ||
            (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.GetIndex() - NAME_ProbeFirst))));
}
#pragma pack(pop)

#define P_GET_BYTE(Var)  BYTE Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_FLOAT(Var) FLOAT Var = 0.0f; Stack.Step(Stack.Object, &Var)
#define P_GET_STR(Var)   FString Var; Stack.Step(Stack.Object, &Var)
#define P_FINISH         Stack.Code++

extern INT         GSetPhysicsArg;    // retail global at 0x10ccacbc

// RVA 0x12a6a0: ASLogManager::execLogEvent
void ASLogManager::execLogEvent(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Event);
    P_FINISH;

    if (bLogEnabled && iEventPnt) {
        FString Line = Event + GLineTerminator;
        ANSICHAR Temp[1024];
        INT i;
        for (i = 0; i < Line.Len(); i++) {
            TCHAR Ch = (*Line)[i];
            Temp[i] = (ANSICHAR)(Ch < 0x100 ? Ch : 0x7f);
        }
        Temp[i] = 0;
        iEventPnt->Serialize(Temp, i);
    }
}

// RVA 0x12a7c0: ASLogManager::execGetAverageFPS
void ASLogManager::execGetAverageFPS(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    *(FLOAT *)Result = (GAverageFrameTime != 0.0f) ? (1.0f / GAverageFrameTime) : 0.0f;
}

// RVA 0x12a810: Unnamed event wrapper (FName 0xf25; owning AActor subclass not recovered)
struct Event_f25_Parms {
    AActor *A;
    INT     B;
    USound *C;
    FVector V1;
    FVector V2;
    INT     D;
    INT     E;
};

void APlayerController::eventClientHearSound(AActor *A, INT B, USound *C, FVector V1, FVector V2, UBOOL D, INT E)
{
    Event_f25_Parms Parms;
    Parms.A = A;
    Parms.B = B;
    Parms.C = C;
    Parms.V1 = V1;
    Parms.V2 = V2;
    Parms.D = D;
    Parms.E = E;
    ProcessEvent(FindFunctionChecked(NAME_ClientHearSound), &Parms);
}

// RVA 0x12a890: Unnamed event wrapper (probe FName 0x15e; owning AActor subclass not recovered)
struct Event_15e_Parms {
    AActor *A;
    INT B;
    USound *C;
    FVector V1;
    FVector V2;
    UBOOL D;
};

void AController::eventAIHearSound(AActor *A, INT B, USound *C, FVector V1, FVector V2, UBOOL D)
{
    Event_15e_Parms Parms;
    if (IsProbing(NAME_AIHearSound)) {
        Parms.A = A;
        Parms.B = B;
        Parms.C = C;
        Parms.V1 = V1;
        Parms.V2 = V2;
        Parms.D = D;
        ProcessEvent(FindFunctionChecked(NAME_AIHearSound), &Parms);
    }
}

// RVA 0x12a920: AActor::execSetPhysics
void AActor::execSetPhysics(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE(NewPhysics);
    P_FINISH;

    setPhysics(NewPhysics, 0, GMath_UnitZ);
}

// RVA 0x12a970: AActor::execAutonomousPhysics
void AActor::execAutonomousPhysics(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(DeltaSeconds);
    P_FINISH;

    Acceleration.X = (INT)(Acceleration.X * 10.0f) * 0.1f;
    Acceleration.Y = (INT)(Acceleration.Y * 10.0f) * 0.1f;
    Acceleration.Z = (INT)(Acceleration.Z * 10.0f) * 0.1f;
    if (Physics != 0)
        performPhysics(DeltaSeconds);
}

// Scaffolding for LTCG links, not part of the unit.
#pragma inline_depth(0)
void Driver_12a810(APlayerController *Self, AActor *A, INT B, USound *C, FVector V1, FVector V2, INT D, INT E)
{
    Self->eventClientHearSound(A, B, C, V1, V2, D, E);
    Self->eventClientHearSound((AActor *)C, E, (USound *)A, V2, V1, B, D);
}

void Driver_12a890(AController *Self, AActor *A, INT B, USound *C, FVector V1, FVector V2, UBOOL D)
{
    Self->eventAIHearSound(A, B, C, V1, V2, D);
    Self->eventAIHearSound((AActor *)C, D, (USound *)A, V2, V1, B);
}
#pragma inline_depth()
