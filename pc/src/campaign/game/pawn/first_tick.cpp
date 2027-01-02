// first_tick.cpp -- the first tick of AEPawn

#include "audio_views.h"
#include "../ai/ai_controller_move_views.h"
#include "echelon_pawn_views.h"
#include "ai_pawn.h"
#include "../../actor/info_points.h"
#include "../../actor/level_infos.h"
#include "../../actor/volumes.h"
#include "../../engine/engine.h"
#include "../../engine/editor_globals.h"
#include "../../engine/game_info_class.h"
#include "../../level/level.h"
#include "../../level/model.h"
#include "../../level/primitive.h"
#include "../../materials/material.h"
#include "../../math/app_math.h"
#include "../../mesh/skeletal_mesh.h"
#include "../../mesh/static_mesh.h"
#include "../../navigation/nav_mesh.h"
#include "../../object/class.h"
#include "../../particles/emitter.h"
#include "../../script/script_params.h"
#include "../../sound/audio_subsystem.h"
#include "../../sound/sound.h"
#include "../mission/echelon_game_info.h"
#include "../mission/echelon_level_info.h"
#include "../objects/flash_light.h"
#include "../objects/gameplay_object.h"
#include "../objects/weapon.h"
#include "../player/echelon_player_controller.h"
#include "../ai/ai_manager.h"
#include "../ai/goal.h"
#include "../ai/pattern.h"
#include "mesh_step_views.h"
#include "special_tick_view.h"
#include "pawn_helper_views.h"
#include "../ai/emotion.h"
#include "../mission/inventory.h"

// AEPawn::SpecialTick (0x28a960) -- virtual function 75: the fire on the body and the script's own tick.
void AEPawn::SpecialTick(FLOAT DeltaTime)
{
    if (EffectTimer > 0.0f) {
        EffectTimer -= DeltaTime;
        if (EffectTimer <= 0.0f) {
            AttenuateEffect(1.0f, -1);
        }
    }
    eventSpecialTick(DeltaTime);
    UpdateHavokDriven(DeltaTime);
    ((AActorSpecialTick *)this)->SpecialTick(DeltaTime);
}
