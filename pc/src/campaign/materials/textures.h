// textures.h -- the bitmaps: UBitmapMaterial, UTexture and their children
#ifndef CAMPAIGN_MATERIALS_TEXTURES_H
#define CAMPAIGN_MATERIALS_TEXTURES_H

#include "material.h"

class UTexTransform;
class UViewport;

// Engine.Palette: 0x34 bytes
class UPalette : public UObject {
public:
    TArrayNoInit<FColor> Colors;  // 0x28

    DECLARE_LAZY_CLASS(UPalette)
};

enum ETexClampMode {
    TC_Wrap,
    TC_Clamp,
    TC_Border,
};

enum ETextureFormat {
    TEXF_P8,
    TEXF_RGBA7,
    TEXF_RGB16,
    TEXF_DXT1,
    TEXF_RGB8,
    TEXF_RGBA8,
    TEXF_NODATA,
    TEXF_DXT3,
    TEXF_DXT5,
    TEXF_G8,
    TEXF_G16,
    TEXF_RRRGGGBBB,
    TEXF_DUDV16,
    TEXF_P4,
    TEXT_RGBA32_4,
    TEXT_RGBA32_8,
};

// Engine.BitmapMaterial: 0x74 bytes
class UBitmapMaterial : public URenderedMaterial {
public:
    // 53
    virtual class FBaseTexture *GetRenderInterface() = 0;
    // 54: the bitmap to show at a time
    virtual UBitmapMaterial *Get(DOUBLE Time, UViewport *Viewport, INT Option) = 0;
    // 55
    virtual INT VirtualSlot55() { return 0; }

    BYTE Format;  // 0x48 ETextureFormat
    BYTE UClampMode;  // 0x49 ETexClampMode
    BYTE VClampMode;  // 0x4a ETexClampMode
    FColor BorderColor;  // 0x4c
    BYTE UBits;  // 0x50
    BYTE VBits;  // 0x51
    INT USize;  // 0x54
    INT VSize;  // 0x58
    INT UClamp;  // 0x5c
    INT VClamp;  // 0x60
    INT Resource;  // 0x64
    INT LastCachedFrame;  // 0x68
    DWORD bTwoSided : 1;  // 0x6c
    DWORD bUnlit : 1;
    DWORD bIsHiResTexture : 1;
    UTexture *LinkedHiResTexture;  // 0x70

    DECLARE_LAZY_CLASS(UBitmapMaterial)
};

enum ELODSet {
    LODSET_None,
    LODSET_World,
    LODSET_Skin,
};

enum EEnvMapTransformType {
    EMTT_ViewSpace,
    EMTT_WorldSpace,
    EMTT_LightSpace,
};

// Engine.Texture: 0xe4 bytes
class UTexture : public UBitmapMaterial {
public:
    class FBaseTexture *GetRenderInterface();
    UBitmapMaterial *Get(DOUBLE Time, UViewport *Viewport, INT Option);

    // Sets the mark of the textures that shader model 3 reads, and marks the package as changed.
    void MarkShaderModel3()
    {
        if (!bShaderModel3) {
            bShaderModel3 = 1;
            MarkPackageDirty();
        }
    }
    void UnmarkShaderModel3()
    {
        if (bShaderModel3) {
            bShaderModel3 = 0;
            MarkPackageDirty();
        }
    }
    void MarkPackageDirty();                        // 0x116d70

    UPalette *Palette;  // 0x74
    FColor MipZero;  // 0x78
    FColor MaxColor;  // 0x7c
    INT InternalTime[2];  // 0x80
    UTexture *DetailTexture;  // 0x88
    UTexture *EnvironmentMap;  // 0x8c
    BYTE EnvMapTransformType;  // 0x90 EEnvMapTransformType
    FLOAT Specular;  // 0x94
    DWORD bMasked : 1;  // 0x98
    DWORD bAlphaTexture : 1;
    DWORD bNoRetail : 1;
    DWORD bCubeMapOnly : 1;
    DWORD bRealtime : 1;
    DWORD bParametric : 1;
    DWORD bRealtimeChanged : 1;
    DWORD bHasComp : 1;
    DWORD bNoConsole : 1;
    DWORD bLoaded : 1;
    DWORD bStreamable : 1;
    DWORD bShaderModel3 : 1;
    DWORD bCPUTexture : 1;
    BYTE LODSet;  // 0x9c ELODSet
    UTexture *AnimNext;  // 0xa0
    UTexture *AnimCurrent;  // 0xa4
    BYTE PrimeCount;  // 0xa8
    BYTE PrimeCurrent;  // 0xa9
    FLOAT MinFrameRate;  // 0xac
    FLOAT MaxFrameRate;  // 0xb0
    FLOAT Accumulator;  // 0xb4
    UTexture *CPUTexture;  // 0xb8
    TArrayNoInit<INT> Mips;  // 0xbc
    BYTE CompFormat;  // 0xc8 ETextureFormat
    INT RenderInterface;  // 0xcc
    INT TexBaseData;  // 0xd0
    INT TexVerNumber;  // 0xd4
    BYTE runtimeDownsizeStep;  // 0xd8
    INT __LastUpdateTime[2];  // 0xdc

    DECLARE_LAZY_CLASS(UTexture)
};

// Engine.Cubemap: 0x100 bytes
class UCubemap : public UTexture {
public:
    UTexture *Faces[6];  // 0xe4
    INT CubemapRenderInterface;  // 0xfc

    DECLARE_LAZY_CLASS(UCubemap)
};

// Engine.VolumeTexture: 0xec bytes
class UVolumeTexture : public UTexture {
public:
    INT WSize;  // 0xe4
    INT VolumeTextureRenderInterface;  // 0xe8

    DECLARE_LAZY_CLASS(UVolumeTexture)
};

// Engine.RainDropMaterial: 0x74 bytes
class URainDropMaterial : public UBitmapMaterial {
public:
    INT MaterialUSize();
    INT MaterialVSize();
    UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                     BYTE &AlphaRef, UBOOL &Blended);
    void CollectMaterials(TArray<UMaterial *> &Materials);

    DECLARE_LAZY_CLASS(URainDropMaterial)
};

#endif // CAMPAIGN_MATERIALS_TEXTURES_H
