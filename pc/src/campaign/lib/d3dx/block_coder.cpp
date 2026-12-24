// block_coder.cpp -- D3DX 9: blocks of sixteen colours to DXT blocks and back
//
// The names are invented where no other source is given.

#include <float.h>
#include <string.h>
#include "block_codec.h"
#include "block_tables.h"
#include "rounding.h"

// ColorBlock: two end colours of 16 bits and a code of two bits for each pixel.
struct ColorBlock {
    _WORD ends[2];
    DWORD codes;

};

// ExplicitAlphaBlock: four bits of alpha for each pixel, then the colours.
struct ExplicitAlphaBlock {
    DWORD alpha[2];
    ColorBlock color;
};

// InterpolatedAlphaBlock: two end values and a code of three bits for each pixel, then the colours.
struct InterpolatedAlphaBlock {
    BYTE ends[2];
    BYTE codes[6];
    ColorBlock color;
};

// SpreadError: hands the rounding error of a pixel on to its neighbours to the right and below.
#define SpreadError(errors, i, difference) \
    if (((i) & 3) != 3) { \
        errors[(i) + 1] += (difference) * (7.0f / 16.0f); \
    } \
    if ((i) < 12) { \
        if ((i) & 3) { \
            errors[(i) + 3] += (difference) * (3.0f / 16.0f); \
        } \
        errors[(i) + 4] += (difference) * (5.0f / 16.0f); \
        if (((i) & 3) != 3) { \
            errors[(i) + 5] += (difference) * (1.0f / 16.0f); \
        } \
    }

// AddError: a share of the rounding error of one colour to another.
#define AddError(color, difference, share) \
    color.r += (difference).r * (share); \
    color.g += (difference).g * (share); \
    color.b += (difference).b * (share)

// DecodeR5G6B5: a colour from its 16 bits.
static void DecodeR5G6B5(D3DXCOLOR *color, _WORD bits)
{
    color->r = (FLOAT)((bits >> 11) & 31) * (1.0f / 31.0f);
    color->g = (FLOAT)((bits >> 5) & 63) * (1.0f / 63.0f);
    color->b = (FLOAT)(bits & 31) * (1.0f / 31.0f);
    color->a = 1.0f;
}

// EncodeR5G6B5: the 16 bits that are nearest to a colour.
static _WORD EncodeR5G6B5(const D3DXCOLOR *color)
{
    D3DXCOLOR clamped;

    clamped.r = color->r < 0.0f ? 0.0f : color->r > 1.0f ? 1.0f : color->r;
    clamped.g = color->g < 0.0f ? 0.0f : color->g > 1.0f ? 1.0f : color->g;
    clamped.b = color->b < 0.0f ? 0.0f : color->b > 1.0f ? 1.0f : color->b;

    BeginRounding();
    _WORD bits = (_WORD)((RoundToInt(clamped.r * 31.0f + 0.5f) << 11)
        | (RoundToInt(clamped.g * 63.0f + 0.5f) << 5)
        | RoundToInt(clamped.b * 31.0f + 0.5f));
    EndRounding();
    return bits;
}

// RemovePremultipliedAlpha: divides the colours of a block by their alpha.
static HRESULT RemovePremultipliedAlpha(D3DXCOLOR *colors)
{
    for (UINT i = 0; i < 16; i++) {
        if (0.0f == colors->a) {
            colors->r = 0.0f;
            colors->g = 0.0f;
            colors->b = 0.0f;
        } else if (1.0f > colors->a) {
            FLOAT scale = 1.0f / colors->a;

            colors->r = colors->r < colors->a ? colors->r * scale : 1.0f;
            colors->g = colors->g < colors->a ? colors->g * scale : 1.0f;
            colors->b = colors->b < colors->a ? colors->b * scale : 1.0f;
        }
        colors++;
    }
    return S_OK;
}

// PremultiplyAlpha: multiplies the colours of a block by their alpha.
static HRESULT PremultiplyAlpha(D3DXCOLOR *out, const D3DXCOLOR *in)
{
    for (UINT i = 0; i < 16; i++) {
        out->r = in->r * in->a;
        out->g = in->g * in->a;
        out->b = in->b * in->a;
        out->a = in->a;
        out++;
        in++;
    }
    return S_OK;
}

