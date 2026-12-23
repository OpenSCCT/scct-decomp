// hud_objective_mark.cpp -- the frame that the HUD draws around an objective
#define VERSUS_MATRIX_TRANSFORM_VECTOR_CALLED   // retail calls the copy out of line
#include "hud_drawing_scene.h"

// ASHud::DrawObjectiveMark (name invented): the sign of the objective, its floor mark and the
// corners that close in while it is being taken
void ASHud::DrawObjectiveMark(UCanvas *Canvas, FLOAT X, FLOAT Y, INT U, INT V, UBOOL bLocking,
                              INT Distance, INT Floor, FLOAT Progress)
{
    FLOAT Scale = Clamp((3000.0f - Distance) * 0.0006f, 0.8f, 1.5f);
    BYTE Alpha = Canvas->DrawColor.A;
    if (Progress > 0.0f) {
        Canvas->DrawColor.A = (BYTE)(Canvas->DrawColor.A * Progress);
        Canvas->DrawTile(Tex_ER, X - Scale * 15.0f, Y - Scale * 15.0f, Scale * 30.0f, Scale * 30.0f,
                         (FLOAT)(U + 1), (FLOAT)(V + 1), 30.0f, 30.0f, 1.0f, Canvas->DrawColor);
    }
    Canvas->DrawColor.R = 128;
    Canvas->DrawColor.G = 128;
    Canvas->DrawColor.B = 128;
    Canvas->DrawColor.A = Alpha;
    if (Floor) {
        Canvas->DrawTile(Tex_ER, X - Scale * 8.0f, Y - (Progress * 9.0f + 16.0f) * Floor * Scale,
                         Scale * 16.0f, Scale * Floor * 16.0f, 104.0f, 104.0f, 16.0f, 16.0f, 1.0f,
                         Canvas->DrawColor);
    }

    if (!bLocking) {
        Canvas->DrawTile(Tex_ER, X + (Progress * 9.0f + 4.0f) * Scale,
                         Y - (Progress * 9.0f + 11.0f) * Scale,
                         Scale * 7.0f, Scale * 7.0f, 121.0f, 96.0f, 7.0f, 7.0f,
                         1.0f, Canvas->DrawColor);
        Canvas->DrawTile(Tex_ER, X - (Progress * 9.0f + 11.0f) * Scale,
                         Y + (Progress * 9.0f + 4.0f) * Scale,
                         Scale * 7.0f, Scale * 7.0f, 96.0f, 121.0f, 7.0f, 7.0f,
                         1.0f, Canvas->DrawColor);
    } else if (Progress < 1.0f) {
        Canvas->DrawTile(Tex_ER, X - (Progress * 9.0f + 11.0f) * Scale,
                         Y - (Progress * 9.0f + 11.0f) * Scale,
                         Scale * 7.0f, Scale * 7.0f, 96.0f, 96.0f, 7.0f, 7.0f,
                         1.0f, Canvas->DrawColor);
        Canvas->DrawTile(Tex_ER, X + (Progress * 9.0f + 4.0f) * Scale,
                         Y + (Progress * 9.0f + 4.0f) * Scale,
                         Scale * 7.0f, Scale * 7.0f, 121.0f, 121.0f, 7.0f, 7.0f,
                         1.0f, Canvas->DrawColor);
        Canvas->DrawTile(Tex_ER, X + (Progress * 9.0f + 4.0f) * Scale,
                         Y - (Progress * 9.0f + 11.0f) * Scale,
                         Scale * 7.0f, Scale * 7.0f, 121.0f, 96.0f, 7.0f, 7.0f,
                         1.0f, Canvas->DrawColor);
        Canvas->DrawTile(Tex_ER, X - (Progress * 9.0f + 11.0f) * Scale,
                         Y + (Progress * 9.0f + 4.0f) * Scale,
                         Scale * 7.0f, Scale * 7.0f, 96.0f, 121.0f, 7.0f, 7.0f,
                         1.0f, Canvas->DrawColor);
    } else {
        DOUBLE Time = XLevel->TimeSeconds;
        if (Time - (INT)Time > 0.5) {
            Canvas->DrawTile(Tex_ER, X - Scale * 13.0f, Y - Scale * 13.0f,
                             Scale * 7.0f, Scale * 7.0f, 96.0f, 96.0f, 7.0f, 7.0f,
                             1.0f, Canvas->DrawColor);
            Canvas->DrawTile(Tex_ER, X + Scale * 6.0f, Y + Scale * 6.0f,
                             Scale * 7.0f, Scale * 7.0f, 121.0f, 121.0f, 7.0f, 7.0f,
                             1.0f, Canvas->DrawColor);
            Canvas->DrawTile(Tex_ER, X + Scale * 6.0f, Y - Scale * 13.0f,
                             Scale * 7.0f, Scale * 7.0f, 121.0f, 96.0f, 7.0f, 7.0f,
                             1.0f, Canvas->DrawColor);
            Canvas->DrawTile(Tex_ER, X - Scale * 13.0f, Y + Scale * 6.0f,
                             Scale * 7.0f, Scale * 7.0f, 96.0f, 121.0f, 7.0f, 7.0f,
                             1.0f, Canvas->DrawColor);
        } else {
            Canvas->DrawTile(Tex_ER, X - Scale * 20.0f, Y - Scale * 20.0f,
                             Scale * 7.0f, Scale * 7.0f, 96.0f, 96.0f, 7.0f, 7.0f,
                             1.0f, Canvas->DrawColor);
            Canvas->DrawTile(Tex_ER, X + Scale * 13.0f, Y + Scale * 13.0f,
                             Scale * 7.0f, Scale * 7.0f, 121.0f, 121.0f, 7.0f, 7.0f,
                             1.0f, Canvas->DrawColor);
            Canvas->DrawTile(Tex_ER, X + Scale * 13.0f, Y - Scale * 20.0f,
                             Scale * 7.0f, Scale * 7.0f, 121.0f, 96.0f, 7.0f, 7.0f,
                             1.0f, Canvas->DrawColor);
            Canvas->DrawTile(Tex_ER, X - Scale * 20.0f, Y + Scale * 13.0f,
                             Scale * 7.0f, Scale * 7.0f, 96.0f, 121.0f, 7.0f, 7.0f,
                             1.0f, Canvas->DrawColor);
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_HudObjectiveMark(ASHud *Hud, UCanvas *Canvas, FLOAT X, INT U)
{
    Hud->DrawObjectiveMark(Canvas, X, X + 1.0f, U, U + 32, 1, U * 2, 1, 0.5f);
    Hud[1].DrawObjectiveMark(Canvas + 1, X * 2.0f, X, U + 5, U, 0, U * 3, U, X * 3.0f);
}
