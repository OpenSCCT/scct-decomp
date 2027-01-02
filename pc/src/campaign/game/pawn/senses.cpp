// senses.cpp -- what AEPawn sees and what it is told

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

// AEPawn::CheckVisibilityCone (0x27f4b0) -- whether a place lies in the cone of sight.
UBOOL AEPawn::CheckVisibilityCone(FVector &Point)
{
    if (bNoSeeing)
        return 0;
    if ((Point - Location).SizeSquared() > Square(m_VisibilityMaxDistance))
        return 0;

    FVector EyeLocation;
    FVector EyeDirection;
    GetEyeInfo(EyeLocation, EyeDirection, 0);
    FVector Direction = (Point - EyeLocation).SafeNormal();
    DOUBLE Cosine = EyeDirection | Direction;
    if (Cosine < 0.0)
        return 0;
    if ((FLOAT)((appAcos(Cosine) * 180.0) / PI) > m_VisibilityConeAngle)
        return 0;

    FLOAT EyeAngle = 0.0f;
    if (EyeDirection.Z != 0.0f) {
        FVector Flat = EyeDirection;
        Flat.Z = 0.0f;
        Flat.Normalize();
        EyeAngle = (appAcos(Flat | EyeDirection) * 180.0) / PI;
    }
    FLOAT PointAngle = 0.0f;
    if (Direction.Z != 0.0f) {
        FVector Flat = Direction;
        Flat.Z = 0.0f;
        Flat.Normalize();
        PointAngle = (appAcos(Flat | Direction) * 180.0) / PI;
    }
    if (Abs(EyeAngle - PointAngle) > m_VisibilityAngleVertical)
        return 0;
    return 1;
}

// AEPawn::HandleStimulus (0x27f7c0) -- virtual function 182: tells the character what hit it or came near. The name is
// invented.
UBOOL AEPawn::HandleStimulus(AActor *Cause, FVector Place, AActor *Target, UBOOL bAttackOnly, UBOOL bHurt)
{
    AEAIController *AI = (AEAIController *)Controller;
    if (AI && AI->Pattern && !AI->bNotResponsive) {
        if (bAttackOnly) {
            if (AI->Pattern->bInAttack && Target) {
                AI->UpdateEnemy(Target, 0, 1, 0, 0);
                return 1;
            }
        } else {
            if (AI->Pattern->bInAttack)
                return 0;
            if (bHurt) {
                AI->AIEvent.EventType = 63;
                AI->AIManager->AIEventCallBack(AI, AI->AIEvent);
                return 1;
            }
            if (Target && Target->bIsPlayerPawn)
                AI->UpdateEnemy(Target, 0, 1, 0, 1);
            AI->AIEvent.EventType = 186;
            AI->AIEvent.EventTarget = Cause;
            AI->AIEvent.EventLocation = Place;
            AI->AIEvent.EventActor = Target;
            AI->AIManager->AIEventCallBack(AI, AI->AIEvent);
        }
        return 1;
    }
    return 0;
}