// D3DXColorLerp: a colour between two others.
__forceinline D3DXCOLOR *__stdcall D3DXColorLerp(
    D3DXCOLOR *out, const D3DXCOLOR *a, const D3DXCOLOR *b, FLOAT s)
{
    out->r = a->r + s * (b->r - a->r);
    out->g = a->g + s * (b->g - a->g);
    out->b = a->b + s * (b->b - a->b);
    out->a = a->a + s * (b->a - a->a);
    return out;
}

// FitAlphaEnds: the two end values whose steps come closest to sixteen alphas.
static void FitAlphaEnds(FLOAT *start, FLOAT *end, const FLOAT *points, UINT steps)
{
    const FLOAT *startWeights = steps == 6 ? g_StartWeights6 : g_StartWeights8;
    const FLOAT *endWeights = steps == 6 ? g_EndWeights6 : g_EndWeights8;
    FLOAT x = 1.0f;
    FLOAT y = 0.0f;

    if (steps == 8) {
        for (UINT i = 0; i < 16; i++) {
            if (points[i] < x) {
                x = points[i];
            }
            if (points[i] > y) {
                y = points[i];
            }
        }
    } else {
        for (UINT i = 0; i < 16; i++) {
            if (points[i] < x && points[i] > 0.0f) {
                x = points[i];
            }
            if (points[i] > y && points[i] < 1.0f) {
                y = points[i];
            }
        }
    }

    FLOAT lastStep = (FLOAT)(steps - 1);

    BeginRounding();
    for (UINT iteration = 0; iteration < 8; iteration++) {
        if (y - x < 1.0f / 256.0f) {
            break;
        }

        FLOAT scale = lastStep / (y - x);
        FLOAT values[8];

        for (UINT step = 0; step < steps; step++) {
            values[step] = startWeights[step] * x + endWeights[step] * y;
        }
        if (steps == 6) {
            values[6] = 0.0f;
            values[7] = 1.0f;
        }

        FLOAT dx = 0.0f;
        FLOAT dy = 0.0f;
        FLOAT d2x = 0.0f;
        FLOAT d2y = 0.0f;

        for (UINT i = 0; i < 16; i++) {
            FLOAT dot = (points[i] - x) * scale;
            UINT nearest;

            if (dot <= 0.0f) {
                nearest = steps == 6 && points[i] <= x * 0.5f ? 6 : 0;
            } else if (dot >= lastStep) {
                nearest = steps == 6 && points[i] >= (y + 1.0f) * 0.5f ? 7 : steps - 1;
            } else {
                nearest = RoundToInt(dot + 0.5f);
            }

            if (nearest < steps) {
                FLOAT difference = points[i] - values[nearest];

                dx += startWeights[nearest] * difference;
                d2x += startWeights[nearest] * startWeights[nearest];
                dy += endWeights[nearest] * difference;
                d2y += endWeights[nearest] * endWeights[nearest];
            }
        }

        if (d2x > 0.0f) {
            x -= dx / d2x;
        }
        if (d2y > 0.0f) {
            y -= dy / d2y;
        }
        if (x > y) {
            FLOAT swap = x;

            x = y;
            y = swap;
        }
        if (dx * dx < 1.0f / 64.0f && dy * dy < 1.0f / 64.0f) {
            break;
        }
    }
    EndRounding();

    *start = x < 0.0f ? 0.0f : x > 1.0f ? 1.0f : x;
    *end = y < 0.0f ? 0.0f : y > 1.0f ? 1.0f : y;
}

