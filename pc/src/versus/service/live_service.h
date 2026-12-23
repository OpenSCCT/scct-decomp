// live_service.h -- what the natives of USXBoxLiveRef read (Versus)
#ifndef VERSUS_SERVICE_LIVE_SERVICE_H
#define VERSUS_SERVICE_LIVE_SERVICE_H

#include "../build.h"
#include "../../unreal_containers.h"
#include "../core/array_no_init.h"
#include "../object/object_unmerged.h"
#include "../script/script_frame.h"
#include "matchmaking_subsystem.h"

// A string member of a script class: the class object supplies its value.
class FStringNoInit : public FString {
};

#include "sxbox_live_ref.h"

// The two strings the IPJoin natives return; nothing here says what fills them.
extern FString unk_3bca68;
extern FString unk_3bca74;

#endif // VERSUS_LIVE_SERVICE_H
