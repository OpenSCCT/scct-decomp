// canvas_draw_string.cpp -- DrawString: one line of text with underlined keys, drawn into a canvas
#include "ucanvas.h"
#include "../core/compiled_out_check.h"
#include "../engine/editor_globals.h"
#include "../engine/global_temp_objects.h"
#include "../materials/shader_materials.h"
#include "../materials/texture_object.h"
#include "../render/canvas_batches.h"
#include "../render/render_interface.h"

extern USCX_canvas_material *GTextMaterial;     // 0x111fa4ac, made at the first line of text; the name is invented

// DrawString
//
// Draws one line of text and returns its width. A character after an ampersand is drawn, then underlined (the function
// WrappedPrint calls; name from the Versus twin FCanvasUtil::DrawString).
INT DrawString(UCanvas *Canvas, UFont *Font, INT StartX, INT StartY, const TCHAR *Text, FPlane Color, UBOOL Clip,
               UBOOL HotKeys, UBOOL Option1, UBOOL Option2)
{
    check(Canvas);
    if (!Canvas->bDrawTile)
        return 0;
    INT LineX = 0;
    UBOOL bDrawUnderline = 0;
    INT UnderlineWidth = 0;
    for (INT i = 0; Text[i]; i++) {
        UBOOL bUnderlineNext = 0;
        INT Ch = Font->RemapChar(Text[i]);
        if (HotKeys) {
            if (bDrawUnderline)
                Ch = Font->RemapChar('_');
            if (Text[i] == '&') {
                if (!Text[i + 1])
                    break;
                if (Text[i + 1] != Text[i]) {
                    bUnderlineNext = 1;
                    Ch = Font->RemapChar(Text[i + 1]);
                }
            }
        }
        INT Page = Ch / Font->CharactersPerPage;
        if (Page < Font->Pages.Num() && Font->Pages(Page).Texture) {
            FFontPage &FontPage = Font->Pages(Page);
            INT Index = Ch - Page * Font->CharactersPerPage;
            if (Index < FontPage.Characters.Num()) {
                FFontCharacter &Char = Font->Pages(Page).Characters(Index);
                INT CharWidth = bDrawUnderline ? Min(UnderlineWidth, Char.USize) : Char.USize;
                INT X = LineX + StartX;
                INT Y = StartY;
                INT U = Char.StartU;
                INT V = Char.StartV;
                INT Width = CharWidth;
                INT Height = Char.VSize;
                if (!Clip || (X + Width > 0 && X <= Canvas->ClipX && Y + Height > 0 && Y <= Canvas->ClipY)) {
                    if (Clip) {
                        if (X < 0.f) {
                            U -= X;
                            Width += X;
                            X = 0;
                        }
                        if (Y < 0.f) {
                            V -= Y;
                            Height += Y;
                            Y = 0;
                        }
                        if (X + Width > Canvas->ClipX)
                            Width = Canvas->ClipX - X;
                        if (Y + Height > Canvas->ClipY)
                            Height = Canvas->ClipY - Y;
                    }
                    if (!GTextMaterial) {
                        GTextMaterial = ConstructObject<USCX_canvas_material>(USCX_canvas_material::StaticClass());
                        GGlobalTempObjects->GlobalObjectPtrs.AddItem((UObject **)&GTextMaterial);
                        GTextMaterial->ZWrite = 0;
                        GTextMaterial->ZTest = 0;
                        GTextMaterial->BlendingMode = 1;
                        GTextMaterial->AlphaTest = 0;
                    }
                    FLOAT X1 = X + Canvas->OrgX;
                    FLOAT Y1 = Y + Canvas->OrgY;
                    UTexture *Texture = Font->Pages(Page).Texture;
                    if (Canvas->CanvasUtil->Material == GTextMaterial && GTextMaterial->Base != Texture)
                        Canvas->CanvasUtil->Flush(0);
                    GTextMaterial->Base = Texture;
                    FLOAT X2 = X1 + Width;
                    FLOAT ScreenX2 = X1 + Width;
                    FLOAT Y2 = Y1 + Height;
                    FLOAT ScreenY2 = Y1 + Height;
                    if (GIsEditor)
                        Canvas->CanvasUtil->DrawTile(X1, Y1, X2, Y2, U, V, U + Width, V + Height, 0.f, GTextMaterial,
                                                     Color, 0);
                    else
                        Canvas->CanvasUtil->DrawTile(X1, Y1, ScreenX2, ScreenY2, U, V, U + Width, V + Height, 0.f,
                                                     GTextMaterial, Color, 0);
                }
                if (bDrawUnderline)
                    CharWidth = UnderlineWidth;
                if (!bUnderlineNext)
                    LineX += (INT)(CharWidth + Canvas->SpaceX);
                else
                    UnderlineWidth = Char.USize;
                bDrawUnderline = bUnderlineNext;
            }
        }
    }
    return LineX;
}
