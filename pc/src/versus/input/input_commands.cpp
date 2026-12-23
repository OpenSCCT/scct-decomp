// input_commands.cpp -- what the commands of a key binding do when their key is used
#include "input_commands.h"

extern "C" double __cdecl fabs(double Value);
#pragma intrinsic(fabs)

#define appFabs(Value) ((FLOAT)fabs((FLOAT)(Value)))

// The input action of an axis. Its name is invented.
const INT IST_Axis = 4;

class UInteractionMaster : public UObject {
public:
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
INT unk_28[2];
    UObject *Console;                   // 0x30
};

// The player side of the viewport.
class UPlayer : public UObject, public FOutputDevice, public FExec {
public:
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
class APlayerController *Actor;     // 0x30
    BYTE unk_34[0x54 - 0x34];
    UInteractionMaster *InteractionMaster; // 0x54
};

class APlayerController : public AActor {
public:
    BYTE unk_300[0x5f0 - 0x300];
    UBOOL bBehindView : 1;              // 0x5f0
    UBOOL bFrozen : 1;
    UBOOL bPressedJump : 1;
    UBOOL bDoubleJump : 1;
    UBOOL bUpdatePosition : 1;
    UBOOL bIsTyping : 1;
    UBOOL bJumpStatus : 1;
    UBOOL bUpdating : 1;
    UBOOL bCheatFlying : 1;
    UBOOL UseFixedVisibility : 1;
    UBOOL bForcePrecache : 1;
    UBOOL bCaptureRemanence : 1;
    UBOOL bIsInInventoryMode : 1;
};

// FPulseCommand::Execute
void FPulseCommand::Execute(UInput *Input)
{
    if (Offset && Input->InputAction == IST_Press)
        *(reinterpret_cast<BYTE *>(Input->Viewport->Actor) + Offset) = 1;
}

// FToggleCommand::Execute: "INVTOGGLE" is held back while the inventory is open.
void FToggleCommand::Execute(UInput *Input)
{
    APlayerController *Actor = static_cast<APlayerController *>(Input->Viewport->Actor);
    if (bInvert && Actor->bIsInInventoryMode)
        return;
    if (Offset && Input->InputAction == IST_Press)
        *(reinterpret_cast<BYTE *>(Actor) + Offset) ^= 0x80;
}

// FCountCommand::Execute
void FCountCommand::Execute(UInput *Input)
{
    if (Offset && Input->InputAction == IST_Press) {
        BYTE &Count = *(reinterpret_cast<BYTE *>(Input->Viewport->Actor) + Offset);
        Count++;
    }
}

// The input's change since the last update; name invented. The bytes need a call for it: read
// straight from the member, the float is multiplied into the integer and not the other way round.
inline FLOAT GetInputDelta(const UInput *Input)
{
    return Input->InputDelta;
}

// FAxisCommand::Execute: an axis with a speed base is scaled over the range outside its dead zone.
void FAxisCommand::Execute(UInput *Input)
{
    BYTE *Actor = reinterpret_cast<BYTE *>(Input->Viewport->Actor);
    if (!Offset)
        return;
    if (SpeedBase > 0.f) {
        if (appFabs(Speed) > DeadZone) {
            FLOAT Value;
            if (Speed > 0.f)
                Value = (Speed - DeadZone) / (1.f - DeadZone);
            else
                Value = (Speed + DeadZone) / (1.f - DeadZone);
            *reinterpret_cast<FLOAT *>(Actor + Offset) = GetInputDelta(Input) * Invert * SpeedBase
                * Value;
        }
    } else if (Input->InputAction == IST_Axis) {
        *reinterpret_cast<FLOAT *>(Actor + Offset) = GetInputDelta(Input) * Invert * Speed * 0.1f;
    } else if (Input->InputAction == IST_Hold) {
        *reinterpret_cast<FLOAT *>(Actor + Offset) = GetInputDelta(Input) * Invert * Speed;
    }
}

// FReleaseCommand::Execute
void FReleaseCommand::Execute(UInput *Input)
{
    if (Input->InputAction == IST_Release)
        reinterpret_cast<UPlayer *>(Input->Viewport)->Exec(*Text, *GLog);
}

// FConsoleCommand::Execute
void FConsoleCommand::Execute(UInput *Input)
{
    if (Input->InputAction != IST_Press)
        return;
    UPlayer *Player = reinterpret_cast<UPlayer *>(Input->Viewport);
    if (Player->InteractionMaster && Player->InteractionMaster->Console && Player->Actor)
        Player->InteractionMaster->Console->ScriptConsoleExec(*Text, *GLog, Player->Actor->Pawn);
}

// FAliasCommand::Execute
void FAliasCommand::Execute(UInput *Input)
{
    FInputCommandArray &Commands = Input->CompiledAliases[Index];
    for (INT i = 0; i < Commands.Num(); i++)
        Commands(i)->Execute(Input);
}
