// versus_sbase_hud_objective_text.cpp -- the distance, the percentage and the name of an objective
#include "versus_sbase_hud_drawing_scene.h"

INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);
extern TCHAR unk_10c91d34[];    // an empty string in the writable data

// ASHud::DrawObjectiveText (name invented): the distance and the percentage take turns every two
// seconds above the mark of the objective, its text is below
void ASHud::DrawObjectiveText(UCanvas *Canvas, FLOAT X, FLOAT Y, INT Percent, INT Distance,
                              FLOAT Alpha, TCHAR *Text)
{
    Canvas->DrawColor.R = 128;
    Canvas->DrawColor.G = 128;
    Canvas->DrawColor.B = 128;
    Canvas->DrawColor.A = (BYTE)(Canvas->DrawColor.A * Alpha);
    Canvas->Font = Canvas->TinyFont;

    TCHAR Value[50];
    if (Distance >= 0 && (Percent < 0 || (INT)XLevel->TimeSeconds % 4 < 2))
        appSprintf(Value, L"%i %s", (INT)(Distance * fDistanceUnit), *StrDistanceUnit);
    else if (Percent >= 0)
        appSprintf(Value, L"%i%%", Percent);
    else
        appSprintf(Value, unk_10c91d34);

    INT XL, YL;
    UFont *Font = Canvas->Font;
    Canvas->CurX = 0.0f;
    Canvas->CurY = 0.0f;
    Canvas->WrappedPrint(0, XL, YL, Font, 1.0f, 1.0f, 0, Value);
    Canvas->CurX = X - XL * 0.5f;
    Canvas->CurY = Y - 40.0f;
    Canvas->DrawGlyphLine(Canvas->Font, 1.0f, 1.0f, (INT)Canvas->CurX, (INT)Canvas->CurY, Value, 1);
    if (Text) {
        Canvas->CurX = 0.0f;
        Canvas->CurY = 0.0f;
        Canvas->WrappedPrint(0, XL, YL, Canvas->Font, 1.0f, 1.0f, 0, Text);
        Canvas->CurX = X - XL * 0.5f;
        Canvas->CurY = Y + 20.0f;
        Canvas->DrawGlyphLine(Canvas->Font, 1.0f, 1.0f, (INT)Canvas->CurX, (INT)Canvas->CurY, Text,
                              1);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_HudObjectiveText(ASHud *Hud, UCanvas *Canvas, FLOAT X, INT Percent, TCHAR *Text)
{
    Hud->DrawObjectiveText(Canvas, X, X + 1.0f, Percent, Percent * 2, 0.5f, Text);
    Hud[1].DrawObjectiveText(Canvas + 1, X * 2.0f, X, Percent + 5, Percent, X * 3.0f, 0);
}
