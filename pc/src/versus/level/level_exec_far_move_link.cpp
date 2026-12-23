// level_exec_far_move_link.cpp -- ULevel::FarMoveActor (0x11b4b0), linked in as context
//
// The recorded source as it is. The scaffolding it shares with other context files gets names of
// its own here so that both can take part in one link. Retail calls the function everywhere and
// gives it the ordinary convention, so it is kept out of line and its address is taken.
#pragma auto_inline(off)
#define ClearRenderData   ClearRenderData_FarMoveActor
#define GetCylinderExtent GetCylinderExtent_FarMoveActor
#define FindSpot          FindSpot_FarMoveActor
#include "level_movement_far_move_actor.cpp"

typedef UBOOL (ULevel::*FarMoveActorFunction)(AActor *, const FVector &, UBOOL, UBOOL, UBOOL);
FarMoveActorFunction Driver_FarMoveActor() { return &ULevel::FarMoveActor; }
