// versus_live_service.h -- what the natives of USXBoxLiveRef read (Versus)
#ifndef VERSUS_LIVE_SERVICE_H
#define VERSUS_LIVE_SERVICE_H

#include "versus_build.h"
#include "unreal_containers.h"
#include "versus_array_no_init.h"
#include "versus_unreal_object.h"
#include "versus_unreal_script.h"
#include "versus_matchmaking_subsystem.h"

// A string member of a script class: the class object supplies its value.
class FStringNoInit : public FString {
};

#include "versus_sxbox_live_ref.h"

// The two strings the IPJoin natives return; nothing here says what fills them.
extern FString unk_3bca68;
extern FString unk_3bca74;

#endif // VERSUS_LIVE_SERVICE_H
