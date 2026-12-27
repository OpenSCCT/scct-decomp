// hud_actor_types.h -- the actors, controllers and match state the HUD pages read
//
// Member names and offsets are the ones the retail script packages reflect.
#ifndef VERSUS_GAME_HUD_HUD_ACTOR_TYPES_H
#define VERSUS_GAME_HUD_HUD_ACTOR_TYPES_H

#include "../../build.h"
#include "../../math/core_math.h"
#include "../../core/containers.h"
#include "../../core/exec.h"
#include "../../core/unknown.h"
#include "../../core/name.h"
#include "../../core/output_device.h"
#include "../../object/object.h"
#include "../../sound/audio_subsystem.h"
#include "../mission/sbase_game_info.h"
#include "../gadgets/gadgets.h"
#include "../gadgets/weapons.h"
#include "../pawn/spawns.h"
#include "shud.h"
#include "../player/splayer_controller.h"
#include "../../engine/player.h"
#include "../../script/frame.h"
#include "../../object/uclass.h"

class UFunction;
class USound;

// UObject::IsInState: whether the current state is StateName or extends it.
inline UBOOL UObject::IsInState(FName StateName) const
{
    for (UState *State = StateFrame ? StateFrame->StateNode : 0; State; State = State->GetSuperState())
        if (State->Name.Index == StateName.Index)
            return 1;
    return 0;
}

inline UBOOL UObject::IsA(UClass *Base) const
{
    return (!Base || Class == Base) ? 1 : Class->PrimeProduct % Base->Prime == 0;
}

class UEngine : public UObject {
public:
    BYTE unk_28[0x34 - 0x28];
    UAudioSubsystem *Audio;
};

class ULevel : public UObject {
public:
    BYTE unk_28[0xf0 - 0x28];
    UEngine *Engine;
    BYTE unk_f4[0x190 - 0xf4];
    DOUBLE TimeSeconds;
};

// Core.Object.EGameMode
enum EGameMode {
    GM_Undefined, GM_Extraction, GM_Sabotage, GM_Neutralization,
    GM_DiskHunt, GM_Multi, GM_DeathMatch
};

extern UClass ASGadGasMask_PrivateStaticClass;
extern UClass ASGadHeartBeatSensor_PrivateStaticClass;

class UViewport : public UPlayer {
};

class ASInteractionManager;

#endif
