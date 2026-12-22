// versus_sbase_hud_effects.cpp -- the visual effects, the splash on the view and the interference
// of the head-up display
#include "versus_sbase_hud_layout.h"

enum {
    SFXT_None, SFXT_TextureColor, SFXT_CrossEye, SFXT_Smoke, SFXT_TextureColorRed,
    SFXT_TextureColorWhite, SFXT_FlashEffect, SFXT_TextureColorSleep
};
enum { SFX_NbSlots = 8 };
enum { SPAWNOFFENSE, SPAWNDEFENSE };

// Rendering modes of the special visions; the names are invented.
enum { REN_Vision37 = 37, REN_Vision38 = 38 };

// ASHud::AddVisualSfx: starts an effect in the forced slot or in the first free one. A start value
// of -10000 goes on from the current value.
void ASHud::AddVisualSfx(INT Type, FLOAT StartValue, FLOAT EndValue, FLOAT Duration,
                         INT Attenuation, FLOAT StartTime, FLOAT EndTime,
                         UBOOL bDontKillAfterTimeIsOver)
{
    INT Slot = Sfx_ForcedSlot;
    if (Slot != -1) {
        Sfx_ForcedSlot = -1;
        switch (Sfx_Type[Slot]) {
        case SFXT_Smoke:
            if (Type == SFXT_Smoke)
                break;
        case SFXT_CrossEye:
            PlayerOwner->CrossEyedFactor = 0.0f;
            break;
        case SFXT_FlashEffect:
            PlayerOwner->RemanenceBlendFactor = 0.0f;
            break;
        }
    } else {
        for (Slot = 0; Slot < SFX_NbSlots; Slot++)
            if (Sfx_Type[Slot] == SFXT_None
                || Sfx_Type[Slot] == SFXT_FlashEffect && Type == SFXT_FlashEffect)
                break;
    }
    if (Slot >= SFX_NbSlots)
        return;

    Sfx_KillAfterTimeIsOver[Slot] = !bDontKillAfterTimeIsOver;
    if (StartTime == 0.0f)
        Sfx_StartTime[Slot] = Level->TimeSeconds;
    else
        Sfx_StartTime[Slot] = StartTime;
    if (Duration == 0.0f) {
        if (EndTime != 0.0f)
            Sfx_Duration[Slot] = EndTime - Sfx_StartTime[Slot];
        else
            Sfx_Duration[Slot] = 5.0f;
    } else {
        Sfx_Duration[Slot] = Duration;
    }
    if (Sfx_Type[Slot] == SFXT_TextureColorSleep) {
        bReticuleOff = 0;
        bHideHUD = 0;
        bShutDown = 0;
        bTimeOff = 0;
        if (bGadgetOff) {
            TimeToUnShutGadget = Level->TimeSeconds;
            bGadgetOff = 0;
        }
        if (bLifeOff) {
            TimeToUnShutLife = Level->TimeSeconds;
            bLifeOff = 0;
        }
        bAMMOOff = 0;
        bROFOff = 0;
    }
    Sfx_EndTime[Slot] = Sfx_Duration[Slot] + Sfx_StartTime[Slot];
    Sfx_Evolution[Slot] = Attenuation;
    Sfx_Type[Slot] = Type;
    if (StartValue == -10000.0f) {
        Sfx_StartValue[Slot] = Sfx_CurrentValue[Slot];
        Sfx_EndValue[Slot] = EndValue;
    } else {
        Sfx_StartValue[Slot] = StartValue;
        Sfx_EndValue[Slot] = EndValue;
    }
}

// ASHud::SetHudPerturbationLength: interference on a mercenary's display; one that is already
// running is made longer.
void ASHud::SetHudPerturbationLength(FLOAT Length)
{
    P = (ASBasePawn *)PlayerOwner->ViewTarget;
    if (P && P->SPawnType == SPAWNDEFENSE) {
        if (!bPerturbation) {
            HudPerturbationLength = Length;
            TimetobeginPerturb = Level->TimeSeconds;
            bPerturbation = 1;
        } else {
            HudPerturbationLength = Level->TimeSeconds - TimetobeginPerturb + Length;
        }
    }
}

