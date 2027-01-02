// echelon_canvas_methods.h -- the functions of UECanvas that its class header does not list
//
// VIEW: part of UECanvas, to be joined with echelon_canvas.h. The names are invented: retail names only the natives
// that call them.
#ifndef CAMPAIGN_GAME_HUD_ECHELON_CANVAS_METHODS_H
#define CAMPAIGN_GAME_HUD_ECHELON_CANVAS_METHODS_H

#include "../../canvas/ucanvas.h"
#include "echelon_canvas.h"

class UECanvasMethods : public UECanvas {
public:
    void DrawTileAtPen(UMaterial *Material, FLOAT XL, FLOAT YL, FLOAT U, FLOAT V, FLOAT UL, FLOAT VL);  // 0x332bc0
    void DrawPatternAtPen(UMaterial *Material, FLOAT XL, FLOAT YL, FLOAT U, FLOAT V, FLOAT UL, FLOAT VL);  // 0x332db0
    const TCHAR *LocalizeHud(const TCHAR *Key);                                             // 0x3321c0
    INT GetNbLines(const TCHAR *Text, FLOAT fScale);                                        // 0x3331f0
    FString GetLine(const TCHAR *Text, INT iLine, FLOAT fScale);                            // 0x333780
    void DrawAlignedText(const TCHAR *Text, ETextAligned eAligned, FLOAT fScale, FLOAT fSpacing);  // 0x333a40
    void DrawScaledText(const TCHAR *Text, UBOOL, UBOOL CarriageReturn, FLOAT ScaleX, FLOAT ScaleY);       // 0x334a00
};

#endif // CAMPAIGN_GAME_HUD_ECHELON_CANVAS_METHODS_H