// FitColorEnds: the two end colours whose steps come closest to sixteen colours.
static void FitColorEnds(D3DXCOLOR *start, D3DXCOLOR *end, const D3DXCOLOR *points, UINT steps)
{
    const FLOAT epsilon = (0.25f / 64.0f) * (0.25f / 64.0f);
    const FLOAT *startWeights = steps == 3 ? g_StartWeights3 : g_StartWeights4;
    const FLOAT *endWeights = steps == 3 ? g_EndWeights3 : g_EndWeights4;
    D3DXCOLOR x = g_Luminance;
    D3DXCOLOR y(0.0f, 0.0f, 0.0f, 0.0f);

    UINT i;

    for (i = 0; i < 16; i++) {
        if (points[i].r < x.r) {
            x.r = points[i].r;
        }
        if (points[i].g < x.g) {
            x.g = points[i].g;
        }
        if (points[i].b < x.b) {
            x.b = points[i].b;
        }
        if (points[i].r > y.r) {
            y.r = points[i].r;
        }
        if (points[i].g > y.g) {
            y.g = points[i].g;
        }
        if (points[i].b > y.b) {
            y.b = points[i].b;
        }
    }

    D3DXCOLOR axis;

    axis.r = y.r - x.r;
    axis.g = y.g - x.g;
    axis.b = y.b - x.b;

    FLOAT lengthSq = axis.r * axis.r + axis.g * axis.g + axis.b * axis.b;

    if (lengthSq < FLT_MIN) {
        start->r = x.r;
        start->g = x.g;
        start->b = x.b;
        end->r = y.r;
        end->g = y.g;
        end->b = y.b;
        return;
    }

    // Of the four diagonals of the box, take the one along which the colours spread most.

    FLOAT inverse = 1.0f / lengthSq;
    D3DXCOLOR direction;

    direction.r = axis.r * inverse;
    direction.g = axis.g * inverse;
    direction.b = axis.b * inverse;

    D3DXCOLOR middle;

    middle.r = (x.r + y.r) * 0.5f;
    middle.g = (x.g + y.g) * 0.5f;
    middle.b = (x.b + y.b) * 0.5f;

    FLOAT spread[4];

    spread[0] = spread[1] = spread[2] = spread[3] = 0.0f;
    for (i = 0; i < 16; i++) {
        D3DXCOLOR point;
        FLOAT f;

        point.r = (points[i].r - middle.r) * direction.r;
        point.g = (points[i].g - middle.g) * direction.g;
        point.b = (points[i].b - middle.b) * direction.b;
        f = point.r + point.g + point.b;
        spread[0] += f * f;
        f = point.r + point.g - point.b;
        spread[1] += f * f;
        f = point.r - point.g + point.b;
        spread[2] += f * f;
        f = point.r - point.g - point.b;
        spread[3] += f * f;
    }

    FLOAT most = spread[0];
    UINT diagonal = 0;

    for (UINT candidate = 1; candidate < 4; candidate++) {
        if (spread[candidate] > most) {
            most = spread[candidate];
            diagonal = candidate;
        }
    }
    if (diagonal & 2) {
        FLOAT swap = x.g;

        x.g = y.g;
        y.g = swap;
    }
    if (diagonal & 1) {
        FLOAT swap = x.b;

        x.b = y.b;
        y.b = swap;
    }

    if (lengthSq < 1.0f / 4096.0f) {
        start->r = x.r;
        start->g = x.g;
        start->b = x.b;
        end->r = y.r;
        end->g = y.g;
        end->b = y.b;
        return;
    }

    FLOAT lastStep = (FLOAT)(steps - 1);

    BeginRounding();
    for (UINT iteration = 0; iteration < 8; iteration++) {
        D3DXCOLOR values[4];

        for (UINT step = 0; step < steps; step++) {
            values[step].r = x.r * startWeights[step] + y.r * endWeights[step];
            values[step].g = x.g * startWeights[step] + y.g * endWeights[step];
            values[step].b = x.b * startWeights[step] + y.b * endWeights[step];
        }

        D3DXCOLOR direction;

        direction.r = y.r - x.r;
        direction.g = y.g - x.g;
        direction.b = y.b - x.b;

        FLOAT length = direction.r * direction.r + direction.g * direction.g
            + direction.b * direction.b;

        if (length < 1.0f / 4096.0f) {
            break;
        }

        FLOAT scale = lastStep / length;

        direction.r *= scale;
        direction.g *= scale;
        direction.b *= scale;

        D3DXCOLOR dx;
        D3DXCOLOR dy;
        FLOAT d2x;
        FLOAT d2y;

        d2x = d2y = dx.r = dx.g = dx.b = dy.r = dy.g = dy.b = 0.0f;
        for (i = 0; i < 16; i++) {
            FLOAT dot = (points[i].r - x.r) * direction.r
                + ((points[i].g - x.g) * direction.g + (points[i].b - x.b) * direction.b);
            UINT nearest;

            if (dot >= lastStep) {
                nearest = steps - 1;
            } else {
                nearest = RoundToInt(dot + 0.5f);
            }

            D3DXCOLOR difference;

            difference.r = values[nearest].r - points[i].r;
            difference.g = values[nearest].g - points[i].g;
            difference.b = values[nearest].b - points[i].b;

            FLOAT startWeight = startWeights[nearest] * (1.0f / 8.0f);
            FLOAT endWeight = endWeights[nearest] * (1.0f / 8.0f);

            d2x += startWeight * startWeights[nearest];
            dx.r += startWeight * difference.r;
            dx.g += startWeight * difference.g;
            dx.b += startWeight * difference.b;
            d2y += endWeight * endWeights[nearest];
            dy.r += endWeight * difference.r;
            dy.g += endWeight * difference.g;
            dy.b += endWeight * difference.b;
        }

        if (d2x > 0.0f) {
            FLOAT f = -1.0f / d2x;

            x.r += dx.r * f;
            x.g += dx.g * f;
            x.b += dx.b * f;
        }
        if (d2y > 0.0f) {
            FLOAT f = -1.0f / d2y;

            y.r += dy.r * f;
            y.g += dy.g * f;
            y.b += dy.b * f;
        }
        if (dx.r * dx.r < epsilon && dx.g * dx.g < epsilon && dx.b * dx.b < epsilon
            && dy.r * dy.r < epsilon && dy.g * dy.g < epsilon && dy.b * dy.b < epsilon) {
            break;
        }
    }
    EndRounding();

    start->r = x.r;
    start->g = x.g;
    start->b = x.b;
    end->r = y.r;
    end->g = y.g;
    end->b = y.b;
}

