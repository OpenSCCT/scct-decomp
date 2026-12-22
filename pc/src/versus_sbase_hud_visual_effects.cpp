// versus_sbase_hud_visual_effects.cpp -- the full-screen effects of the HUD, frame by frame
#include "versus_sbase_hud_scene.h"

INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

// Actor.uc's ERenderStyle and SHud.uc's own lists.
enum { STY_Alpha = 5 };
enum { SFXA_Constant, SFXA_Linear };
enum {
    SFXT_None, SFXT_TextureColor, SFXT_CrossEye, SFXT_Smoke, SFXT_TextureColorRed,
    SFXT_TextureColorWhite, SFXT_FlashEffect, SFXT_TextureColorSleep
};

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

// Scaffolding for the link, not part of the unit.
void Driver_HudVisualEffects(Native *Natives)
{
    Natives[0] = (Native)&ASHud::execProcessSFX;
}
