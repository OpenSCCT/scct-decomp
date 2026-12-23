// level_exec_far_move_link.cpp -- ULevel::FarMoveActor, linked in as context
//
// Scaffolding for the link, not part of the units.
// The recorded source as it is. Retail calls the function everywhere and gives it the ordinary
// convention, so it is kept out of line and its address is taken.
#pragma auto_inline(off)
#define ClearRenderData   ClearRenderData_FarMoveActor
#define GetCylinderExtent GetCylinderExtent_FarMoveActor
#define FindSpot          FindSpot_FarMoveActor
#include "level_movement_far_move_actor.cpp"

typedef UBOOL (ULevel::*FarMoveActorFunction)(AActor *, const FVector &, UBOOL, UBOOL, UBOOL);
FarMoveActorFunction Driver_FarMoveActor() { return &ULevel::FarMoveActor; }