// EncodeColorBlock: the colours of a DXT block. With a colour key, pixels with little alpha become
// clear.
static HRESULT EncodeColorBlock(ColorBlock *block, const D3DXCOLOR *colors, BOOL colorKey)
{
    UINT steps;
    UINT i;

    if (colorKey) {
        UINT clear = 0;

        for (i = 0; i < 16; i++) {
            if (colors[i].a < 0.5f) {
                clear++;
            }
        }
        if (clear == 16) {
            block->ends[0] = 0x0000;
            block->ends[1] = 0xffff;
            block->codes = 0xffffffff;
            return S_OK;
        }
        steps = clear > 0 ? 3 : 4;
    } else {
        steps = 4;
    }

    D3DXCOLOR quantized[16];
    D3DXCOLOR errors[16];

    memset(errors, 0, sizeof(errors));
    BeginRounding();
    for (i = 0; i < 16; i++) {
        D3DXCOLOR color;

        color.r = colors[i].r + errors[i].r;
        color.g = colors[i].g + errors[i].g;
        color.b = colors[i].b + errors[i].b;

        D3DXCOLOR *pixel = &quantized[i];

        pixel->r = (FLOAT)RoundToInt(color.r * 31.0f + 0.5f) * (1.0f / 31.0f);
        pixel->g = (FLOAT)RoundToInt(color.g * 63.0f + 0.5f) * (1.0f / 63.0f);
        pixel->b = (FLOAT)RoundToInt(color.b * 31.0f + 0.5f) * (1.0f / 31.0f);
        pixel->a = 1.0f;

        D3DXCOLOR difference;

        difference.r = color.r - pixel->r;
        difference.g = color.g - pixel->g;
        difference.b = color.b - pixel->b;

        if ((i & 3) != 3) {
            AddError(errors[i + 1], difference, 7.0f / 16.0f);
        }
        if (i < 12) {
            if (i & 3) {
                AddError(errors[i + 3], difference, 3.0f / 16.0f);
            }
            AddError(errors[i + 4], difference, 5.0f / 16.0f);
            if ((i & 3) != 3) {
                AddError(errors[i + 5], difference, 1.0f / 16.0f);
            }
        }

        pixel->r *= g_Luminance.r;
        pixel->g *= g_Luminance.g;
        pixel->b *= g_Luminance.b;
    }
    EndRounding();

    D3DXCOLOR start;
    D3DXCOLOR end;
    D3DXCOLOR startColor;
    D3DXCOLOR endColor;

    FitColorEnds(&start, &end, quantized, steps);
    startColor.r = start.r * g_LuminanceInverse.r;
    startColor.g = start.g * g_LuminanceInverse.g;
    startColor.b = start.b * g_LuminanceInverse.b;
    endColor.r = end.r * g_LuminanceInverse.r;
    endColor.g = end.g * g_LuminanceInverse.g;
    endColor.b = end.b * g_LuminanceInverse.b;

    _WORD startBits = EncodeR5G6B5(&startColor);
    _WORD endBits = EncodeR5G6B5(&endColor);

    if (steps == 4 && startBits == endBits) {
        block->ends[0] = startBits;
        block->ends[1] = endBits;
        block->codes = 0;
        return S_OK;
    }

    DecodeR5G6B5(&startColor, startBits);
    DecodeR5G6B5(&endColor, endBits);
    start.r = startColor.r * g_Luminance.r;
    start.g = startColor.g * g_Luminance.g;
    start.b = startColor.b * g_Luminance.b;
    end.r = endColor.r * g_Luminance.r;
    end.g = endColor.g * g_Luminance.g;
    end.b = endColor.b * g_Luminance.b;

    // The order of the ends tells a decoder how many steps there are.
    D3DXCOLOR values[4];

    if ((steps == 3) == (startBits <= endBits)) {
        block->ends[0] = startBits;
        block->ends[1] = endBits;
        values[0] = start;
        values[1] = end;
    } else {
        block->ends[0] = endBits;
        block->ends[1] = startBits;
        values[0] = end;
        values[1] = start;
    }

    const UINT *stepCodes;

    if (steps == 3) {
        stepCodes = g_ColorCodes3;
        D3DXColorLerp(&values[2], &values[0], &values[1], 0.5f);
    } else {
        stepCodes = g_ColorCodes4;
        D3DXColorLerp(&values[2], &values[0], &values[1], 1.0f / 3.0f);
        D3DXColorLerp(&values[3], &values[0], &values[1], 2.0f / 3.0f);
    }

    D3DXCOLOR direction;

    direction.r = values[1].r - values[0].r;
    direction.g = values[1].g - values[0].g;
    direction.b = values[1].b - values[0].b;

    FLOAT lastStep = (FLOAT)(steps - 1);
    FLOAT scale = startBits != endBits
        ? lastStep / (direction.r * direction.r + direction.g * direction.g
            + direction.b * direction.b)
        : 0.0f;

    direction.r *= scale;
    direction.g *= scale;
    direction.b *= scale;

    DWORD codes = 0;

    memset(errors, 0, sizeof(errors));
    BeginRounding();
    for (i = 0; i < 16; i++) {
        if (steps == 3 && colors[i].a < 0.5f) {
            codes = (3 << 30) | (codes >> 2);
        } else {
            D3DXCOLOR color;

            color.r = colors[i].r * g_Luminance.r + errors[i].r;
            color.g = colors[i].g * g_Luminance.g + errors[i].g;
            color.b = colors[i].b * g_Luminance.b + errors[i].b;

            FLOAT dot = (color.r - values[0].r) * direction.r
                + (color.g - values[0].g) * direction.g + (color.b - values[0].b) * direction.b;

            UINT code;

            if (dot <= 0.0f) {
                code = 0;
            } else if (dot >= lastStep) {
                code = 1;
            } else {
                code = stepCodes[RoundToInt(dot + 0.5f)];
            }
            codes = (code << 30) | (codes >> 2);

            D3DXCOLOR difference;

            difference.r = quantized[i].a * (color.r - values[code].r);
            difference.g = quantized[i].a * (color.g - values[code].g);
            difference.b = quantized[i].a * (color.b - values[code].b);

            if ((i & 3) != 3) {
                AddError(errors[i + 1], difference, 7.0f / 16.0f);
            }
            if (i < 12) {
                if (i & 3) {
                    AddError(errors[i + 3], difference, 3.0f / 16.0f);
                }
                AddError(errors[i + 4], difference, 5.0f / 16.0f);
                if ((i & 3) != 3) {
                    AddError(errors[i + 5], difference, 1.0f / 16.0f);
                }
            }
        }
    }
    EndRounding();
    block->codes = codes;
    return S_OK;
}

