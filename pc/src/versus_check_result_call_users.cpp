// versus_check_result_call_users.cpp -- an ordinary caller of the check result constructor, linked
// in as context
//
// Compiled without /GL, so the link keeps the constructor on the ordinary member convention.
#include "versus_pawn_physics_layout.h"

void UseCheckResult(FCheckResult &Hit)
{
    FCheckResult Next(1.f, &Hit);
    Hit = Next;
}
