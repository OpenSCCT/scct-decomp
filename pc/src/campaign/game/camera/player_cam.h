// player_cam.h -- AEPlayerCam
#ifndef CAMPAIGN_GAME_CAMERA_PLAYER_CAM_H
#define CAMPAIGN_GAME_CAMERA_PLAYER_CAM_H

#include "../../actor/actor.h"

class AActor;
class AEPawn;
class AEPlayerController;

// Echelon.EPlayerCam: 0x1320 bytes, 166 virtual functions
class AEPlayerCam : public AActor {
public:
    FECamParam m_camParam[34];
    BYTE m_camMode;  // ECamMode
    BYTE m_volSize;  // EVolumeSize
    AEPlayerController *m_EPC;
    AEPawn *m_sam;
    FLOAT m_prevTargetZ;
    FVector m_prevLocalTarget;
    FLOAT m_prevDistance;
    FLOAT m_prevIdealDistance;
    DWORD m_rotatedSam : 1;
    DWORD m_freeCam : 1;
    DWORD m_fixeCam : 1;
    DWORD m_fixedTarget : 1;
    DWORD m_fixedLocation : 1;
    DWORD m_forceRotation : 1;
    DWORD m_skipInterpole : 1;
    FLOAT m_fixedTargetSpeed;
    FLOAT m_fixedLocationSpeed;
    FLOAT m_extraOffsetZ;
    FLOAT m_extraOffsetX;
    FLOAT m_CTERatio;
    FVector m_forceTargetOffset;
    FVector m_fixedTargetPos;
    FVector m_fixedTargetPos2;
    FVector m_fixedLocationPos;
    FVector m_fixedLocationPos2;
    FVector m_prevStartPos;
    FVector m_prevOffset;
    FVector m_prevGlobalOffset;
    FRotator m_targetRotation;
    FLOAT m_forcedPawnHeight;
    FLOAT m_prevCloseupAdjust;
    FLOAT m_dampedTurn;
    FLOAT m_dampedLookUp;
    INT m_hitRoll;
    INT m_hitFadeOut;
    INT m_tiltPitch;
    INT m_tiltTargetPitch;
    INT m_tiltSpeed;
    INT m_tiltFadeOut;
    INT m_shakeRoll;
    INT m_shakeTargetRoll;
    INT m_shakeSpeed;
    INT m_shakeFadeOut;
    INT m_flipCrouch;
    INT m_abMaxPitch;
    FLOAT m_yawSpeed;
    FLOAT m_pitchSpeed;
    INT m_minPitch;
    INT m_maxPitch;
    FLOAT m_pitchCurveBias;
    FLOAT m_constraintSpeed;
    FLOAT m_absoluteMinDist;
    FLOAT m_targetZMaxDist;
    FLOAT m_collisionRadius;
    FLOAT m_collisionHeight;
    FLOAT m_NPCDistance;
    FLOAT m_minCleanDist;
    FLOAT m_closeupDist;
    FLOAT m_closeupHeight;
    FLOAT m_closeupDamping;
    FLOAT m_offsetX;
    FLOAT m_speed;
    FLOAT m_limitY;
    FLOAT m_maxZ;
    FLOAT m_minStandZ;
    FLOAT m_minCrouchZ;
    INT m_offsetYaw;
    INT m_offsetPitch;
    FVector m_offsetPos;
    FRotator m_offsetRot;
    DWORD m_original : 1;
    FLOAT m_oldModeDist;
    FLOAT m_strafeOffset;
    FLOAT m_prevStrafeOffset;
    FLOAT m_endStrafeOffset;
    FLOAT m_blendStrafeOffset;
    FLOAT m_oldTargetPosZ;
    FLOAT m_rcLastStrafeLeftRatio;
    FLOAT m_rcLastStrafeRightRatio;
    FLOAT m_rcLastLeftColl;
    FLOAT m_rcLastRightColl;
    FLOAT m_rcLastUpColl;

    virtual ~AEPlayerCam() { ConditionalDestroy(); }

    UBOOL LoadCamMode(ECamMode mode);
    FString GetCamModeStringFromEnum(ECamMode mode);
    ECamMode GetCamModeEnumFromString(FString &text);
    EVolumeSize FindVolumeSize(AActor *Actor);
    void UpdateRotationForSam();
    void UpdateLocationForSamOrg();
    void UpdateLocationForSam();
    void UpdateRotationForOther(AActor *Actor);
    void UpdateLocationForOther(AActor *Actor);
    UBOOL ResetRotation();
    void UpdateView(FRotator rot, UBOOL relative);
    void ResetEffects();
    FVector CheckCollision(FVector &startPos, FVector &endPos, FVector &extent, DWORD TRACE_Flags,
        UBOOL BSPOnly, UBOOL &HitBsp);
    FLOAT LinearBias(FLOAT strenght, FLOAT cut, FLOAT slope);
    void SetMode(ECamMode newMode);
    void Shake(INT strenght, INT speed, INT fadeOut, UBOOL noRumble = 0);

    // Functions that scripts call.
    void execShake(FFrame &Stack, void *const Result);
    void execUpdateView(FFrame &Stack, void *const Result);
    void execSetMode(FFrame &Stack, void *const Result);
    void execFollowingCalcView(FFrame &Stack, void *const Result);
    void execFollowingRotation(FFrame &Stack, void *const Result);
    void execInitCameraSettings(FFrame &Stack, void *const Result);
    void execUpdateOffset(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AEPlayerCam, L"Echelon")
};

#endif // CAMPAIGN_GAME_CAMERA_PLAYER_CAM_H
