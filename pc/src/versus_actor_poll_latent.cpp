// versus_actor_poll_latent.cpp -- AActor's polls for a finished sleep and a finished interpolation
//
// Member names and offsets come from the retail script packages. The function names follow
// execPollFinishAnim beside them (0x1234a0): the actions 384 and 302 are what Sleep and
// FinishInterpolation leave in the state frame.
#include "unreal_types.h"

struct FFrame;

struct FStateFrame {
    BYTE unk_0[0x24];
    INT  LatentAction;
};

class UObject {
public:
    virtual void VirtualSlot0();

    BYTE         unk_4[0xc - 0x4];
    FStateFrame *StateFrame;

    FStateFrame *GetStateFrame() { return StateFrame; }
};

class AActor : public UObject {
public:
    BYTE  unk_10[0x1f8 - 0x10];
    FLOAT LatentFloat;
    BYTE  unk_1fc[0x2f0 - 0x1fc];
    DWORD unk_2f0 : 29;
    DWORD bInterpolating : 1;

    void execPollSleep(FFrame &Stack, void *const Result);
    void execPollFinishInterpolation(FFrame &Stack, void *const Result);
};

// AActor::execPollSleep: takes the frame's time, which Result holds, off the time left to sleep and
// ends the sleep when the next frame would be too late.
void AActor::execPollSleep(FFrame &Stack, void *const Result)
{
    FLOAT DeltaSeconds = *(FLOAT *)Result;
    LatentFloat -= DeltaSeconds;
    if (LatentFloat < 0.5 * DeltaSeconds)
        GetStateFrame()->LatentAction = 0;
}

// AActor::execPollFinishInterpolation
void AActor::execPollFinishInterpolation(FFrame &Stack, void *const Result)
{
    if (!bInterpolating)
        GetStateFrame()->LatentAction = 0;
}