// DecodeBlockDXT1: sixteen colours from a DXT1 block.
HRESULT __stdcall DecodeBlockDXT1(D3DXCOLOR *colors, const BYTE *data)
{
    const ColorBlock *block = (const ColorBlock *)data;
    D3DXCOLOR values[4];

    DecodeR5G6B5(&values[0], block->ends[0]);
    DecodeR5G6B5(&values[1], block->ends[1]);
    if (block->ends[0] <= block->ends[1]) {
        D3DXColorLerp(&values[2], &values[0], &values[1], 0.5f);
        values[3] = D3DXCOLOR(0.0f, 0.0f, 0.0f, 0.0f);
    } else {
        D3DXColorLerp(&values[2], &values[0], &values[1], 1.0f / 3.0f);
        D3DXColorLerp(&values[3], &values[0], &values[1], 2.0f / 3.0f);
    }

    DWORD codes = block->codes;

    for (UINT i = 0; i < 16; i++, codes >>= 2) {
        colors[i] = values[codes & 3];
    }
    return S_OK;
}

// DecodeBlockDXT3: sixteen colours from a DXT3 block.
HRESULT __stdcall DecodeBlockDXT3(D3DXCOLOR *colors, const BYTE *data)
{
    const ExplicitAlphaBlock *block = (const ExplicitAlphaBlock *)data;

    HRESULT result = DecodeBlockDXT1(colors, (const BYTE *)&block->color);

    if (FAILED(result)) {
        return result;
    }

    DWORD codes = block->alpha[0];
    UINT i;

    for (i = 0; i < 8; i++) {
        colors[i].a = (FLOAT)(codes & 15) * (1.0f / 15.0f);
        codes >>= 4;
    }
    codes = block->alpha[1];
    for (; i < 16; i++) {
        colors[i].a = (FLOAT)(codes & 15) * (1.0f / 15.0f);
        codes >>= 4;
    }
    return S_OK;
}

