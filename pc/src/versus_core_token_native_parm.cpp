// versus_core_token_native_parm.cpp -- the token for a parameter of a native function
#include "versus_core_token_natives.h"

// UObject::execNativeParm
void UObject::execNativeParm(FFrame &Stack, RESULT_DECL)
{
    UProperty *Property = (UProperty *)Stack.ReadObject();
    if (Result) {
        GPropAddr = Stack.Locals + Property->Offset;
        GPropObject = 0;
        Property->CopyCompleteValue(Result, Stack.Locals + Property->Offset);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_native_parm(Native *Out)
{
    Escape(GNatives);
    *Out++ = &UObject::execNativeParm;
}
