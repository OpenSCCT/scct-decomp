// shud.h -- ASHud
// Member names, types and offsets are those of the script packages. So are the class sizes.
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// FindActiveAlarm, SwitchHudPart, DrawReticuleSpot, DrawEnhancedReality, DrawObjectiveMark,
// DrawObjectiveText.
#ifndef VERSUS_GAME_HUD_SHUD_H
#define VERSUS_GAME_HUD_SHUD_H

#include "../../actor/hud.h"
#include "../../core/string_no_init.h"

class ASAlarm;
class ASBasePawn;
class ASObjectiveTrigger;
class UTexRotator;

// SBase.SHud.Echo
struct FEcho {
    BYTE iType;
    FVector vLocation;
    FLOAT fDistance;
    FLOAT fDetectedTime;
    FLOAT fDrawDuration;
};

// SBase.SHud.StackedMessage
struct FStackedMessage {
    FStringNoInit Message;
    FLOAT StartedTime;
    INT StayInStackTime;
    BYTE prio;
    void SetMessage(const FString &NewMessage) { Message = NewMessage; }
};

// SBase.SHud.ObjectiveAndTriggerERState
struct FObjectiveAndTriggerERState {
    AActor *objactor;
    FLOAT referencetime;
    BYTE objvisibility;
    BYTE objtargetvisibility;
    INT iconx;
    INT icony;
};

// SBase.SHud, 0x898 bytes
class ASHud : public AHUD {
public:
    virtual ~ASHud();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void AddVisualSfx(INT Type, FLOAT StartValue, FLOAT EndValue, FLOAT Duration, INT Attenuation,
        FLOAT StartTime, FLOAT EndTime, UBOOL bDontKillAfterTimeIsOver);
    void SetHudPerturbationLength(FLOAT Length);
    void SetHudProjection(INT Splash, INT SnowToStay, INT Clean);
    INT FindActiveAlarm();
    void SwitchHudPart(INT Order);
    void DrawTargetName(UCanvas *Canvas);
    void DrawReticuleSpot(UCanvas *Canvas);
    void DrawEnhancedReality(UCanvas *Canvas);
    void DrawObjectiveMark(UCanvas *Canvas, FLOAT X, FLOAT Y, INT U, INT V, UBOOL bLocking,
        INT Distance, INT Floor, FLOAT Progress);
    void DrawObjectiveText(UCanvas *Canvas, FLOAT X, FLOAT Y, INT Percent, INT Distance,
        FLOAT Alpha, TCHAR *Text);
    void ERDrawObjectives(UCanvas *Canvas, UBOOL unk_2);
    void ERDrawMalfunctions(UCanvas *Canvas);

    // Events: each calls the script function of its name.
    void eventAddMessageToAuxiliaryStack(const FString &Message, INT Time, BYTE prio);
    void eventStopHudShutDown();
    UBOOL eventIsInCamNetwork();
    UBOOL eventIsInSticky();
    void eventStopHudPerturbation();

    // Functions that scripts call.
    void execAddAlarm(FFrame &Stack, void *const Result);
    void execAddMalfunctionGPO(FFrame &Stack, void *const Result);
    void execAddObjective(FFrame &Stack, void *const Result);
    void execAddVisualSfx(FFrame &Stack, void *const Result);
    void execBuildObjectivesAndTriggersList(FFrame &Stack, void *const Result);
    void execDrawBloodSplash(FFrame &Stack, void *const Result);
    void execDrawConnectedPlayers(FFrame &Stack, void *const Result);
    void execDrawObjectivesBinocularsAtt(FFrame &Stack, void *const Result);
    void execDrawProjection(FFrame &Stack, void *const Result);
    void execDrawTargetName(FFrame &Stack, void *const Result);
    void execHudAtt(FFrame &Stack, void *const Result);
    void execHudDef(FFrame &Stack, void *const Result);
    void execLockObjectiveBinocularsAtt(FFrame &Stack, void *const Result);
    void execProcessSFX(FFrame &Stack, void *const Result);
    void execRemoveAlarm(FFrame &Stack, void *const Result);
    void execRemoveMalfunctionGPO(FFrame &Stack, void *const Result);
    void execRemoveObjective(FFrame &Stack, void *const Result);
    void execSetHudPerturbationLength(FFrame &Stack, void *const Result);
    void execSetHudProjection(FFrame &Stack, void *const Result);
    void execSfxForceSlot(FFrame &Stack, void *const Result);

