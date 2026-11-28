#ifndef VERSUS_HUD_OBJECTIVE_TYPES_H
#define VERSUS_HUD_OBJECTIVE_TYPES_H

#include "versus_sbase_interaction_types.h"

#include "versus_hud_types.h"

struct FStackedMessage {
    FString Message;
    FLOAT StartedTime;
    INT StayInStackTime;
    BYTE prio;

    void SetMessage(const FString &NewMessage) { Message = NewMessage; }
};

// SBase.SHud registers 0x898 bytes. Its three reflected arrays occur consecutively.
class ASHud : public AHUD {
public:
    BYTE Unknown49c[0x4e8 - 0x49c];
    FStackedMessage ReticuleMessage;
    TArray<AActor *> ActorToDraw;
    TArray<class UTexRotator *> TexRotObj;
    TArray<ASAlarm *> AlarmsList;
    TArray<ASObjectiveTrigger *> ObjectivesList;
    TArray<FVector> MalfunctionGamePlayObjects;
    BYTE Unknown53c[0x54c - 0x53c];
    class ASBasePawn *P;
    BYTE Unknown550[0x57c - 0x550];
    class USound *Snd_HudPerturbation;
    BYTE Unknown580[0x5b8 - 0x580];
    FString sTutoMap;
    BYTE Unknown5c4[0x6a0 - 0x5c4];
    FVector SpotReticule;
    BYTE Unknown6ac[0x790 - 0x6ac];
    FLOAT HudPerturbationLength;
    BYTE Unknown794[0x818 - 0x794];
    INT TimeStopProj;
    BYTE Unknown81c[0x824 - 0x81c];
    INT TimeSnowToStay;
    BYTE Unknown828[0x894 - 0x828];
    BITFIELD bSplashBloodStart : 1;
    BITFIELD bProjection : 1;
    BITFIELD bNeigeDisp : 1;
    BITFIELD bDEBUGLOGFILE : 1, bReticuleFlash : 1, bSound1minute : 1, bSound30seconds : 1;
    BITFIELD bSound10seconds : 1, bComputeStrLen : 1, ShowFriendInvite : 1, bShowConnectedPlayers : 1;

    void eventStopHudPerturbation();

    UBOOL eventIsInSticky();
    INT FindActiveAlarm();
};

#endif
