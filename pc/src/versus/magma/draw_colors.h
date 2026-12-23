// draw_colors.h -- the state color of a keyframe as four numbers
#ifndef VERSUS_MAGMA_DRAW_COLORS_H
#define VERSUS_MAGMA_DRAW_COLORS_H

#include "draw_state.h"

// FMagmaColor::FMagmaColor: splits a packed color, lowest byte blue. The program keeps the copy
// at 0x154290.
inline FMagmaColor::FMagmaColor(DWORD Color)
{
    const FLOAT Scale = 1.0f / 255.0f;
    B = (FLOAT)(Color & 0xff) * Scale;
    G = (FLOAT)((Color >> 8) & 0xff) * Scale;
    R = (FLOAT)((Color >> 16) & 0xff) * Scale;
    A = (FLOAT)(Color >> 24) * Scale;
}

// GetStateColor: the color a keyframe gives its element.
inline DWORD GetStateColor(const MgmKeyframe &Keyframe)
{
    return Keyframe.StateColor;
}

#endif
