// cubemap_methods.cpp -- UCubemap and UVolumeTexture: what they do otherwise than other textures
#include "static_textures.h"
#include "../core/feedback_context.h"
#include "../engine/editor_globals.h"

// UCubemap::Destroy: gives back what the render device saw of the cube map
void UCubemap::Destroy()
{
    delete CubemapRenderInterface;
    CubemapRenderInterface = 0;
    delete RenderInterface;
    RenderInterface = 0;
    UTexture::Destroy();
}

// UVolumeTexture::Destroy: gives back what the render device saw of the volume texture
void UVolumeTexture::Destroy()
{
    delete VolumeTextureRenderInterface;
    VolumeTextureRenderInterface = 0;
    delete RenderInterface;
    RenderInterface = 0;
    UTexture::Destroy();
}

// UCubemap::UpdateDevice: gives the device new texels of all sides. The name is invented.
UBOOL UCubemap::UpdateDevice(UTextureDevice *Device, INT Option1, INT Option2)
{
    UBOOL Result = 0;
    for (INT i = 0; i < 6; i++) {
        if (Faces[i])
            Result = Faces[i]->UpdateDevice(Device, Option1, Option2);
    }
    return Result;
}

// Whether a cube map has all six sides. The name is invented.
inline UBOOL HasAllFaces(UCubemap *Cubemap)
{
    for (INT i = 0; i < 6; i++) {
        if (!Cubemap->Faces[i])
            return 0;
    }
    return 1;
}

// UCubemap::CheckTextures: the editor warns of a cube map that lacks a side. The name is from material.h.
void UCubemap::CheckTextures()
{
    if (GIsEditor) {
        UTexture::CheckTextures();
        if (!HasAllFaces(this))
            GWarn->AddMapWarning(0, 0, *FString::Printf(L"Cubemap(%s) is missing some faces", GetPathName()));
    }
}

// UCubemap::GetDisplayColor: the colour that stands for cube maps in the editor. The name is from material.h.
bool UCubemap::GetDisplayColor(FColor &Color)
{
    Color = FColor(255, 255, 0, 255);
    return true;
}

// UCubemap::MoveToDevice: gives the device the texels of all sides, one behind the other, and then forgets them. The
// name is invented.
void UCubemap::MoveToDevice(UTextureDevice *Device)
{
    INT Data = GetBaseData();
    for (INT i = 0; i < 6; i++) {
        if (Faces[i]) {
            Faces[i]->SetBaseData(Data, 0);
            Data = (Data + Faces[i]->GetDataSize() + 127) & ~127;
        }
    }
    Device->LoadTexture(GetRenderInterface());
    UnloadMips();
    bLoaded = 1;
    for (INT i = 0; i < 6; i++) {
        if (Faces[i]) {
            Faces[i]->UnloadMips();
            Faces[i]->bLoaded = 1;
            Faces[i]->SetBaseData(0, 0);
        }
    }
}
