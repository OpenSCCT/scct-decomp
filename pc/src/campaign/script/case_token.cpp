// case_token.cpp -- evaluate a non-default case expression and discard its result
#include "script_frame_partial.h"
#include "../core/containers_partial.h"

// UObject::execCase
void UObject::execCase(FFrame &Stack, RESULT_DECL)
{
    if (Stack.ReadWord() != MAXWORD) {
        BYTE Value[1024];
        appMemzero(Value, sizeof(FString));
        Stack.Step(Stack.Object, Value);
    }
}
