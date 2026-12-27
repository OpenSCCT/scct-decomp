// hud.h -- AHUD
// Member names, types and offsets are those of the script packages. So are the class sizes.
#ifndef VERSUS_ACTOR_HUD_H
#define VERSUS_ACTOR_HUD_H

#include "actor.h"
#include "../core/string_no_init.h"

class AMotionTrackingVision;
class APlayerReplicationInfo;
class AScoreBoard;
class UCanvas;
class UFont;
class UTexture;

// Engine.HUD.ConsoleMessage
struct FConsoleMessage {
    FStringNoInit Text;
    FColor TextColor;
    FLOAT MessageLife;
    APlayerReplicationInfo *PRI;
    FName MsgType;
};

// Engine.HUD, 0x49c bytes
class AHUD : public AActor {
public:
    static void InternalConstructor(void *Mem);
    virtual ~AHUD();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Events: each calls the script function of its name.
    void eventPostRender(UCanvas *Canvas);

    // Functions that scripts call.
    void execDraw3DLine(FFrame &Stack, void *const Result);

    UTexture *SlowConnection;
    FConsoleMessage TextMessages[8];
    INT ConsoleMessageCount;
    APlayerController *PlayerOwner;
    AScoreBoard *ScoreBoard;
    AMotionTrackingVision *MyTrackingVision;
    UFont *TimerFont;
    UFont *MessageFont;
    FColor ConsoleColor;
    UTexture *Tex_BinocularA_Arrow;
    UTexture *Tex_BinocularA_All;
    UTexture *Tex_HudA_All;
    UTexture *Tex_HudD_All;
    UTexture *Tex_ER;
    FStringNoInit StrDistanceUnit;
    FLOAT TimetobeginPerturb;
    FLOAT TimeToShutGadget;
    FLOAT TimeToUnShutGadget;
    FLOAT TimeToShutLife;
    FLOAT TimeToUnShutLife;
    FLOAT LeftArrowTime;
    FLOAT RightArrowTime;
    FLOAT TopArrowTime;
    FLOAT BottomArrowTime;
    FLOAT ForwardArrowTime;
    FLOAT BackwardArrowTime;
    FLOAT LeftArrowInt;
    FLOAT RightArrowInt;
    FLOAT TopArrowInt;
    FLOAT BottomArrowInt;
    FLOAT ForwardArrowInt;
    FLOAT BackwardArrowInt;
    FLOAT BallisticValue;
    FLOAT ReticuleFlashAlpha;
    FLOAT PawnPreviousHealth;
    FLOAT fDistanceUnit;
    FLOAT ConsoleMessagePosX;
    FLOAT ConsoleMessagePosY;
    INT NbObjectives;
    INT NbObjectivesLeft;
    INT EnhancedRealityLevel;
    INT LastSwitchGadget;
    INT i;
    INT iColorFriend_R;
    INT iColorFriend_G;
    INT iColorFriend_B;
    BYTE AlphaPerturb;
    BITFIELD bPerturbation : 1;
    BITFIELD bReticuleOff : 1;
    BITFIELD bAfficheGadgetChoice : 1;
    BITFIELD bOldAfficheGadgetChoice : 1;
    BITFIELD bAMMOOff : 1;
    BITFIELD bROFOff : 1;
    BITFIELD bHideHUD : 1;
    BITFIELD bShutDown : 1;
    BITFIELD bLifeOff : 1;
    BITFIELD bGadgetOff : 1;
    BITFIELD bTimeOff : 1;
    BITFIELD bShowDebugInfo : 1;
    BITFIELD bGadgetJustSelected : 1;
    BITFIELD bMessageBeep : 1;
    BITFIELD bObjectiveIconBlink : 1;
};

#endif