// DecodeBlockDXT5: sixteen colours from a DXT5 block.
HRESULT __stdcall DecodeBlockDXT5(D3DXCOLOR *colors, const BYTE *data)
{
    const InterpolatedAlphaBlock *block = (const InterpolatedAlphaBlock *)data;

    HRESULT result = DecodeBlockDXT1(colors, (const BYTE *)&block->color);

    if (FAILED(result)) {
        return result;
    }

    FLOAT values[8];
    UINT i;

    FLOAT start = block->ends[0];
    FLOAT end = block->ends[1];

    values[0] = start * (1.0f / 255.0f);
    values[1] = end * (1.0f / 255.0f);
    if (block->ends[0] > block->ends[1]) {
        for (i = 1; i < 7; i++) {
            values[i + 1] = (values[0] * (7 - i) + values[1] * i) * (1.0f / 7.0f);
        }
    } else {
        for (i = 1; i < 5; i++) {
            values[i + 1] = (values[0] * (5 - i) + values[1] * i) * (1.0f / 5.0f);
        }
        values[6] = 0.0f;
        values[7] = 1.0f;
    }

    DWORD codes = block->codes[0] | (block->codes[1] << 8) | (block->codes[2] << 16);

    for (i = 0; i < 8; i++) {
        colors[i].a = values[codes & 7];
        codes >>= 3;
    }
    codes = block->codes[3] | (block->codes[4] << 8) | (block->codes[5] << 16);
    for (; i < 16; i++) {
        colors[i].a = values[codes & 7];
        codes >>= 3;
    }
    return S_OK;
}

