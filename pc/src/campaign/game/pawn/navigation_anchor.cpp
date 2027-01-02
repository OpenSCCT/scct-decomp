// navigation_anchor.cpp -- how AEPawn finds the navigation point near it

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
#include "pawn_helper_views.h"
#include "../ai/emotion.h"
#include "../mission/inventory.h"

// AEPawn::GetAnchor (0x280840) -- the navigation point of the pawn. It is looked for when there is none.
ANavigationPoint *AEPawn::GetAnchor()
{
    if (!Anchor) {
        FSortedPathList Paths;
        for (ANavigationPoint *Point = Level->NavigationPointList; Point; Point = Point->nextNavigationPoint) {
            INT Distance = (Location - Point->Location).SizeSquared();
            if (Distance < 2560000)
                Paths.AddPath(Point, Distance);
        }
        Anchor = Paths.FindVisible(this);
    }
    return Anchor;
}

// AEPawn::GetAnchorForLocation (0x2808f0) -- the navigation point of a place. The script of the class names it.
ANavigationPoint *AEPawn::GetAnchorForLocation(FVector oLocation)
{
    FSortedPathList Paths;
    for (ANavigationPoint *Point = Level->NavigationPointList; Point; Point = Point->nextNavigationPoint) {
        INT Distance = (oLocation - Point->Location).SizeSquared();
        if (Distance < 2560000)
            Paths.AddPath(Point, Distance);
    }
    return Paths.FindAnchor(this, 0, oLocation, 0);
}
