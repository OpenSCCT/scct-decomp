// shader_bitmap.cpp -- the bitmap that stands for a shader
#include "../object/class.h"
#include "material.h"
#include "textures.h"

// UShader::GetSimpleBitmap: the bitmap that stands for the shader, or 0 when one is not enough. Vtable slot 27; the
// name is invented.
UBitmapMaterial *UShader::GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSidedOut, UBOOL &Masked,
                                          BYTE &AlphaRef, UBOOL &Blended)
{
    if (Specular || SpecularityMask || SelfIlluminationMask || Detail || (SelfIllumination && Diffuse))
        return 0;
    if (SelfIllumination) {
        if (Opacity && Opacity != SelfIllumination)
            return 0;
    } else {
        if (Opacity && Opacity != Diffuse)
            return 0;
    }
    if (OutputBlending == 1 && !Masked) {
        Masked = 1;
        AlphaRef = 127;
    }
    if (TwoSided)
        TwoSidedOut = 1;
    if (Opacity && OutputBlending == 0) {
        if (!Masked) {
            Masked = 1;
            AlphaRef = 0;
        }
        if (OutputBlending == 0)
            Blended = 1;
    }
    if (SelfIllumination) {
        Unlit = 1;
        return Cast<UBitmapMaterial>(SelfIllumination);
    }
    return Cast<UBitmapMaterial>(Diffuse);
}
