// static_texture.cpp -- the native face of a texture with fixed mips
#include "../build.h"
#include "../core/registration_arrays.h"
#include "../canvas/canvas_materials.h"
#include "static_textures.h"
#include "mipmap.h"

void *FStaticTexture::GetRawTextureData(INT MipIndex)
{
    if (!Owner->bParametric)
        Owner->Mips(MipIndex).DataArray.Load();
    return Owner->Mips(MipIndex).DataArray.Data;
}

void FStaticTexture::UnloadRawTextureData(INT MipIndex)
{
    if (!Owner->bParametric)
        Owner->Mips(MipIndex).DataArray.Unload();
}