// EncodeBlockDXT1: a DXT1 block from sixteen colours.
HRESULT __stdcall EncodeBlockDXT1(BYTE *data, const D3DXCOLOR *colors)
{
    D3DXCOLOR copies[16];
    FLOAT errors[16];

    memset(errors, 0, sizeof(errors));
    BeginRounding();
    for (UINT i = 0; i < 16; i++) {
        D3DXCOLOR *copy = &copies[i];

        copy->r = colors[i].r;
        copy->g = colors[i].g;
        copy->b = colors[i].b;

        FLOAT alpha = colors[i].a + errors[i];

        copies[i].a = (FLOAT)RoundToInt(alpha + 0.5f);

        FLOAT difference = alpha - copies[i].a;

        SpreadError(errors, i, difference)
    }
    EndRounding();

    HRESULT result = EncodeColorBlock((ColorBlock *)data, copies, 1);

    if (FAILED(result)) {
        return result;
    }
    return S_OK;
}

// EncodeBlockDXT3: a DXT3 block from sixteen colours.
HRESULT __stdcall EncodeBlockDXT3(BYTE *data, const D3DXCOLOR *colors)
{
    ExplicitAlphaBlock *block = (ExplicitAlphaBlock *)data;
    FLOAT errors[16];

    block->alpha[0] = 0;
    block->alpha[1] = 0;
    memset(errors, 0, sizeof(errors));
    BeginRounding();
    for (UINT i = 0; i < 16; i++) {
        FLOAT alpha = colors[i].a + errors[i];
        DWORD bits = RoundToInt(alpha * 15.0f + 0.5f);

        block->alpha[i >> 3] = (block->alpha[i >> 3] >> 4) | (bits << 28);

        FLOAT difference = alpha - (FLOAT)bits * (1.0f / 15.0f);

        SpreadError(errors, i, difference)
    }
    EndRounding();
    return EncodeColorBlock(&block->color, colors, 0);
}

