// input_process.cpp -- UInput key preprocessing and binding dispatch (UInput vtable slots 24, 25).
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/containers.h"
#include "input_keys.h"
#include "input.h"

class FOutputDevice;
class UInput;

// UInput::PreProcess
UBOOL UInput::PreProcess(EInputKey iKey, EInputAction State, FLOAT Delta)
{
    switch (State)
    {
    case IST_Release:
        if (KeyDownTable[iKey])
        {
            KeyDownTable[iKey] = 0;
            return 1;
        }
        return 0;
    case IST_Press:
        if (KeyDownTable[iKey])
            return 0;
        KeyDownTable[iKey] = 1;
        break;
    }
    return 1;
}

// UInput::Process
UBOOL UInput::Process(FOutputDevice &Ar, EInputKey iKey, EInputAction State, FLOAT Delta)
{
    TArray<FInputCommand *> &List = CompiledBindings[iKey];
    if (List.Num() > 0)
    {
        InputAction = State;
        InputDelta = Delta;
        for (INT i = 0; i < List.Num(); i++)
            List(i)->Execute(this);
        InputAction = IST_None;
        InputDelta = 0;
        return 1;
    }
    return 0;
}
