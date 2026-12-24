// echelon_game_info.h -- AEchelonGameInfo
#ifndef CAMPAIGN_GAME_MISSION_ECHELON_GAME_INFO_H
#define CAMPAIGN_GAME_MISSION_ECHELON_GAME_INFO_H

#include "../../engine/game_info_class.h"
#include "../echelon_enums.h"
#include "../event_names.h"

class APlayerController;
class AEPlayerController;
class AEVariable;
class AEchelonLevelInfo;

// Echelon.EchelonGameInfo: 0x454 bytes, 167 virtual functions
class AEchelonGameInfo : public AGameInfo {
public:
    AEchelonLevelInfo *ELevel;
    AEPlayerController *pPlayer;
    AEPlayerController *pRemotePlayer;
    AEVariable *VarObject;
    INT NumVisChecks;
    INT HUD_OFFSET_X;
    INT HUD_OFFSET_Y;
    DWORD bDemoMode : 1;
    DWORD bNoGore : 1;
    DWORD bNoSamLookAt : 1;
    DWORD b_friendlyFire : 1;
    FStringNoInit DemoMap;
    FStringNoInit TrainingMap;
    DWORD m_bEnableFlashlightToAll : 1;
    DWORD m_bAlwaysPlayHurtAnim : 1;
    DWORD m_bRemoveSpecificAnims : 1;
    DWORD bStartGame : 1;
    FLOAT m_minInterpolSpeed;
    FLOAT m_grabbingDelay;
    FLOAT m_blinkDelay;
    FLOAT m_forwardGentle;
    FLOAT m_forwardFull;
    FLOAT m_moveBackwardThreshold;
    FLOAT m_backwardGentle;
    FLOAT m_backwardFull;
    FLOAT m_rightGentle;
    FLOAT m_rightFull;
    FLOAT m_leftGentle;
    FLOAT m_leftFull;
    FLOAT m_minForce;
    FLOAT m_gentleForce;
    FLOAT m_fullForce;
    FLOAT m_inAirAccel;
    FLOAT m_onGroundAccel;
    FLOAT m_RollSpeed;
    FLOAT m_walkBias;
    FLOAT m_PlayerJoggingThreshold;
    FLOAT m_JumpOutSpeed;
    FLOAT m_LGShimmySpeed;
    FLOAT m_LGSpeedThreshold;
    FLOAT m_LGMinLength;
    FLOAT m_LGMaxGrabbingSpeed;
    FLOAT m_LGMinGrabbingSpeed;
    FLOAT m_LGMaxGrabbingAngle;
    FLOAT m_LGMaxGrabbingDistance;
    FLOAT m_HOHForwardSpeed;
    FLOAT m_HOHMinLength;
    FLOAT m_HOHMaxGrabbingSpeed;
    FLOAT m_HOHMinGrabbingSpeed;
    FLOAT m_HOHMaxGrabbingDistance;
    FLOAT m_HOHFeetUpGap;
    FLOAT m_HOHFeetUpColHoriOffset;
    FLOAT m_HOHFeetUpColVertOffset;
    FLOAT m_HOHFeetUpMoveSpeed;
    FLOAT m_HOHFeetUpColHeight;
    FLOAT m_NLUpwardSpeed;
    FLOAT m_NLDownwardSpeed;
    FLOAT m_NLStepSize;
    FLOAT m_NLSlideDownMaxSpeed;
    FLOAT m_NLSlideDownMinSpeed;
    FLOAT m_NLSlideDownInertia;
    FLOAT m_NLMaxGrabbingAngle;
    FLOAT m_NLMaxGrabbingAngleTop;
    FLOAT m_NLMaxGrabbingDistance;
    FLOAT m_NLMaxGrabbingSpeed;
    FLOAT m_NLMinGrabbingSpeed;
    FLOAT m_PUpwardSpeed;
    FLOAT m_PDownwardSpeed;
    FLOAT m_PSlideDownMaxSpeed;
    FLOAT m_PSlideDownMinSpeed;
    FLOAT m_PSlideDownInertia;
    FLOAT m_PMaxGrabbingAngle;
    FLOAT m_PMaxGrabbingAngleTop;
    FLOAT m_PMaxGrabbingDistance;
    FLOAT m_PMaxGrabbingSpeed;
    FLOAT m_PMinGrabbingSpeed;
    FLOAT m_ZLSlideDownMaxSpeed;
    FLOAT m_ZLSlideDownMinSpeed;
    FLOAT m_ZLSlideDownInertia;
    FLOAT m_ZLMaxGrabbingDistance;
    FLOAT m_ZLMaxGrabbingSpeed;
    FLOAT m_ZLMinGrabbingSpeed;
    FLOAT m_FMaxGrabbingSpeed;
    FLOAT m_FMinGrabbingSpeed;
    FLOAT MinBeforeDamage;
    FLOAT MaxBeforeDeath;
    FLOAT NPCCushionDivider;
    DWORD matchStarted : 1;

    virtual ~AEchelonGameInfo() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual AEVariable *GetGameVarObject() { return VarObject; }

    static eKEY_BIND GetKeyBinding(const TCHAR *Key);
    static FString GetStringBinding(eKEY_BIND Key);

    // Functions that scripts call.
    void execAddPlayerInZones(FFrame &Stack, void *const Result);
    void execGetKeyBinding(FFrame &Stack, void *const Result);
    void execGetStringBinding(FFrame &Stack, void *const Result);

    // Events that the scripts define.
    void eventSetup(INT playerID, APlayerController *NewPlayer)
    {
        struct {
            INT playerID;
            APlayerController *NewPlayer;
        } Parms;
        Parms.playerID = playerID;
        Parms.NewPlayer = NewPlayer;
        ProcessEvent(FindFunctionChecked(ECHELON_Setup), &Parms);
    }

    DECLARE_LAZY_CLASS_IN(AEchelonGameInfo, L"Echelon")
};

#endif // CAMPAIGN_GAME_MISSION_ECHELON_GAME_INFO_H
