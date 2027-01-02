// canvas_tiles.cpp -- UCanvas: tiles and one line of text, drawn through materials of its own
#include "ucanvas.h"
#include "../actor/actor.h"
#include "../engine/editor_globals.h"
#include "../engine/global_temp_objects.h"
#include "../materials/shader_materials.h"
#include "../materials/texture_object.h"
#include "../render/canvas_batches.h"
#include "../render/render_interface.h"

extern USCX_canvas_material *GTileMaterial;     // 0x111fa4a8, made at the first tile; the name is invented
extern USCX_canvas_material *GTextMaterial;     // 0x111fa4ac, made at the first line of text; the name is invented

// UCanvas::DrawTile
//
// Draws a part of a material in the 640 by 480 pixels of the script (slot 26 of UCanvas; called by execDrawTile).
void UCanvas::DrawTile(UMaterial *Material, FLOAT X, FLOAT Y, FLOAT XL, FLOAT YL, FLOAT U, FLOAT V, FLOAT UL,
                       FLOAT VL, FLOAT Z, FPlane Color, FPlane Fog)
{
    if (!bDrawTile)
        return;
    CanvasUtil->SetViewport(Viewport, Viewport->RI);

    if (!GTileMaterial) {
        GTileMaterial = ConstructObject<USCX_canvas_material>(USCX_canvas_material::StaticClass());
        GGlobalTempObjects->GlobalObjectPtrs.AddItem((UObject **)&GTileMaterial);
        GTileMaterial->ZWrite = 0;
        GTileMaterial->ZTest = 0;
    }

    if (Cast<UTexture>(Material)) {
        UTexture *Texture;
        switch (Style) {
        case STY_Masked:
            if (CanvasUtil->Material == GTileMaterial && GTileMaterial->Base != Material)
                CanvasUtil->Flush(0);
            GTileMaterial->Base = Cast<UTexture>(Material);
            GTileMaterial->BlendingMode = 0;
            GTileMaterial->AlphaTest = 1;
            GTileMaterial->AlphaRef = 0x7f;
            break;
        case STY_Translucent:
            if (CanvasUtil->Material == GTileMaterial && GTileMaterial->Base != Material)
                CanvasUtil->Flush(0);
            GTileMaterial->Base = Cast<UTexture>(Material);
            GTileMaterial->BlendingMode = 2;
            GTileMaterial->AlphaTest = 0;
            break;
        case STY_Modulated:
            if (CanvasUtil->Material == GTileMaterial && GTileMaterial->Base != Material)
                CanvasUtil->Flush(0);
            GTileMaterial->Base = Cast<UTexture>(Material);
            GTileMaterial->BlendingMode = 3;
            GTileMaterial->AlphaTest = 0;
            break;
        case STY_Alpha:
            if (CanvasUtil->Material == GTileMaterial && GTileMaterial->Base != Material)
                CanvasUtil->Flush(0);
            GTileMaterial->Base = Cast<UTexture>(Material);
            GTileMaterial->BlendingMode = 1;
            GTileMaterial->AlphaTest = 0;
            break;
        default:
            if (CanvasUtil->Material == GTileMaterial && GTileMaterial->Base != Material)
                CanvasUtil->Flush(0);
            Texture = Cast<UTexture>(Material);
            GTileMaterial->Base = Texture;
            if (Texture->bMasked) {
                GTileMaterial->BlendingMode = 0;
                GTileMaterial->ZWrite = 1;
                GTileMaterial->ZTest = 1;
                GTileMaterial->AlphaTest = 1;
                GTileMaterial->AlphaRef = 0x7f;
            } else if (Texture->bAlphaTexture) {
                GTileMaterial->BlendingMode = 1;
                GTileMaterial->ZWrite = 1;
                GTileMaterial->ZTest = 1;
                GTileMaterial->AlphaTest = 1;
                GTileMaterial->AlphaRef = 0;
            } else {
                GTileMaterial->BlendingMode = 0;
                GTileMaterial->AlphaTest = 0;
            }
            break;
        }
    } else {
        if (CanvasUtil->Material == GTileMaterial && GTileMaterial->Base)
            CanvasUtil->Flush(0);
        GTileMaterial->Base = 0;
        GTileMaterial->BlendingMode = 0;
        GTileMaterial->AlphaTest = 0;
    }

    USCX_canvas_material *Tile = GTileMaterial;
    FLOAT SizeX = Viewport->SizeX;
    FLOAT ScreenX1 = X * SizeX * (1.f / 640.f);
    FLOAT X2 = X + XL;
    FLOAT ScreenX2 = X2 * SizeX * (1.f / 640.f);
    FLOAT SizeY = Viewport->SizeY;
    FLOAT ScreenY1 = Y * SizeY * (1.f / 480.f);
    FLOAT Y2 = Y + YL;
    FLOAT ScreenY2 = Y2 * SizeY * (1.f / 480.f);
    if (GIsEditor)
        CanvasUtil->DrawTile(X, Y, X2, Y2, U, V, U + UL, V + VL, 0.f, Tile, Color, 0);
    else
        CanvasUtil->DrawTile(ScreenX1, ScreenY1, ScreenX2, ScreenY2, U, V, U + UL, V + VL, 0.f, Tile,
                             Color, 0);
}
