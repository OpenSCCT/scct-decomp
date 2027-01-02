// body_fire.cpp -- the fires that burn on the body of AEPawn

#include <math.h>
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

// AEPawn::GetEffectSide (0x27d190) -- the eBodySfx of a fire that comes from a side. The name is invented.
INT AEPawn::GetEffectSide(FLOAT Side)
{
    if (fabs(Side) > 0.5f) {
        if (Side < 0.0f)
            return EBSFX_FireLeft;
        return EBSFX_FireRight;
    }
    return EBSFX_FireOther;
}

// AEPawn::GetEffectBone (0x27d1d0) -- the bone on which the fire of a side burns. The name is invented.
FName AEPawn::GetEffectBone(const eBodySfx &BodySfx, INT Index)
{
    static FName LeftForearm(L"B L Forearm", FNAME_Intrinsic);
    static FName RightForearm(L"B R Forearm", FNAME_Intrinsic);
    static FName LeftUpperarm(L"B L Upperarm", FNAME_Intrinsic);
    static FName RightUpperarm(L"B R Upperarm", FNAME_Intrinsic);
    static FName Spine(L"B Spine", FNAME_Intrinsic);
    static FName Spine1(L"B Spine1", FNAME_Intrinsic);
    static FName LeftThigh(L"B L Thigh", FNAME_Intrinsic);
    static FName RightThigh(L"B R Thigh", FNAME_Intrinsic);
    static FName LeftCalf(L"B L Calf", FNAME_Intrinsic);
    static FName RightCalf(L"B R Calf", FNAME_Intrinsic);

    if (BodySfx == EBSFX_FireLeft) {
        switch (Index) {
        case 0:
            return LeftForearm;
        case 1:
            return LeftUpperarm;
        case 2:
            return Spine1;
        case 3:
            return LeftThigh;
        case 4:
            return LeftCalf;
        }
    }
    if (BodySfx == EBSFX_FireRight) {
        switch (Index) {
        case 0:
            return RightForearm;
        case 1:
            return RightUpperarm;
        case 2:
            return Spine1;
        case 3:
            return RightThigh;
        case 4:
            return RightCalf;
        }
    } else {
        switch (Index) {
        case 0:
            if (appFrand() > 0.5)
                return Spine1;
            return Spine;
        case 1:
            return RightForearm;
        case 2:
            return LeftForearm;
        case 3:
            return LeftCalf;
        case 4:
            return RightCalf;
        }
    }
    return NAME_None;
}

struct TPawn : public AEPawn { FName BoneI(const INT &S, INT I); FName BoneD(const DWORD &S, INT I); FName BoneV(const volatile eBodySfx &S, INT I); FName BoneN(eBodySfx &S, INT I); };
static inline eBodySfx ToSide(BYTE S) { return (eBodySfx)S; }

// AEPawn::AttenuateEffect (0x287520) -- puts out a number of the fires on the body. The script of the class names it.
void AEPawn::AttenuateEffect(FLOAT attChances, INT nbSfxToAttenuate)
{
    if (nbSfxToAttenuate == -1)
        nbSfxToAttenuate = 5;
    UBOOL bAll = attChances == 1.0f || nbSfxToAttenuate == 5;
    INT i;
    for (i = 0; i < 5; i++) {
        FLOAT Random = appFrand();
        if (BodyEffects[i].BodySfx != EBSFX_None) {
            if (nbSfxToAttenuate || Random <= attChances) {
                BodyEffects[i].BodySfx = EBSFX_None;
                UpdateBodyEffect(i);
                nbSfxToAttenuate--;
            }
        }
    }
    if (bAll)
        EffectTimer = 0.0f;
    for (i = 0; i < 5; i++) {
        if (BodyEffects[i].BodyEmitter && !BodyEffects[i].BodyEmitter->AutoDestroy)
            return;
    }
    for (i = 0; i < Touching.Num(); i++) {
        if (Touching(i)->bIsPawn)
            ((AEPawn *)Touching(i))->eventAddAmbientDamage(0, -4);
    }
}

// AEPawn::execManageEffect (0x28aaa0) -- script native 1007.
void AEPawn::execManageEffect(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(dir);
    P_GET_BYTE(Type);
    P_FINISH;

    if (Type == 3 && !bAmbientDamage) {
        FVector Direction = dir.SafeNormal();
        FVector Side = Direction ^ Rotation.Vector();
        for (INT i = 0; i < 5; i++) {
            FLOAT Random = appFrand();
            if (BodyEffects[i].BodySfx == EBSFX_None || Random > 0.5f) {
                BodyEffects[i].BodySfx = GetEffectSide(Side.Z);
                UpdateBodyEffect(i);
            }
        }
        EffectTimer = appFrand() * 10.0f + 5.0f;
    }
}
