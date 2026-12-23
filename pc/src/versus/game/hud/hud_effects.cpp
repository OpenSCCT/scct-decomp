// hud_effects.cpp -- the visual effects of the head-up display and the sprites it draws for them
#include "hud_layout.h"
#include "hud_scene.h"

enum {
    SFXT_None, SFXT_TextureColor, SFXT_CrossEye, SFXT_Smoke, SFXT_TextureColorRed,
    SFXT_TextureColorWhite, SFXT_FlashEffect, SFXT_TextureColorSleep
};

INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

// Actor.uc's ERenderStyle and SHud.uc's own lists.
enum { STY_Alpha = 5 };
enum { SFXA_Constant, SFXA_Linear };

template<class T> inline T Clamp(const T X, const T Low, const T High)
{
    return X < Low ? Low : X < High ? X : High;
}

// When the HUD of a sleeping player last came on.
FLOAT SleepHudTime;                     // name invented

// How long the player lies on the ground. Name invented; the order of the addition below shows that
// the duration comes from a function.
inline FLOAT LyingOnGroundDuration(ASPlayerController *Player)
{
    return Player->fLyingOnGroundDuration;
}

// ASHud::execProcessSFX: moves every running effect to its value of this frame and draws it.
void ASHud::execProcessSFX(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UCanvas, Canvas);
    P_FINISH;

    for (INT i = 0; i < 8; i++) {
        if (!Sfx_Type[i])
            continue;
        switch (Sfx_Evolution[i]) {
        case SFXA_Constant:
            Sfx_CurrentValue[i] = Sfx_StartValue[i];
            break;
        case SFXA_Linear:
            Sfx_CurrentValue[i] = (Sfx_StartValue[i] - Sfx_EndValue[i])
                    / (Sfx_StartTime[i] - Sfx_EndTime[i])
                    * (Level->TimeSeconds - Sfx_StartTime[i])
                + Sfx_StartValue[i];
            break;
        default:
            Sfx_Type[i] = SFXT_None;
            break;
        }
        if (Sfx_StartValue[i] <= Sfx_EndValue[i])
            Sfx_CurrentValue[i] = Clamp(Sfx_CurrentValue[i], Sfx_StartValue[i], Sfx_EndValue[i]);
        else
            Sfx_CurrentValue[i] = Clamp(Sfx_CurrentValue[i], Sfx_EndValue[i], Sfx_StartValue[i]);

        ASPlayerController *PC = (ASPlayerController *)PlayerOwner;
        switch (Sfx_Type[i]) {
        case SFXT_CrossEye:
        case SFXT_Smoke:
            PC->CrossEyedFactor = Clamp(Sfx_CurrentValue[i], 0.0f, 1.0f);
            break;
        case SFXT_TextureColor:
            Canvas->Style = STY_Alpha;
            Canvas->DrawTile(Level->WhiteSquareTexture, 0, 0, Canvas->ClipX, Canvas->ClipY, 0, 0,
                             256, 256, Canvas->Z,
                             FColor(0, 0, 0, Clamp(Sfx_CurrentValue[i], 1.0f, 255.0f)));
            break;
        case SFXT_TextureColorSleep:
            Canvas->Style = STY_Alpha;
            Canvas->DrawTile(Level->WhiteSquareTexture, 0, 0, Canvas->ClipX, Canvas->ClipY, 0, 0,
                             256, 256, Canvas->Z,
                             FColor(0, 0, 0, Clamp(Sfx_CurrentValue[i], 1.0f, 255.0f)));
            if (!PC->Pawn || PC->Pawn->Health <= 0 || PC->bEndGame) {
                PC->fLyingOnGroundTime = Level->TimeSeconds - PC->fLyingOnGroundDuration - 1.0f;
                bReticuleOff = 0;
                bHideHUD = 0;
                Sfx_Type[i] = SFXT_None;
                Sfx_CurrentValue[i] = Sfx_EndValue[i];
                Sfx_KillAfterTimeIsOver[i] = 1;
                Sfx_EndTime[i] = Level->TimeSeconds - 1.0f;
                bShutDown = 0;
                return;
            }
            if (P->MyWeapon && PlayerOwner) {
                bShutDown = 1;
                FLOAT Step;
                if (!(Sfx_CurrentValue[i] < 255.0f
                      || LyingOnGroundDuration(PC) + PC->fLyingOnGroundTime
                          >= Level->TimeSeconds)) {
                    bHideHUD = 0;
                    Step = (Level->TimeSeconds - PC->fLyingOnGroundTime)
                            / PC->fLyingOnGroundDuration * 6.0f
                        + 5.0f;
                } else {
                    bHideHUD = 1;
                    Step = Sfx_CurrentValue[i] / Sfx_EndValue[i] * 9.0f;
                    if (Step > 5.0f)
                        Step = 5.0f;
                    SleepHudTime = Level->TimeSeconds;
                }
                SwitchHudPart(Step);
            }
            if (Sfx_CurrentValue[i] >= 255.0f && Sfx_Type[i]) {
                INT Width, Height;
                TCHAR Text[10];
                Canvas->DrawColor = FColor(Hud_R, Hud_G, Hud_B);
                Canvas->MedFont->GetCharSize('1', Width, Height);
                Canvas->CurX = (Canvas->SizeX - LenTextSleeping) * 0.5f;
                FLOAT LineHeight = Height;
                Canvas->CurY = Canvas->SizeY * 0.5f - LineHeight;
                Canvas->ClippedPrint(Canvas->MedFont, 1, 1, 1,
                                     *FString::Printf(L"%s", *TextSleeping));
                Canvas->CurX = (Canvas->SizeX - Width) * 0.5f;
                Canvas->CurY = Canvas->SizeY * 0.5f + LineHeight;
                appSprintf(Text, L"%i",
                           (INT)(((ASPlayerController *)PlayerOwner)->fLyingOnGroundTime
                                 + ((ASPlayerController *)PlayerOwner)->fLyingOnGroundDuration
                                 - Level->TimeSeconds));
                Canvas->ClippedPrint(Canvas->MedFont, 1, 1, 1, Text);
            } else {
                SleepHudTime = Level->TimeSeconds;
            }
            break;
        case SFXT_TextureColorRed:
            Canvas->Style = STY_Alpha;
            Canvas->DrawTile(Level->WhiteSquareTexture, 0, 0, Canvas->ClipX, Canvas->ClipY, 0, 0,
                             256, 256, Canvas->Z,
                             FColor(90, 0, 0, Clamp(Sfx_CurrentValue[i], 1.0f, 255.0f)));
            break;
        case SFXT_TextureColorWhite:
            Canvas->Style = STY_Alpha;
            Canvas->DrawTile(Level->WhiteSquareTexture, 0, 0, Canvas->ClipX, Canvas->ClipY, 0, 0,
                             256, 256, Canvas->Z,
                             FColor(128, 128, 128, Clamp(Sfx_CurrentValue[i], 1.0f, 255.0f)));
            break;
        case SFXT_FlashEffect:
            PC->RemanenceBlendFactor = Sfx_CurrentValue[i];
            break;
        }

        if (Sfx_Type[i] && Level->TimeSeconds >= Sfx_EndTime[i]
            && Sfx_KillAfterTimeIsOver[i] == 1) {
            switch (Sfx_Type[i]) {
            case SFXT_CrossEye:
                PlayerOwner->CrossEyedFactor = 0;
                break;
            case SFXT_Smoke:
                PlayerOwner->CrossEyedFactor = 0;
                break;
            case SFXT_FlashEffect:
                PlayerOwner->RemanenceBlendFactor = 0;
                break;
            }
            Sfx_Type[i] = SFXT_None;
            Sfx_CurrentValue[i] = Sfx_EndValue[i];
            Sfx_KillAfterTimeIsOver[i] = 1;
        }
    }
}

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

// Scaffolding for the link, not part of the units.
void Escape(void *);

void Driver_HudVisualEffects(Native *Natives)
{
    Natives[0] = (Native)&ASHud::execProcessSFX;
}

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
