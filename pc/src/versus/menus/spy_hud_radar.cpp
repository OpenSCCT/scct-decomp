// spy_hud_radar.cpp -- the spy's HUD page: the radar

#include "../build.h"
#include "../core/arrays.h"
#include "player_hud_classes.h"
#include "../game/pawn/pawn_collision_math.h"
#include "../game/pawn/pawn_action_events.h"
#include "../render/scene_level_types.h"
#include "../game/hud/hud_objective_types.h"

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl cos(double);
extern "C" double __cdecl fabs(double);
#pragma intrinsic(sqrt, cos, fabs)

static inline FLOAT appCos(FLOAT Angle) { return (FLOAT)cos(Angle); }
static inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }
static inline FLOAT Abs(FLOAT Value) { return (FLOAT)fabs(Value); }

// Sign
static inline FLOAT Sign(FLOAT Value)
{
    return Value < 0.f ? -1.f : (Value > 0.f ? 1.f : 0.f);
}

// SpyHud::UpdateRadar
void SpyHud::UpdateRadar()
{
    bool ShowCompass = false;
    ULevel *Level = Controller->XLevel;
    INT TeammateCount = 0;
    INT EnemyCount = 0;
    const FLOAT Pi = 3.1415926535897932f;
    FLOAT Angle = (-Hud->Owner->Rotation.Yaw - 16384.f) / 32768.f;
    Angle *= Pi;
    FLOAT Radians = Angle - INT(Angle * (1.f / (2.f * Pi))) * (2.f * Pi);
    FLOAT Cosine = appCos(Angle);
    FLOAT Sine = (Abs(Radians) < Pi ? Sign(Radians) : -Sign(Radians)) * appSqrt(1.f - Cosine * Cosine);

    for (INT i = 0; i < Level->Pawns.Num(); ++i) {
        ASBasePawn *Other = static_cast<ASBasePawn *>(Level->Pawns(i));
        if (Other) {
            if (Other->SPawnType == 0) {
                if (Hud->P && Other != Hud->P && UpdateRadarIcon(Other->Location, Sine, Cosine, 0, TeammateCount)) {
                    ++TeammateCount;
                    ShowCompass = true;
                }
            } else if (HeartDetected && Other->bDetectedByHBS) {
                Other->bDetectedByHBS = 0;
                if (UpdateRadarIcon(Other->Location, Sine, Cosine, 1, EnemyCount))
                    ++EnemyCount;
            } else if (Other->bSpyBulletOn && Other->iTeamSpying == 0.f) {
                if (UpdateRadarIcon(Other->Location, Sine, Cosine, 1, EnemyCount)) {
                    ++EnemyCount;
                    ShowCompass = true;
                }
            }
        }
    }
    if (RadarTeammateCount > TeammateCount) {
        for (INT j = TeammateCount; j < RadarTeammateCount; ++j) {
            if (j < 2) {
                Teammates(j)->Visible = 0;
                TeammatesHigher(j)->Visible = 0;
                TeammatesLower(j)->Visible = 0;
            }
        }
    }
    RadarTeammateCount = TeammateCount;
    if (RadarEnemyCount > EnemyCount) {
        for (INT k = EnemyCount; k < RadarEnemyCount; ++k) {
            if (k < 3) {
                Enemies(k)->Visible = 0;
                EnemiesHigher(k)->Visible = 0;
                EnemiesLower(k)->Visible = 0;
                EnemyArrows(k)->Visible = 0;
            }
        }
    }
    RadarEnemyCount = EnemyCount;
    if (!ShowCompass && !Heart[0]->Visible && !RadarTrap->Visible && !Heart[1]->Visible) {
        CompassBackground->SetVisible(0, 1);
    } else {
        CompassBackground->SetVisible(1, 1);
        Radar->SetTime(0, 1);
        Radar->SetPlaying(0);
    }
    FLOAT Degrees = Angle * 180.f;
    CompassImage->SetRotation(Degrees / Pi);
}
