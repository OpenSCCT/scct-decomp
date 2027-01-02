// face_and_speech.cpp -- the face, the breath and the voice of AEPawn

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

// AEPawn::StopSpeech (0x27f0a0) -- ends the sounds of a type and the movement of the mouth. The name is invented.
void AEPawn::StopSpeech(BYTE Type)
{
    UAudioSubsystem *Audio = XLevel->Engine->Audio;
    if (Audio)
        Audio->StopAllSoundsType(Type);
    VirtualSlot202();
}

// AEPawn::execSetFacial (0x27fc40) -- script native 1547. It reads two values that the script does not declare.
void AEPawn::execSetFacial(FFrame &Stack, void *const Result)
{
    P_GET_NAME_OPTX(FacialName, NAME_None);
    P_GET_FLOAT_OPTX(Strength, 1.0f);
    P_GET_FLOAT_OPTX(Time, 0.5f);
    P_FINISH;

    SetFacial(FacialName, Strength, Time, 0);
}

// AEPawn::StartLipSynch (0x280340) -- starts the movement of the mouth to a sound. The script of the class names it.
void AEPawn::StartLipSynch(USound *_hSound, INT Channel)
{
    if (m_hLipSynchData) {
        delete (CLipSynchData *)m_hLipSynchData;
        m_hLipSynchData = 0;
    }
    m_hLipSynchData = (INT)new CLipSynchData(_hSound, this, Channel);
    ((CLipSynchData *)m_hLipSynchData)->Start();
    UpdateHavokDriven(0);
}

// AEPawn::BreathReset (0x280740) -- starts the breath anew. The script of the class names it.
void AEPawn::BreathReset()
{
    n1 = 1.0f;
    n2 = 2.0f;
    n3 = 3.0f;
    n4 = 1.5f;
    n5 = 2.3f;
    for (INT i = 0; i < 10; i++)
        BVel[i] = 0.0f;
    BVel_ind = 0;
    BVel_timer = XLevel->TimeSeconds;
}

// AEPawn::execIsPawnTalking (0x2809b0) -- script native 1546.
void AEPawn::execIsPawnTalking(FFrame &Stack, void *const Result)
{
    P_FINISH;

    UAudioSubsystem *Audio = XLevel->Engine->Audio;
    *(DWORD *)Result = Audio && Audio->IsTalking(this) ? 1 : 0;
}

// AEPawn::VirtualSlot66 (0x281d50) -- queues the moods of an animation.
void AEPawn::VirtualSlot66(INT Option1)
{
    TArray<FMoodNotify> *Moods = (TArray<FMoodNotify> *)Option1;
    if (Moods && Emotions) {
        for (INT i = 0; i < Moods->Num(); i++)
            Emotions->QueueEmotion((*Moods)(i).Emotion, (*Moods)(i).Duration);
    }
}
