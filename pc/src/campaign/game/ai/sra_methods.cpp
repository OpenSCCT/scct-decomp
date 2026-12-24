// sra_methods.cpp -- AESRA: a place where a character does something
#include "../../script/script_frame.h"
#include "../../actor/controllers.h"
#include "../../math/core_math.h"
#include "ai_controller.h"
#include "sra.h"

// AESRA::execGetActionLocation: script native. Where a character has to stand to use the place.
void AESRA::execGetActionLocation(FFrame &Stack, void *const Result)
{
    FVector Loc = GDefaultVector;
    P_GET_OBJECT(AEAIController, PotentialUser);
    P_GET_UBOOL(bSecondAction);
    P_FINISH;

    GetActionLocation(PotentialUser, &Loc, bSecondAction);
    *(FVector *)Result = Loc;
}

// AESRA::execGetFocus: script native. What a character looks at while it uses the place.
void AESRA::execGetFocus(FFrame &Stack, void *const Result)
{
    P_GET_UBOOL(bSecondPart);
    P_FINISH;

    const AActor *Focus;
    GetFocus(&Focus, bSecondPart);
    *(const AActor **)Result = Focus;
}

// AESRA::execAnimNotify: script native. An animation has reached a mark. Nothing happens.
void AESRA::execAnimNotify(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AEAIController, Notifier);
    P_FINISH;
}
