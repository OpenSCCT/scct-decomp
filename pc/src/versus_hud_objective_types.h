#ifndef VERSUS_HUD_OBJECTIVE_TYPES_H
#define VERSUS_HUD_OBJECTIVE_TYPES_H

#include "versus_sbase_interaction_types.h"

#include "versus_hud_types.h"

// SBase.SHud registers 0x898 bytes. Its three reflected arrays occur consecutively.
class ASHud : public AHUD {
public:
    BYTE Unknown49c[0x500 - 0x49c];
    TArray<AActor *> ActorToDraw;
    TArray<class UTexRotator *> TexRotObj;
    TArray<ASAlarm *> AlarmsList;
    BYTE Unknown524[0x57c - 0x524];
    class USound *Snd_HudPerturbation;
    BYTE Unknown580[0x5b8 - 0x580];
    FString sTutoMap;
    BYTE Unknown5c4[0x790 - 0x5c4];
    FLOAT HudPerturbationLength;
    BYTE Unknown794[0x818 - 0x794];
    INT TimeStopProj;
    BYTE Unknown81c[0x824 - 0x81c];
    INT TimeSnowToStay;
    BYTE Unknown828[0x894 - 0x828];
    BITFIELD bSplashBloodStart : 1;
    BITFIELD bProjection : 1;
    BITFIELD bNeigeDisp : 1;

    void eventStopHudPerturbation()
    {
        ProcessEvent(FindFunctionChecked(NAME_StopHudPerturbation, 0), 0, 0);
    }

    UBOOL eventIsInSticky();
    INT FindActiveAlarm();
};

#endif
