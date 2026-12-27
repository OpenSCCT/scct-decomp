// clip_to_texture_matrix.h -- the matrix from clip space to texture coordinates (Versus)
//
// Both names are invented. FMatrix is in math/core_math.h.
#ifndef VERSUS_RENDER_CLIP_TO_TEXTURE_MATRIX_H
#define VERSUS_RENDER_CLIP_TO_TEXTURE_MATRIX_H

struct FMatrix;

extern FMatrix GClipToTextureMatrix;    // 0x10ca7020
extern const FMatrix *GClipToTexture;   // 0x10ca7060: holds the address of GClipToTextureMatrix

#endif