// EncodeBlockDXT5: a DXT5 block from sixteen colours.
HRESULT __stdcall EncodeBlockDXT5(BYTE *data, const D3DXCOLOR *colors)
{
    InterpolatedAlphaBlock *block = (InterpolatedAlphaBlock *)data;
    FLOAT alphas[16];
    FLOAT errors[16];
    FLOAT least = colors[0].a;
    FLOAT most = colors[0].a;
    UINT i;

    memset(errors, 0, sizeof(errors));
    BeginRounding();
    for (i = 0; i < 16; i++) {
        FLOAT alpha = colors[i].a + errors[i];

        alphas[i] = (FLOAT)RoundToInt(alpha * 255.0f + 0.5f) * (1.0f / 255.0f);
        if (alphas[i] < least) {
            least = alphas[i];
        } else if (alphas[i] > most) {
            most = alphas[i];
        }

        FLOAT difference = alpha - alphas[i];

        SpreadError(errors, i, difference)
    }
    EndRounding();

    HRESULT result = EncodeColorBlock(&block->color, colors, 0);

    if (FAILED(result)) {
        return result;
    }
    if (1.0f == least) {
        block->ends[0] = 0xff;
        block->ends[1] = 0xff;
        memset(block->codes, 0, sizeof(block->codes));
        return S_OK;
    }

    UINT steps = 0.0f == least || 1.0f == most ? 6 : 8;
    FLOAT start;
    FLOAT end;

    FitAlphaEnds(&start, &end, alphas, steps);
    BeginRounding();
    BYTE startBits = (BYTE)RoundToInt(start * 255.0f + 0.5f);
    BYTE endBits = (BYTE)RoundToInt(end * 255.0f + 0.5f);

    EndRounding();
    start = (FLOAT)startBits * (1.0f / 255.0f);
    end = (FLOAT)endBits * (1.0f / 255.0f);
    if (steps == 8 && startBits == endBits) {
        block->ends[0] = startBits;
        block->ends[1] = endBits;
        memset(block->codes, 0, sizeof(block->codes));
        return S_OK;
    }

    FLOAT values[8];
    const UINT *stepCodes;

    if (steps == 6) {
        block->ends[0] = startBits;
        block->ends[1] = endBits;
        values[0] = start;
        values[1] = end;
        for (i = 1; i < 5; i++) {
            values[i + 1] = (values[0] * (5 - i) + values[1] * i) * (1.0f / 5.0f);
        }
        values[6] = 0.0f;
        values[7] = 1.0f;
        stepCodes = g_AlphaCodes6;
    } else {
        block->ends[0] = endBits;
        block->ends[1] = startBits;
        values[0] = end;
        values[1] = start;
        for (i = 1; i < 7; i++) {
            values[i + 1] = (values[0] * (7 - i) + values[1] * i) * (1.0f / 7.0f);
        }
        stepCodes = g_AlphaCodes8;
    }

    FLOAT lastStep = (FLOAT)(steps - 1);
    FLOAT scale = values[0] != values[1] ? lastStep / (values[1] - values[0]) : 0.0f;

    memset(errors, 0, sizeof(errors));
    BeginRounding();
    for (UINT half = 0; half < 2; half++) {
        DWORD codes = 0;
        UINT first = half * 8;
        UINT limit = first + 8;

        for (i = first; i < limit; i++) {
            FLOAT alpha = colors[i].a + errors[i];
            FLOAT dot = (alpha - values[0]) * scale;
            UINT code;

            if (dot <= 0.0f) {
                code = steps == 6 && alpha <= values[0] * 0.5f ? 6 : 0;
            } else if (dot >= lastStep) {
                code = steps == 6 && alpha >= (values[1] + 1.0f) * 0.5f ? 7 : 1;
            } else {
                code = stepCodes[RoundToInt(dot + 0.5f)];
            }
            codes = (code << 21) | (codes >> 3);

            FLOAT difference = alpha - values[code];

            SpreadError(errors, i, difference)
        }
        block->codes[half * 3] = ((BYTE *)&codes)[0];
        block->codes[half * 3 + 1] = ((BYTE *)&codes)[1];
        block->codes[half * 3 + 2] = ((BYTE *)&codes)[2];
    }
    EndRounding();
    return S_OK;
}

// DecodeBlockDXT2: a DXT3 block whose colours were multiplied by their alpha.
HRESULT __stdcall DecodeBlockDXT2(D3DXCOLOR *colors, const BYTE *data)
{
    HRESULT result = DecodeBlockDXT3(colors, data);

    if (FAILED(result)) {
        return result;
    }
    result = RemovePremultipliedAlpha(colors);
    if (FAILED(result)) {
        return result;
    }
    return S_OK;
}

// DecodeBlockDXT4: a DXT5 block whose colours were multiplied by their alpha.
HRESULT __stdcall DecodeBlockDXT4(D3DXCOLOR *colors, const BYTE *data)
{
    HRESULT result = DecodeBlockDXT5(colors, data);

    if (FAILED(result)) {
        return result;
    }
    result = RemovePremultipliedAlpha(colors);
    if (FAILED(result)) {
        return result;
    }
    return S_OK;
}

// EncodeBlockDXT2: a DXT3 block with colours multiplied by their alpha.
HRESULT __stdcall EncodeBlockDXT2(BYTE *data, const D3DXCOLOR *colors)
{
    D3DXCOLOR premultiplied[16];
    HRESULT result = PremultiplyAlpha(premultiplied, colors);

    if (FAILED(result)) {
        return result;
    }
    result = EncodeBlockDXT3(data, premultiplied);
    if (FAILED(result)) {
        return result;
    }
    return S_OK;
}

// EncodeBlockDXT4: a DXT5 block with colours multiplied by their alpha.
HRESULT __stdcall EncodeBlockDXT4(BYTE *data, const D3DXCOLOR *colors)
{
    D3DXCOLOR premultiplied[16];
    HRESULT result = PremultiplyAlpha(premultiplied, colors);

    if (FAILED(result)) {
        return result;
    }
    result = EncodeBlockDXT5(data, premultiplied);
    if (FAILED(result)) {
        return result;
    }
    return S_OK;
}
