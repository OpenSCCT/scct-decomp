// input_process.cpp -- UInput key preprocessing and binding dispatch (UInput vtable slots 24, 25).
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/containers.h"
#include "input_keys.h"

class FOutputDevice;
class UInput;

// Element of a per-key binding list; slot 1 executes the binding.
class FInputBindingHandler
{
public:
    virtual void Unknown0();
    virtual void Execute(UInput *Input);
};

class UInput
{
public:
    BYTE unk_4[0xd68 - 4];
    INT CurrentAction;                          // 0xd68
    FLOAT CurrentDelta;                         // 0xd6c
    BYTE KeyDownTable[0xe74 - 0xd70];           // 0xd70
    TArray<FInputBindingHandler *> Bindings[1]; // 0xe74, one per key

    virtual UBOOL PreProcess(EInputKey iKey, EInputAction State, FLOAT Delta);
    virtual UBOOL Process(FOutputDevice &Ar, EInputKey iKey, EInputAction State, FLOAT Delta);
};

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
    TArray<FInputBindingHandler *> &List = Bindings[iKey];
    if (List.Num() > 0)
    {
        CurrentAction = State;
        CurrentDelta = Delta;
        for (INT i = 0; i < List.Num(); i++)
            List(i)->Execute(this);
        CurrentAction = IST_None;
        CurrentDelta = 0;
        return 1;
    }
    return 0;
}
