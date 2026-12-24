// hud_objectives_link.cpp -- the drawing function of the objectives as context for
// ASHud::DrawEnhancedReality
#define VERSUS_MATRIX_TRANSFORM_VECTOR_CALLED   // retail calls the copy out of line
#include "hud_drawing_layout.h"

void DrawAt(UCanvas *Canvas, FLOAT X, FLOAT Y, FLOAT Size, INT Index);     // name invented
void ProjectPoints(FVector *Points, INT Index);     // name invented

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
void Driver_HudObjectivesLink(ASHud *Hud, UCanvas *Canvas)
{
    Hud->UnkFunc_10af8c00(Canvas, 1);
    Hud[1].UnkFunc_10af8c00(Canvas + 1, 0);
}
