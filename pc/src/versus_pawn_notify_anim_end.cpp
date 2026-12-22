// versus_pawn_notify_anim_end.cpp -- tells a pawn and its controller that an animation ended
#include "versus_pawn_physics_layout.h"

struct AActor_eventAnimEnd_Parms {
    INT Channel;
};

inline void AActor::eventAnimEnd(INT Channel)
{
    if (IsProbing(NAME_AnimEnd)) {
        AActor_eventAnimEnd_Parms Parms;
        Parms.Channel = Channel;
        ProcessEvent(FindFunctionChecked(NAME_AnimEnd, 0), &Parms, 0);
    }
}

// ASBasePawn::NotifyAnimEnd. The name is that of the script event it sends.
void ASBasePawn::NotifyAnimEnd(INT Channel)
{
    eventAnimEnd(Channel);
    if (Controller)
        Controller->eventAnimEnd(Channel);
}
