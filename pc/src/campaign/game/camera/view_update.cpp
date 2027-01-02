// view_update.cpp -- AEPlayerCam: turns the view, with the roll, the tilt and the shaking
#include "../../core/app_memory.h"
#include "../../level/level.h"
#include "../../actor/controllers.h"
#include "../../actor/level_infos.h"
#include "../../actor/pawns.h"
#include "../../math/core_math.h"
#include "../../object/class.h"
#include "../mission/echelon_level_info.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "player_cam.h"

// VIEW: part of UStreamer, to be joined with engine/streamer.h
class UStreamerZones : public UObject {
public:
    void RequestZone(INT Zone);     // 0x12e8b0, name invented
};

// AEPlayerCam::UpdateView: turns the player's view, with the roll of a hit, the tilt and the shaking added. The C++
// block of the script class declares it.
void AEPlayerCam::UpdateView(FRotator rot, UBOOL relative)
{
    if (m_hitRoll) {
        rot.Roll = relative ? rot.Roll + m_hitRoll : m_hitRoll;
        m_hitRoll = (INT)DampFloat(m_hitRoll, 0.0f, m_hitFadeOut, ((AEchelonLevelInfo *)Level)->m_dT);
    }
    if (m_shakeRoll || m_shakeTargetRoll) {
        rot.Roll = relative ? rot.Roll + m_shakeRoll : m_shakeRoll;
        if (m_shakeRoll == m_shakeTargetRoll)
            m_shakeTargetRoll = (INT)-DampFloat(m_shakeTargetRoll, 0.0f, m_shakeFadeOut,
                ((AEchelonLevelInfo *)Level)->m_dT);
        m_shakeRoll = (INT)DampFloat(m_shakeRoll, m_shakeTargetRoll, m_shakeSpeed,
            ((AEchelonLevelInfo *)Level)->m_dT);
    }
    if (m_tiltPitch || m_tiltTargetPitch) {
        rot.Pitch = relative ? rot.Pitch + m_tiltPitch : m_tiltPitch;
        if (m_tiltPitch == m_tiltTargetPitch)
            m_tiltTargetPitch = (INT)-DampFloat(m_tiltTargetPitch, 0.0f, m_tiltFadeOut,
                ((AEchelonLevelInfo *)Level)->m_dT);
        m_tiltPitch = (INT)DampFloat(m_tiltPitch, m_tiltTargetPitch, m_tiltSpeed,
            ((AEchelonLevelInfo *)Level)->m_dT);
    }
    FCheckResult Hit(1.0f);
    if (m_EPC->Base && relative) {
        m_EPC->RelativeRotation = rot;
        FCoords BaseCoords = GMath.UnitCoords / m_EPC->Base->Rotation;
        FCoords ViewCoords = (GMath.UnitCoords / m_EPC->RelativeRotation) * BaseCoords.Transpose();
        rot = ViewCoords.OrthoRotation();
    }
    XLevel->MoveActor(m_EPC, GDefaultVector, rot, Hit);
    if (Level->Streamer) {
        if (Level->bForceZoneStreaming) {
            if (m_EPC->bRemote)
                ((UStreamerZones *)Level->Streamer)->RequestZone(m_EPC->Region.ZoneNumber);
        } else {
            if (!m_EPC->bRemote)
                ((UStreamerZones *)Level->Streamer)->RequestZone(m_EPC->Region.ZoneNumber);
        }
    }
}
