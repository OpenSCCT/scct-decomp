// versus_canvas_button_texture.h -- UCanvas: the texture with the pictures of controller buttons
#ifndef VERSUS_CANVAS_BUTTON_TEXTURE_H
#define VERSUS_CANVAS_BUTTON_TEXTURE_H

#include "versus_canvas_glyph_tile.h"

class UTexture {
public:
    static UClass PrivateStaticClass;
};

extern FColor GWhiteColor;      // 0x10c73cbc, name invented

// The texture SHudTextures.HUD_optimize.MN_boutons. Name invented: every caller expands it.
__forceinline UMaterial *LoadButtonTexture()
{
    return (UMaterial *)UObject::StaticLoadObject(&UTexture::PrivateStaticClass, 0,
        NAME_SHudTextures, NAME_HUD_optimize, NAME_MN_boutons, 0, 2, 0);
}

inline FLOAT RoundPixel(FLOAT Value) { return floor(Value + 0.5f); }

// Places a button picture on whole pixels. Name invented: every caller expands it.
#define DRAW_BUTTON(X, Y, XL, YL, U, V, UL, VL, Color) \
    DrawTile(Buttons, (INT)RoundPixel(X), (INT)RoundPixel(Y), XL, YL, U, V, UL, VL, 0.f, Color)

#endif