// ASHud::execAddVisualSfx
void ASHud::execAddVisualSfx(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE(Type);
    P_GET_FLOAT(StartValue);
    P_GET_FLOAT(EndValue);
    P_GET_FLOAT(Duration);
    P_GET_BYTE(Attenuation);
    P_GET_FLOAT(StartTime);
    P_GET_FLOAT(EndTime);
    P_GET_UBOOL(bDontKillAfterTimeIsOver);
    P_FINISH;

    AddVisualSfx(Type, StartValue, EndValue, Duration, Attenuation, StartTime, EndTime,
                 bDontKillAfterTimeIsOver);
}

// ASHud::SetHudProjection: something splashes onto a mercenary's visor.
void ASHud::SetHudProjection(INT Splash, INT SnowToStay, INT Clean)
{
    if (P->SPawnType == SPAWNDEFENSE) {
        TimeToSplash = Splash;
        TimeSnowToStay = SnowToStay;
        TimeToClean = Clean;
        if (TimeBeginProj)
            TimeBeginProj = Level->TimeSeconds;
        if (bNeigeDisp) {
            TimeBeginClean = 0;
            Disparition = 0;
            TimeStopProj = Level->TimeSeconds;
        } else {
            bProjection = 1;
        }
    }
}

// ASHud::execSetHudProjection
void ASHud::execSetHudProjection(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Splash);
    P_GET_INT(SnowToStay);
    P_GET_INT(Clean);
    P_FINISH;

    SetHudProjection(Splash, SnowToStay, Clean);
}

// ASHud::execDrawProjection: moves the splash on, a tenth of a second for each step.
void ASHud::execDrawProjection(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UCanvas, Canvas);
    P_FINISH;

    if (bProjection) {
        if (PlayerOwner->RendMap != REN_Vision37 && PlayerOwner->RendMap != REN_Vision38) {
            INT Steps = TimeToSplash * 10.0f;
            if (!Apparition && GetLevel()->Engine->Audio)
                GetLevel()->Engine->Audio->PlaySound(this, 1, Snd_Extinct_Splash, Location, 1.0f,
                                                     100.0f, 1.0f, 0, 0, 0, -1);
            if (Apparition * 0.1f + TimeBeginProj < Level->TimeSeconds)
                Apparition++;
            if (Apparition >= Steps) {
                TimeStopProj = Level->TimeSeconds;
                bProjection = 0;
                bNeigeDisp = 1;
            }
        } else if (TimeBeginProj) {
            TimeBeginProj = Level->TimeSeconds;
        }
    } else if (bNeigeDisp) {
        INT Steps = TimeToClean * 10.0f;
        if (TimeSnowToStay + TimeStopProj < Level->TimeSeconds) {
            if (!TimeBeginClean)
                TimeBeginClean = Level->TimeSeconds;
            if (Disparition * 0.1f + TimeBeginClean < Level->TimeSeconds)
                Disparition++;
        }
        if (Disparition >= Steps) {
            TimeBeginClean = 0;
            Apparition = 0;
            Disparition = 0;
            bProjection = 0;
            bNeigeDisp = 0;
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_HudEffects(Native *Natives, ASHud *Hud, ASHud *Other)
{
    Escape(GNatives);
    Natives[0] = (Native)&ASHud::execAddVisualSfx;
    Natives[1] = (Native)&ASHud::execSetHudProjection;
    Natives[2] = (Native)&ASHud::execDrawProjection;
    Hud->SetHudPerturbationLength(1.0f);
    Other->SetHudPerturbationLength(2.0f);
    Hud->SetHudProjection(1, 2, 3);
    void (ASHud::*Fn)(INT, FLOAT, FLOAT, FLOAT, INT, FLOAT, FLOAT, UBOOL) = &ASHud::AddVisualSfx;
    Escape(&Fn);
}
