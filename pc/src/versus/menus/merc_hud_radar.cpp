// merc_hud_radar.cpp -- the mercenary's HUD page: the radar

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

#define PI (3.1415926535897932)

// FVector::Size
inline FLOAT FVector::Size() const
{
    const FLOAT SizeSquared = X * X + (Y * Y + Z * Z);
    return (FLOAT)sqrt(SizeSquared);
}

// Sign
static inline FLOAT Sign(FLOAT V)
{
    return V < 0.f ? -1.f : V > 0.f ? 1.f : 0.f;
}

// MercHud::UpdateRadar
void MercHud::UpdateRadar()
{
    bool AnyIconVisible = false;
    INT TeamCount = 0, EnemyCount = 0, Alarms = 0;
    ULevel *Level = Controller->XLevel;
    FLOAT HalfTurns = (-Controller->Rotation.Yaw - 16384.f) * (1.f / 32768.f);
    FLOAT Angle = HalfTurns * (FLOAT)PI;
    FLOAT Wrapped = Angle - (INT)(Angle * (FLOAT)(1.0 / (2.0 * PI))) * (FLOAT)(2.0 * PI);
    FLOAT Cosine = (FLOAT)cos(Angle);
    FLOAT Sine = (FLOAT)sqrt(1.f - Cosine * Cosine) *
        ((FLOAT)fabs(Wrapped) < (FLOAT)PI ? Sign(Wrapped) : -Sign(Wrapped));

    for (INT i = 0; i < Level->Pawns.Num(); ++i) {
        ASBasePawn *Player = static_cast<ASBasePawn *>(Level->Pawns(i));
        if (!Player)
            continue;
        if (Player->SPawnType == SPAWNDEFENSE) {
            if (Hud->P && Player != Hud->P && UpdateRadarIcon(Player->Location, Sine, Cosine, 0, TeamCount)) {
                ++TeamCount;
                AnyIconVisible = true;
            }
        } else if ((Player->bSpyBulletOn && Player->iTeamSpying == 1.0f) ||
                   (Player->CarriedFlag && Player->Velocity.Size() > 170.0f)) {
            if (UpdateRadarIcon(Player->Location, Sine, Cosine, 1, EnemyCount)) {
                ++EnemyCount;
                AnyIconVisible = true;
            }
        }
    }
    if (Hud->MalfunctionGamePlayObjects.Num()) {
        for (INT i = 0; i < Hud->MalfunctionGamePlayObjects.Num(); ++i)
            if (UpdateRadarIcon(Hud->MalfunctionGamePlayObjects(i), Sine, Cosine, 2, Alarms)) {
                ++Alarms;
                AnyIconVisible = true;
            }
    }
    if (Hud->ObjectivesList.Num()) {
        for (INT i = 0; i < Hud->ObjectivesList.Num(); ++i) {
            ASObjectiveTrigger *Objective = Hud->ObjectivesList(i);
            if (UpdateRadarIcon(Objective->Location, Sine, Cosine, 2, Alarms)) {
                ++Alarms;
                AnyIconVisible = true;
            }
        }
    }
    if (RadarTeammateCount > TeamCount) {
        for (INT i = TeamCount; i < RadarTeammateCount; ++i) {
            if (i < 2) {
                Teammates(i)->Visible = 0;
                TeammatesHigher(i)->Visible = 0;
                TeammatesLower(i)->Visible = 0;
            }
        }
    }
    RadarTeammateCount = TeamCount;
    if (RadarEnemyCount > EnemyCount) {
        for (INT j = EnemyCount; j < RadarEnemyCount; ++j) {
            if (j < 3) {
                Enemies(j)->Visible = 0;
                EnemiesHigher(j)->Visible = 0;
                EnemiesLower(j)->Visible = 0;
                EnemyArrows(j)->Visible = 0;
            }
        }
    }
    RadarEnemyCount = EnemyCount;
    if (AlarmCount > Alarms) {
        for (INT k = Alarms; k < AlarmCount; ++k) {
            if (k < 5) {
                AlarmIcons(k)->Visible = 0;
                AlarmIconsHigher(k)->Visible = 0;
                AlarmIconsLower(k)->Visible = 0;
                AlarmArrows(k)->Visible = 0;
            }
        }
    }
    AlarmCount = Alarms;
    if (!AnyIconVisible && !RadarTrap->Visible)
        CompassBackground->SetVisible(0, 1);
    else
        CompassBackground->SetVisible(1, 1);
    FLOAT Degrees = Angle * 180.f;
    CompassImage->SetRotation(Degrees * (FLOAT)(1.0 / PI));
}
