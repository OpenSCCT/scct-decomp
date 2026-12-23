// check_result_call_users.cpp -- an ordinary caller of the check result constructor, linked
// in as context
#include "../game/pawn/pawn_physics_layout.h"

// UseCheckResult
void UseCheckResult(FCheckResult &Hit)
{
    FCheckResult Next(1.f, &Hit);
    Hit = Next;
}
