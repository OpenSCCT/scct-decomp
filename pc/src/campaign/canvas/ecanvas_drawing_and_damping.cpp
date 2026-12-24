// ecanvas_drawing_and_damping.cpp -- UECanvas line drawing and the damping helpers
#include "../script/script_frame.h"
#include "../math/core_math.h"
#include "../core/containers.h"
#include "ucanvas.h"
#include "../game/hud/echelon_canvas.h"
#include "../game/objects/texture_manager.h"

// UECanvas::DrawLine
void UECanvas::DrawLine(INT X, INT Y, INT XL, INT YL, const FColor &InColor, INT Alpha,
                        UETextureManager *Textures)
{
    if (!Textures)
        return;
    DrawColor.R = InColor.R;
    DrawColor.G = InColor.G;
    DrawColor.B = InColor.B;
    if (Alpha == -1)
        DrawColor.A = InColor.A;
    else
        DrawColor.A = Alpha;
    CurX = X;
    CurY = Y;
    Textures->DrawTileFromManager(this, Textures->pixel, XL, YL, 0.0f, 0.0f, 1.0f, 1.0f);
}

// DampFloat: moves Current towards Target, by Rate a second at most
FLOAT DampFloat(FLOAT Current, FLOAT Target, FLOAT Rate, FLOAT DeltaTime)
{
    FLOAT MaxDelta = Rate * DeltaTime;
    return Clamp(Target - Current, -MaxDelta, MaxDelta) + Current;
}

// DampInt: the same for a whole number
INT DampInt(INT Current, INT Target, FLOAT Rate, FLOAT DeltaTime)
{
    FLOAT MaxDelta = Rate * DeltaTime;
    return (INT)Clamp((FLOAT)Target - Current, -MaxDelta, MaxDelta) + Current;
}

// DampVec: the same for a vector, whose length is limited
FVector DampVec(const FVector &Current, const FVector &Target, FLOAT Rate, FLOAT DeltaTime)
{
    FLOAT MaxDelta = Rate * DeltaTime;
    FVector Delta = Target - Current;
    FLOAT Size = Delta.Size();
    if (Size > MaxDelta)
        Delta *= MaxDelta / Size;
    return Delta + Current;
}

// UECanvas::DrawRectangle
void UECanvas::DrawRectangle(INT X, INT Y, INT XL, INT YL, INT Thickness, const FColor &Color, INT Alpha,
                             UETextureManager *Textures)
{
    DrawLine(X, Y, XL, Thickness, Color, Alpha, Textures);
    DrawLine(X, Y + YL - Thickness, XL, Thickness, Color, Alpha, Textures);
    DrawLine(X, Y + Thickness, Thickness, YL - 2 * Thickness, Color, Alpha, Textures);
    DrawLine(X + XL - Thickness, Y + Thickness, Thickness, YL - 2 * Thickness, Color, Alpha, Textures);
}
