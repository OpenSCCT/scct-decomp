// switch_native.cpp -- script native: switch
#include "script_frame.h"
#include "../core/app_memory.h"

enum { MAX_CONST_SIZE = 1024 };          // room for any value; the name is invented

// UObject::execSwitch: goes on behind the first case that equals the value
void UObject::execSwitch(FFrame &Stack, RESULT_DECL)
{
    BYTE Size = *Stack.Code++;
    BYTE SwitchValue[MAX_CONST_SIZE], CaseValue[MAX_CONST_SIZE];
    appMemzero(CaseValue, sizeof(FString));
    appMemzero(SwitchValue, sizeof(FString));
    Stack.Step(Stack.Object, SwitchValue);
    for (;;) {
        Stack.Code++;
        INT Next = Stack.ReadWord();
        if (Next == MAXWORD)
            break;
        Stack.Step(Stack.Object, CaseValue);
        if (Size ? !appMemcmp(SwitchValue, CaseValue, Size) : *(FString *)SwitchValue == *(FString *)CaseValue)
            break;
        Stack.Code = &Stack.Node->Script(Next);
    }
    if (!Size) {
        ((FString *)SwitchValue)->~FString();
        ((FString *)CaseValue)->~FString();
    }
}
