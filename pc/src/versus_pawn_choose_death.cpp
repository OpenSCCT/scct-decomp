// versus_pawn_choose_death.cpp -- which way a pawn falls when it dies
#include "versus_pawn_physics_layout.h"

// Directions a death animation can take. The names follow the actions of ExecuteAction.
enum EDeathDirection { DEATH_None, DEATH_Forward, DEATH_Back, DEATH_Left, DEATH_Right };

// ASBasePawn::ChooseDeathAnimation. Picks the direction nearest to the push, then the nearest
// one with room for the body. The name is that of the script native that calls it.
INT ASBasePawn::ChooseDeathAnimation(const FVector &Push)
{
    if (Push != GMath_Zero) {
        FVector Dir = Push.SafeNormal();
        FVector Facing = Rotation.Vector();
        FLOAT Dot = Facing | Dir;
        INT Direction;
        if (Dot > 0.f) {
            Direction = DEATH_Forward;
            if (Dot < 0.7f)
                Direction = (Dir ^ Facing).Z < 0. ? DEATH_Right : DEATH_Left;
        } else {
            Direction = DEATH_Back;
            if (Dot > -0.7f)
                Direction = (Dir ^ Facing).Z < 0. ? DEATH_Right : DEATH_Left;
        }
        return ChooseDeathDirection(Direction);
    }
    return DEATH_None;
}

// ASBasePawn::execChooseDeathAnimation
void ASBasePawn::execChooseDeathAnimation(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(Push);
    P_FINISH;
    *(INT *)Result = ChooseDeathAnimation(Push);
}

// Scaffolding for the link, not part of the unit. Natives are called through a table.
void RegisterNative(Native Function);
void Driver_ChooseDeathAnimation()
{
    RegisterNative((Native)&ASBasePawn::execChooseDeathAnimation);
}
