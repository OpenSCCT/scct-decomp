// static_textures.cpp -- what a render device sees of a texture and of a cube map
#include "static_textures.h"

// FStaticTexture::GetRevision: another number when a texture that changes has got new texels
INT FStaticTexture::GetRevision()
{
    if (Texture->bRealtimeChanged) {
        Revision++;
        Texture->bRealtimeChanged = 0;
    }
    return Revision;
}

// FStaticTexture::VirtualSlot1: the data that the texture keeps for the device. The name is not known.
INT FStaticTexture::VirtualSlot1()
{
    return Texture ? Texture->TexBaseData : 0;
}

// FStaticTexture::GetFirstMip: the largest size that the detail settings of the player let through
INT FStaticTexture::GetFirstMip()
{
    return Min<INT>((&GClient->TextureDetail)[Texture->LODSet - 1], Texture->Mips.ArrayNum - 1);
}

// FStaticTexture::GetRawTextureData: the texels of one size, which are read from the package first
void *FStaticTexture::GetRawTextureData(INT MipIndex)
{
    if (!Texture->bParametric)
        Texture->Mips(MipIndex).DataArray.Load();
    return Texture->Mips(MipIndex).DataArray.Data;
}

// FStaticCubemap::GetRevision: another number when the cube map or one of its sides has changed
INT FStaticCubemap::GetRevision()
{
    if (Cubemap->bRealtimeChanged) {
        Revision++;
        Cubemap->bRealtimeChanged = 0;
    }
    for (INT i = 0; i < 6; i++) {
        if (Cubemap->Faces[i] && Cubemap->Faces[i]->bRealtimeChanged) {
            Revision++;
            Cubemap->Faces[i]->bRealtimeChanged = 0;
        }
    }
    return Revision;
}

// FStaticCubemap::VirtualSlot1: the data that the cube map keeps for the device. The name is not known.
INT FStaticCubemap::VirtualSlot1()
{
    return Cubemap ? Cubemap->TexBaseData : 0;
}

// FStaticCubemap::GetWidth: that of the first side, 4 without one
INT FStaticCubemap::GetWidth()
{
    if (Cubemap->Faces[0])
        return FStaticTexture(Cubemap->Faces[0]).GetWidth();
    return 4;
}

// FStaticCubemap::GetHeight: that of the first side, 4 without one
INT FStaticCubemap::GetHeight()
{
    if (Cubemap->Faces[0])
        return FStaticTexture(Cubemap->Faces[0]).GetHeight();
    return 4;
}

// FStaticCubemap::GetNumMips: that of the first side, 1 without one
INT FStaticCubemap::GetNumMips()
{
    if (Cubemap->Faces[0])
        return FStaticTexture(Cubemap->Faces[0]).GetNumMips();
    return 1;
}

// FStaticCubemap::GetFirstMip: that of the first side
INT FStaticCubemap::GetFirstMip()
{
    if (Cubemap->Faces[0])
        return FStaticTexture(Cubemap->Faces[0]).GetFirstMip();
    return 0;
}

// FStaticCubemap::GetFormat: that of the first side, 32 bits without one
ETextureFormat FStaticCubemap::GetFormat()
{
    if (Cubemap->Faces[0])
        return FStaticTexture(Cubemap->Faces[0]).GetFormat();
    return TEXF_RGBA8;
}

// FStaticCubemap::GetUClamp: that of the first side
ETexClampMode FStaticCubemap::GetUClamp()
{
    if (Cubemap->Faces[0])
        return FStaticTexture(Cubemap->Faces[0]).GetUClamp();
    return TC_Wrap;
}

// FStaticCubemap::GetVClamp: that of the first side
ETexClampMode FStaticCubemap::GetVClamp()
{
    if (Cubemap->Faces[0])
        return FStaticTexture(Cubemap->Faces[0]).GetVClamp();
    return TC_Wrap;
}

// FStaticCubemap::GetFace: one of the six textures as it is at this time
FTexture *FStaticCubemap::GetFace(INT FaceIndex)
{
    if (Cubemap->Faces[FaceIndex]) {
        DOUBLE Time = Cubemap->InternalTime;
        return (FTexture *)Cubemap->Faces[FaceIndex]->Get(Time, 0, 0)->GetRenderInterface();
    }
    return 0;
}

// UCubemap::UCubemap: a cube map without sides and what the device sees of it
UCubemap::UCubemap()
{
    CubemapRenderInterface = new(L"FStaticCubemap") FStaticCubemap(this);
}
