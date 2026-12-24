// hud_attacker.cpp -- ASHud::execHudAtt, which draws what the attacking side's vision
// shows of the objectives

#include "hud_layout.h"

// ASHud::HudAtt: what execHudAtt runs, in line there; name taken from it
inline void ASHud::HudAtt(UCanvas *Canvas)
{
    if (LockedObjective && !LockedObjective->bActive && !LockedObjective->bLocked)
        LockedObjective = 0;
    UnkFunc_10afb090(Canvas);
    UnkFunc_10af8c00(Canvas, 1);
}

// ASHud::execHudAtt
void ASHud::execHudAtt(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UCanvas, Canvas);
    P_FINISH;

    if (EnhancedRealityLevel)
        HudAtt(Canvas);
}

// Scaffolding for the link, not part of the unit.
void RegisterNative(Native Function);
void Driver_HudAttacker() { RegisterNative((Native)&ASHud::execHudAtt); }

// The link reads the functions below as context. Other sources record them.

void DrawAt(UCanvas *Canvas, FLOAT X, FLOAT Y, FLOAT Size, INT Index);     // name invented
void ProjectPoints(FVector *Points, INT Index);     // name invented

// FAKEMATCH: the original is 0x1fb090, which draws the distance to each malfunctioning object in
// 1081 bytes; this only takes its arguments in the same places
__declspec(noinline) void ASHud::UnkFunc_10afb090(UCanvas *Canvas)
{
    if (MalfunctionGamePlayObjects.Num() > 0) {
        FVector Points[8];
        Canvas->Font = Canvas->SmallFont;
        Canvas->Style = 5;
        INT Shown = 0;
        INT Hidden = Canvas->SizeX;
        for (INT i = 0; i < MalfunctionGamePlayObjects.Num(); i++) {
            FLOAT X = MalfunctionGamePlayObjects(i).X;
            FLOAT Y = MalfunctionGamePlayObjects(i).Y;
            ProjectPoints(Points, i);
            if (X < Canvas->ClipX - 20.0f && Y < Canvas->ClipY - 20.0f) {
                Canvas->CurX = 0;
                Canvas->CurY = 0;
                DrawAt(Canvas, X, Y, Points[1].X, i);
                Canvas->CurX = X - Points[2].X;
                Canvas->CurY = Y - Points[2].Y;
                DrawAt(Canvas, X, Points[3].X, Points[3].Y, Shown);
                while (Shown < Hidden)
                    Shown = Shown * 3 + Shown / 5 + 1;
            } else {
                Hidden += i * Shown;
            }
        }
    }
}

// FAKEMATCH: the original is 0x1f8c00, a drawing function of 9345 bytes; this only takes its
// arguments in the same places
__declspec(noinline) void ASHud::UnkFunc_10af8c00(UCanvas *Canvas, UBOOL unk_2)
{
    FVector Points[8];
    ProjectPoints(Points, 1);
    for (INT i = 0; i < 8; i++)
        for (INT j = i; j < 64; j++)
            for (INT k = j; k < 32; k++)
                for (INT m = k; m < 16; m++)
                    DrawAt((UCanvas *)m, Points[i].X, j, k, i * j + k * m);
    if (unk_2)
        DrawAt(Canvas, 0, 0, 0, AlarmsList.Num());
}

// Scaffolding for the link, not part of the unit.
void Driver_HudAttackerLink(ASHud *Hud, UCanvas *Canvas)
{
    Hud->UnkFunc_10afb090(Canvas);
    Hud[1].UnkFunc_10afb090(Canvas + 1);
    Hud->UnkFunc_10af8c00(Canvas, 1);
    Hud[1].UnkFunc_10af8c00(Canvas + 1, 0);
}
