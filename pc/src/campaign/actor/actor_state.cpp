// actor_state.cpp -- AActor: the state code of the scripts
#include "../script/script_frame.h"
#include "actor.h"

extern INT GScriptDepth;                // 0x112327c4: how many calls of ProcessEvent run; the name is invented

// VIEW: part of AActor, to be joined with actor.h.
class AActorState : public AActor {
public:
    virtual void ProcessState(FLOAT DeltaSeconds);      // slot 5
};

// AActor::ProcessState: runs the code of the state until it waits for something or went through more than four states.
// The name is that of Versus.
void AActorState::ProcessState(FLOAT DeltaSeconds)
{
    if (StateFrame && StateFrame->Code && !IsPendingKill()) {
        UState *OldStateNode = StateFrame->StateNode;
        GScriptDepth++;
        if (StateFrame->LatentAction)
            (this->*GNatives[StateFrame->LatentAction])(*StateFrame, (BYTE *)&DeltaSeconds);

        BYTE Buffer[32];
        INT NumStates = 0;
        while (!bDeleteMe && StateFrame->Code && !StateFrame->LatentAction) {
            StateFrame->Step(this, Buffer);
            if (StateFrame->StateNode != OldStateNode) {
                OldStateNode = StateFrame->StateNode;
                if (++NumStates > 4)
                    break;
            }
        }
        GScriptDepth--;
    }
}
