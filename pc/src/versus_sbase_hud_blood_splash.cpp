// versus_sbase_hud_blood_splash.cpp -- the blood that splashes on the HUD of a wounded player
#include "versus_sbase_hud_drawing_layout.h"

extern "C" __declspec(dllimport) int __cdecl rand(void);

enum { NbBloodSplashes = 5 };

// ASHud::DrawBloodSplash: places up to five splashes one after the other and fades them out
void ASHud::DrawBloodSplash(UCanvas *Canvas)
{
    if (!bSplashBloodStart || Level->TimeSeconds < fTimeBloodSplash[0] + 0.16)
        return;

    INT i;
    if (iNbBloodSplash < NbBloodSplashes)
    for (i = iNbBloodSplash; i < NbBloodSplashes; i++) {
        if (iNbBloodSplash == 0 || Level->TimeSeconds > i * 0.1 + fTimeBloodSplash[0]) {
            fTimeBloodSplash[i] = Level->TimeSeconds;
            INT Shift = rand() % 50 + 10;
            if (i & 1)
                Shift = 0;
            iBloodSplashCoordsX[i] = Shift - 60 * i + 280;
            iBloodSplashCoordsY[i] = 220 - 40 * i - Shift;
            iBloodSplashSize[i] = 20 * i + 50;
            iNbBloodSplash++;
        }
    }

    INT NbFaded = 0;
    for (i = 0; i < iNbBloodSplash; i++) {
        FLOAT Alpha = 255.0f - (Level->TimeSeconds - fTimeBloodSplash[i]) * 150.0f;
        if (Alpha < 0.0f)
            Alpha = 0.0f;
        if (Alpha < 1.0) {
            NbFaded++;
        } else {
            FColor Color(128, 128, 128, (BYTE)Alpha);
            if (i & 1)
                Canvas->DrawTile(TexBloodSplash2, iBloodSplashCoordsX[i] + Canvas->OrgX, iBloodSplashCoordsY[i] + Canvas->OrgX, iBloodSplashCoordsX[i], iBloodSplashCoordsY[i],
                                 0.0f, 0.0f, 32.0f, 32.0f, Canvas->Z, Color);
            else
                Canvas->DrawTile(TexBloodSplash1, iBloodSplashCoordsX[i] + Canvas->OrgX, iBloodSplashCoordsY[i] + Canvas->OrgX, iBloodSplashCoordsX[i], iBloodSplashCoordsY[i],
                                 0.0f, 0.0f, 128.0f, 128.0f, Canvas->Z, Color);
        }
    }
    if (NbFaded == NbBloodSplashes) {
        iNbBloodSplash = 0;
        fTimeBloodSplash[0] = 0.0f;
        bSplashBloodStart = 0;
    }
}

// ASHud::execDrawBloodSplash
void ASHud::execDrawBloodSplash(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UCanvas, Canvas);
    P_FINISH;
    DrawBloodSplash(Canvas);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_HudBloodSplash(ASHud *Hud, UCanvas *Canvas)
{
    void (ASHud::*Exec)(FFrame &, void *const) = &ASHud::execDrawBloodSplash;
    Escape(&Exec);
    Hud->DrawBloodSplash(Canvas);
}