    BYTE Sfx_Type[8];
    BYTE Sfx_Evolution[8];
    TArrayNoInit<FEcho> Echos;
    TArrayNoInit<FStackedMessage> MessageStack;
    TArrayNoInit<FStackedMessage> AuxiliaryMessageStack;
    TArrayNoInit<FStackedMessage> GameMessageQueue;
    TArrayNoInit<FStackedMessage> InfoMessageStack;
    FStackedMessage ReticuleMessage;
    TArrayNoInit<AActor *> ActorToDraw;
    TArrayNoInit<UTexRotator *> TexRotObj;
    TArrayNoInit<ASAlarm *> AlarmsList;
    TArrayNoInit<ASObjectiveTrigger *> ObjectivesList;
    TArrayNoInit<FVector> MalfunctionGamePlayObjects;
    TArrayNoInit<FObjectiveAndTriggerERState> ObjectivesAndTriggersList;
    ASObjectiveTrigger *LockedObjective;
    ASBasePawn *P;
    USound *SndYouLose;
    USound *SndScoreLives;
    USound *Snd_BinocularAttLoop;
    USound *Snd_SwitchBinoculars;
    USound *Snd_BinocularAnalyzeDetect;
    USound *Snd_BinocularNoise;
    USound *Snd_BinocularAnalyzeLoop;
    USound *Snd_1MinuteLeftStory;
    USound *Snd_HudShutdown;
    USound *Snd_HiPrioAlarm;
    USound *Snd_Extinct_Splash;
    USound *Snd_HudPerturbation;
    USound *Snd_ObjectiveTaken;
    USound *Snd_ObjectiveDef;
    USound *Snd_ObjectiveAttack;
    USound *Snd_ObjectiveStop;
    USound *Snd_TeamateInSight;
    UTexture *TexBloodSplash1;
    UTexture *TexBloodSplash2;
    UTexture *Tex_All_Gadgets;
    UTexture *Tex_All_Weapons;
    UTexture *osc_EXT_conc5;
    UMaterial *osc_EXT_conc1;
    UMaterial *osc_EXT_conc2;
    UMaterial *osc_EXT_conc3;
    UMaterial *osc_EXT_conc4;
    FStringNoInit sTutoMap;
    TArrayNoInit<FString> PunkBusterTypeMessages;
    FStringNoInit MyTargetName;
    FStringNoInit BinocularsAttLock;
    FStringNoInit BinocularAttLocked;
    FStringNoInit ObjectiveSecuredSpy;
    FStringNoInit ObjectiveHackingSpy;
    FStringNoInit TextIntrusion;
    FStringNoInit DropZone;
    FStringNoInit DetectedMessage;
    FStringNoInit AreaIsolatedMessage;
    FStringNoInit MineOppositeWall;
    FStringNoInit TextMineLaunched;
    FStringNoInit TextNoiseEmitterOn;
    FStringNoInit TextNoiseEmitterOff;
    FStringNoInit TextMalfunction;
    FStringNoInit TextRebooting;
    FStringNoInit TextSleeping;
    FStringNoInit MissionFailedOrSuccessful;
    FName PreviousState;
    FVector SpotReticule;
    FLOAT Sfx_CurrentValue[8];
    FLOAT Sfx_StartTime[8];
    FLOAT Sfx_StartValue[8];
    FLOAT Sfx_EndTime[8];
    FLOAT Sfx_EndValue[8];
    FLOAT Sfx_Duration[8];
    FLOAT GameMessageStartTime;
    FLOAT GameMessageEndTime;
    FLOAT MessageMustStayTime;
    FLOAT TimeToScanName;
    FLOAT TimeToStayLock;
    FLOAT ResolutionRatioX;
    FLOAT ResolutionRatioY;
    FLOAT ClipX;
    FLOAT ClipY;
    FLOAT HudPerturbationLength;
    FLOAT HudShutDownLength;
    FLOAT TimeToBeginShutDown;
    FLOAT TimeToCloseShut;
    FLOAT AlarmHighlightTime;
    FLOAT ReticuleFlashOn;
    FLOAT ReticuleFlashOff;
    FLOAT ReticuleFlashTime;
    FLOAT BinocularSndRegular;
    FLOAT PreviousTimeSeconds;
    FLOAT fTimeBloodSplash[5];
    FLOAT ToggleFriendInviteStart;
    FLOAT fTutoMapTime;
    INT fFriendInviteDisplay;
    INT Sfx_KillAfterTimeIsOver[8];
    INT Sfx_ForcedSlot;
    INT MaxStackedMessages;
    INT GameMessageDisplayTime;
    INT AlarmListBlinkingTime;
    INT nbCarName;
    INT Apparition;
    INT Disparition;
    INT TimeBeginProj;
    INT TimeStopProj;
    INT TimeBeginClean;
    INT TimeToSplash;
    INT TimeSnowToStay;
    INT TimeToClean;
    INT ReticuleMessagePosX;
    INT ReticuleMessagePosY;
    INT iCurrentHelpScreen;
    INT PercentHealth;
    INT LenObjectiveSecuredSpy;
    INT LenObjectiveHackingSpy;
    INT LenTextSleeping;
    INT LenTextDropZone;
    INT LenTextIntrusion;
    INT iNbBloodSplash;
    INT iBloodSplashCoordsX[5];
    INT iBloodSplashCoordsY[5];
    INT iBloodSplashSize[5];
    BYTE Hud_R;
    BYTE Hud_G;
    BYTE Hud_B;
    BITFIELD bSplashBloodStart : 1;
    BITFIELD bProjection : 1;
    BITFIELD bNeigeDisp : 1;
    BITFIELD bDEBUGLOGFILE : 1;
    BITFIELD bReticuleFlash : 1;
    BITFIELD bSound1minute : 1;
    BITFIELD bSound30seconds : 1;
    BITFIELD bSound10seconds : 1;
    BITFIELD bComputeStrLen : 1;
    BITFIELD ShowFriendInvite : 1;
    BITFIELD bShowConnectedPlayers : 1;
    void DrawBloodSplash(UCanvas *Canvas);
    void HudAtt(UCanvas *Canvas);
};

#endif
