// math_effects.cpp -- D3DX 9: colours and reflection (d3dxmath.obj)

#include <float.h>
#include <math.h>
#include "math_types.h"

extern "C" {

// D3DXColorAdjustSaturation: a colour between its own grey and itself.
D3DXCOLOR *__stdcall D3DXColorAdjustSaturation(
    D3DXCOLOR *out, const D3DXCOLOR *color, FLOAT saturation)
{
    FLOAT grey = color->r * 0.2125f + color->g * 0.7154f + color->b * 0.0721f;

    out->r = grey + saturation * (color->r - grey);
    out->g = grey + saturation * (color->g - grey);
    out->b = grey + saturation * (color->b - grey);
    out->a = color->a;
    return out;
}

// D3DXColorAdjustContrast: a colour between medium grey and itself.
D3DXCOLOR *__stdcall D3DXColorAdjustContrast(
    D3DXCOLOR *out, const D3DXCOLOR *color, FLOAT contrast)
{
    out->r = 0.5f + contrast * (color->r - 0.5f);
    out->g = 0.5f + contrast * (color->g - 0.5f);
    out->b = 0.5f + contrast * (color->b - 0.5f);
    out->a = color->a;
    return out;
}

// D3DXFresnelTerm: the share of light that a surface reflects at an angle, for an index of refraction.
FLOAT __stdcall D3DXFresnelTerm(FLOAT cosine, FLOAT index)
{
    if (cosine < FLT_MIN) {
        return 1.0f;
    }

    FLOAT cosineSq = cosine * cosine;
    FLOAT sineSq = 1.0f - cosineSq;
    FLOAT rootSq = fabsf(index * index - sineSq);
    FLOAT product = sqrtf(rootSq) * cosine;
    FLOAT twice = product + product;
    FLOAT sum = rootSq + cosineSq;
    FLOAT ratio = (product - sineSq) / (product + sineSq);
    FLOAT reflected = (sum - twice) * 0.5f / (sum + twice) * (ratio * ratio + 1.0f);

    return 1.0f < reflected ? 1.0f : 0.0f > reflected ? 0.0f : reflected;
}

} // extern "C"
