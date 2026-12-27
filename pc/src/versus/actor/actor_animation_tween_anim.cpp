// w4_item_0004.cpp -- AActor::execTweenAnim

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../core/output_device.h"
#include "../object/object.h"
#include "actor.h"
#include "../script/frame.h"

struct FGuid;


#define P_GET_NAME(Var) FName Var; Var.Index = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_FLOAT(Var) FLOAT Var = 0.0f; Stack.Step(Stack.Object, &Var)
#define P_GET_INT_OPTX(Var, Def) INT Var = Def; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

// AActor::execTweenAnim
void AActor::execTweenAnim(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME(Sequence);
    P_GET_FLOAT(Time);
    P_GET_INT_OPTX(Channel, 0);
    P_FINISH;

    PlayAnim(Channel, Sequence, 0.0f, Time, 0, 0, 0, 0);
}
