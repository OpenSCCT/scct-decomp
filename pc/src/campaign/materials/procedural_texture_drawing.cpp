// procedural_texture_drawing.cpp -- UProceduralTexture: its size, its render target and the lines drawn into it
#include "procedural_texture_object.h"
#include "../engine/viewport.h"

// The number of the power of two that Size is, 12 when it is none below 1 << 12. The name is invented.
inline INT GetPowerOfTwo(INT Size)
{
    INT Power = 1;
    for (INT i = 0; i < 12; i++, Power += Power) {
        if (Size == Power)
            return i;
    }
    return 12;
}

// UProceduralTexture::Prepare: the editor makes a new render target after a change of the size; the shader gets ready
// in every case. The name is invented.
UBOOL UProceduralTexture::Prepare(INT Option1, INT Option2)
{
    if (GIsEditor && (TexUSize != USize || TexVSize != VSize)) {
        UClamp = USize = TexUSize;
        VClamp = VSize = TexVSize;
        UBits = GetPowerOfTwo(USize);
        VBits = GetPowerOfTwo(VSize);
        delete ProceduralRenderInterface;
        ProceduralRenderInterface = new FAuxRenderTarget(USize, VSize, (ETextureFormat)Format);
    }
    if (Shader)
        Shader->Prepare(Option2, Option1);
    return 1;
}

// UProceduralTexture::Draw: lets the shader draw the texture. Without one that does the texture is cleared. The name
// is invented.
UBOOL UProceduralTexture::Draw(FRenderInterface *RI)
{
    if (Shader && Shader->Draw(RI, this))
        return 1;
    BeginDraw(RI);
    ClearTarget(RI);
    EndDraw(RI);
    return 0;
}

// UProceduralTexture::CollectStreamedTextures: also those of the shader. The name is from texture_object.h.
void UProceduralTexture::CollectStreamedTextures(TArray<UTexture *> &Textures)
{
    UTexture::CollectStreamedTextures(Textures);
    if (Shader)
        Shader->CollectStreamedTextures(Textures);
}

// UProceduralTexture::CollectMaterials: also those of the shader. The name is from texture_object.h.
void UProceduralTexture::CollectMaterials(TArray<UMaterial *> &Materials)
{
    UTexture::CollectMaterials(Materials);
    if (Shader)
        Shader->CollectMaterials(Materials);
}

// UProceduralTexture::PostLoad: gives a loaded texture its size and its render target.
void UProceduralTexture::PostLoad()
{
    UClamp = USize = TexUSize;
    VClamp = VSize = TexVSize;
    UBits = GetPowerOfTwo(USize);
    VBits = GetPowerOfTwo(VSize);
    if (ProceduralRenderInterface)
        delete ProceduralRenderInterface;
    ProceduralRenderInterface = new(L"FAuxRenderTarget") FAuxRenderTarget(USize, VSize, (ETextureFormat)Format);
    UTexture::PostLoad();
}
