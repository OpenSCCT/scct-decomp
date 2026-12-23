// live_service.h -- what the natives of USXBoxLiveRef read (Versus)
#ifndef VERSUS_SERVICE_LIVE_SERVICE_H
#define VERSUS_SERVICE_LIVE_SERVICE_H

#include "../build.h"
#include "../core/containers.h"
#include "../core/array_no_init.h"
#include "../object/object_unmerged.h"
#include "../script/script_frame.h"
#include "matchmaking_subsystem.h"

#include "sxbox_live_ref.h"

// The two strings the IPJoin natives return; nothing here says what fills them.
extern FString GKnownMapName;
extern FString GKnownServerName;

#endif // VERSUS_LIVE_SERVICE_H
