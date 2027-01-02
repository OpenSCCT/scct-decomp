// texture_object.h -- UTexture with its mips and all of its virtual functions, and the classes around it
//
// VIEW: UBitmapMaterial, UTexture, UCubemap, UVolumeTexture, to be joined with textures.h. It takes the place of that
// header. The names of the virtual functions are invented unless a comment says otherwise.
#ifndef CAMPAIGN_MATERIALS_TEXTURES_H
#define CAMPAIGN_MATERIALS_TEXTURES_H

#include "../core/array_archive.h"
#include "../core/lazy_array.h"
#include "material.h"

class FStaticCubemap;
class FStaticTexture;
class FStaticVolumeTexture;
class UTexTransform;
class UTextureDevice;
class UViewport;

// The engine packs its structures to four bytes.
#pragma pack(push, 4)

// Engine.Palette: 0x34 bytes
class UPalette : public UObject {
public:
    UPalette() { ClearFlags(0x80000); }             // 0x7a610
    UPalette *ReplaceWithExisting();                // 0x7c870, name invented: the palette of the package with the same colours

    void ArrangeShades();                           // 0x758d0
    BYTE BestMatch(FColor Color, INT First);        // 0x759f0

    TArray<FColor> Colors;  // 0x28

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
    UBitmapMaterial() : Resource(0), LastCachedFrame(-1) {}                         // in line in 0x7b210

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

// One size of a texture, without its texels: 0x10 bytes.
struct FMipmapBase {
    BYTE *DataPtr;
    INT   USize;
    INT   VSize;
    BYTE  UBits;
    BYTE  VBits;

    FMipmapBase() {}
    FMipmapBase(BYTE InUBits, BYTE InVBits);                                        // 0x660f0
};

// One size of a texture: 0x28 bytes.
struct FMipmap : public FMipmapBase {
    TLazyArray<BYTE> DataArray;

    FMipmap() {}                                                                    // 0x78110
    FMipmap(BYTE InUBits, BYTE InVBits);                                            // 0x78150
    FMipmap(BYTE InUBits, BYTE InVBits, INT Size);                                  // 0x67370

    void Clear() { appMemzero(DataArray.Data, DataArray.ArrayNum); }                // 0x765f0
};

FArchive &operator<<(FArchive &Ar, FMipmap &Mip);                                   // 0x78890

// Engine.Texture: 0xe4 bytes
class UTexture : public UBitmapMaterial {
public:
    virtual void PostLoad();                                                        // 8: 0x7bdf0
    virtual void Serialize(FArchive &Ar);                                           // 10: 0x7c5d0
    virtual UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                             BYTE &AlphaRef, UBOOL &Blended);       // 27: 0x74230
    virtual void CollectStreamedTextures(TArray<UTexture *> &Textures);             // 28: 0x7a230
    virtual void CollectMaterials(TArray<UMaterial *> &Materials);                  // 29: 0x7b390
    virtual void CheckTextures();                                                   // 30: 0x77a80
    class FBaseTexture *GetRenderInterface();                                       // 53: 0x7b340
    UBitmapMaterial *Get(DOUBLE Time, UViewport *Viewport, INT Option);
    virtual UBOOL VirtualSlot55() { return AnimNext != 0; }
    virtual INT GetDataSize();                                                      // 56: 0x766a0
    virtual INT GetBaseData() { return TexBaseData; }                               // 57: 0x7b300
    virtual void SetBaseData(INT Data, INT Option) { TexBaseData = Data; }          // 58: 0x7b310
    virtual void MoveToDevice(UTextureDevice *Device);                              // 59: 0x76970
    virtual void LeaveDevice(UTextureDevice *Device);                               // 60: 0x769b0
    virtual UBOOL UpdateDevice(UTextureDevice *Device, INT Option1, INT Option2);   // 61: 0x74380
    virtual void Clear(DWORD ClearFlags);                                           // 62: 0x768a0
    virtual void Init(INT InUSize, INT InVSize);                                    // 63: 0x78b90, gives it its size
    virtual void Tick(FLOAT DeltaSeconds);                                          // 64: 0x754e0
    virtual void NextFrame();                                                       // 65: 0x742b0
    virtual void VirtualSlot66(INT, INT, INT) {}                                    // 66: 0x7b320
    virtual void VirtualSlot67(INT, INT, INT) {}                                    // 67: 0x7b330
    virtual void Update(DOUBLE Time);                                               // 68: 0x75460
    virtual void Prime();                                                           // 69: 0x74270

    UTexture();                                     // 0x7b210
    INT GetFirstMip();                              // 0x754b0
    void UnloadMips();                              // 0x76900
    void LoadMips();                                // 0x75770
    void SetMaxColor();                             // 0x76720
    UBOOL Compress(ETextureFormat NewFormat, UBOOL bNoMips, struct FTextureCompressionSettings *Settings);  // 0x7a660
    INT ShrinkTo(INT Step);                         // 0x7a320
    UBOOL Decompress(ETextureFormat NewFormat);     // 0x7a8a0
    void CreateMips(UBOOL bFullMips, UBOOL bDownSample);    // 0x78d30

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
    DOUBLE InternalTime;  // 0x80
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
    TArray<FMipmap> Mips;  // 0xbc
    BYTE CompFormat;  // 0xc8 ETextureFormat
    FStaticTexture *RenderInterface;  // 0xcc
    INT TexBaseData;  // 0xd0
    INT TexVerNumber;  // 0xd4
    BYTE runtimeDownsizeStep;  // 0xd8
    INT __LastUpdateTime[2];  // 0xdc

    DECLARE_LAZY_CLASS(UTexture)
};

// Engine.Cubemap: 0x100 bytes
class UCubemap : public UTexture {
public:
    UCubemap();                                                                     // 0x7c270
    virtual void Destroy();                                                         // 9: 0x74970
    virtual void CheckTextures();                                                   // 30: 0x77ed0
    virtual bool GetDisplayColor(FColor &Color);                                    // 46: 0x7c2e0
    class FBaseTexture *GetRenderInterface();                                       // 53: 0x74960
    virtual void MoveToDevice(UTextureDevice *Device);                              // 59: 0x77240
    virtual UBOOL UpdateDevice(UTextureDevice *Device, INT Option1, INT Option2);   // 61: 0x749f0

    UTexture *Faces[6];  // 0xe4
    FStaticCubemap *CubemapRenderInterface;  // 0xfc

    DECLARE_LAZY_CLASS(UCubemap)
};

// Engine.VolumeTexture: 0xec bytes
class UVolumeTexture : public UTexture {
public:
    virtual void Destroy();                                                         // 9: 0x74a50
    class FBaseTexture *GetRenderInterface();                                       // 53: 0x74a40

    INT WSize;  // 0xe4
    FStaticVolumeTexture *VolumeTextureRenderInterface;  // 0xe8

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

#pragma pack(pop)

#endif // CAMPAIGN_MATERIALS_TEXTURES_H
