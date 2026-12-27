// damage_volume.h -- a volume that hurts whoever touches it
//
// Members come from the retail script classes.
#pragma once
#include "../../script/core_natives.h"
#include "../../core/name.h"
#include "../../actor/controller.h"
#include "../../actor/pawn.h"
#include "splaced_actors.h"

DOUBLE __cdecl appSeconds();

enum { ROLE_Authority = 4 };

