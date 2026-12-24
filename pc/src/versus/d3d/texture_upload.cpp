// texture_upload.cpp -- FD3DTexture::Cache, which copies an engine texture to Direct3D

#include "texture.h"
#include "../canvas/canvas_materials.h"
#include "../math/min_max.h"
#include "../math/core_math.h"
#include "../core/array_add_zeroed.h"

void appMemcpy(void *Dest, const void *Src, INT Count);
// The four helpers below are inline: retail keeps one copy of each out of line and Cache reloads
// what it holds in ecx after calling them.

// IsDXTCompressed (0x6ac70)
inline UBOOL IsDXTCompressed(ETextureFormat Format)
{
    return Format == TEXF_DXT1 || Format == TEXF_DXT3 || Format == TEXF_DXT5;
}

// TextureDataAddress (0x6ac90): the byte of a locked image where a child's block starts
inline BYTE *TextureDataAddress(ETextureFormat Format, BYTE *Data, INT Pitch, INT X, INT Y)
{
    switch (Format) {
    case TEXF_P4:       return Data + (Y / 2) * Pitch + X / 2;
    case TEXF_DXT1:     return Data + (Y / 4) * Pitch + X * 2;
    case TEXF_DXT3:
    case TEXF_DXT5:     return Data + (Y / 4) * Pitch + X * 4;
    case TEXF_RGBA7:
    case TEXF_RGBA8:    return Data + Y * Pitch + X * 4;
    case TEXF_RGB8:
    case TEXF_RRRGGGBBB: return Data + Y * Pitch + X * 3;
    case TEXF_RGB16:
    case TEXF_G16:      return Data + Y * Pitch + X * 2;
    case TEXF_P8:
    case TEXF_L8:       return Data + Y * Pitch + X;
    default:            return Data;
    }
}

// TextureRowBytes (0x6ad50)
inline INT TextureRowBytes(ETextureFormat Format, INT Width)
{
    switch (Format) {
    case TEXF_P4: case TEXF_DXT1: return Width / 2;
    case TEXF_RGBA7: case TEXF_RGBA8: return Width * 4;
    case TEXF_RGB16: case TEXF_G16: return Width * 2;
    case TEXF_RGB8: return Width * 3;
    case TEXF_DXT3: case TEXF_DXT5: case TEXF_P8: case TEXF_L8: return Width;
    default: return 0;
    }
}

// UD3DRenderDevice::SupportsTextureFormat (0x5e5a0)
inline UBOOL UD3DRenderDevice::SupportsTextureFormat(ETextureFormat Format) const
{
    switch (Format) {
    case TEXF_DXT1: return SupportsDXT1;
    case TEXF_DXT3: return SupportsDXT3;
    case TEXF_DXT5: return SupportsDXT5;
    case TEXF_RGB8:
    case TEXF_RGBA8: return !Use16bitTextures;
    default: return 1;
    }
}

// FD3DTexture::Cache (0x691e0)
UBOOL FD3DTexture::Cache(FBaseTexture *Source)
{
    UBOOL Failed = 0;
    INT FirstMip = Source->GetFirstMip();
    INT SourceWidth = Source->GetWidth();
    INT SourceHeight = Source->GetHeight();
    INT NumMips = Source->GetNumMips();
    ETextureFormat SourceFormat = Source->GetFormat();
    ETextureFormat Format;
    if (SourceFormat == TEXF_P8)
        Format = TEXF_RGBA8;
    else if (SourceFormat == TEXF_P4)
        Format = TEXF_RGBA8;
    else if (SourceFormat == TEXF_G16)
        Format = TEXF_RGBA8;
    else if (SourceFormat == TEXF_RGBA7)
        Format = TEXF_RGBA8;
    else
        Format = SourceFormat;
    FCompositeTexture *Composite = Source->GetCompositeTextureInterface();
    FCubemap *Cubemap = Source->GetCubemapInterface();
    FTexture *Bitmap = Source->GetTextureInterface();
    FRenderTarget *RenderTarget = Source->GetRenderTargetInterface();

    INT Size = Min(SourceWidth, SourceHeight);
    INT MaxMips = 0;
    while (Size > 0) {
        Size >>= 1;
        MaxMips++;
    }
    NumMips = Min(NumMips, MaxMips);

    UViewport *Viewport = RenDev->LockedViewport;
    if (Cubemap && !RenDev->SupportsCubemaps) {
        Bitmap = Cubemap->GetFace(0);
        Cubemap = 0;
    }

    D3DFORMAT D3DFormat;
    if (Format == TEXF_RGBA8) {
        D3DFormat = RenDev->SupportsTextureFormat(TEXF_RGBA8) ? D3DFMT_A8R8G8B8 : D3DFMT_A4R4G4B4;
    } else if (Format == TEXF_DXT1) {
        D3DFormat = D3DFMT_DXT1;
    } else if (Format == TEXF_DXT3) {
        D3DFormat = D3DFMT_DXT3;
    } else {
        D3DFormat = Format == TEXF_DXT5 ? D3DFMT_DXT5 : D3DFMT_UNKNOWN;
    }

    UBOOL Shrink = 0;
    while ((SourceWidth >> FirstMip) > RenDev->MaxTextureWidth ||
           (SourceHeight >> FirstMip) > RenDev->MaxTextureHeight) {
        if (++FirstMip >= NumMips)
            Shrink = 1;
    }
    if (Shrink)
        FirstMip = 0;

    INT Width = SourceWidth >> FirstMip;
    INT Height = SourceHeight >> FirstMip;
    INT StepX = 1;
    INT StepY = 1;
    if (Shrink) {
        Width = Min(Width, RenDev->MaxTextureWidth);
        Height = Min(Height, RenDev->MaxTextureHeight);
        StepX = SourceWidth / Width;
        StepY = SourceHeight / Height;
    }

    if (!Height || !Width) {
        if (Source->GetTextureInterface())
            Source->GetTextureInterface()->GetUTexture();
        CubeTexture = 0;
        Texture = 0;
    } else {
        if (Composite) {
            INT NumChildren = Composite->GetNumChildren();
            if (!Texture || CachedWidth != Width || CachedHeight != Height || CachedFirstMip != 0 ||
                CachedMipCount != 1 || CachedFormat != D3DFormat) {
                if (Texture)
                    Texture->Release();
                if (Format == TEXF_RGBA8 && !RenDev->SupportsTextureFormat(TEXF_RGBA8))
                    D3DFormat = D3DFMT_R5G6B5;
                RenDev->Direct3DDevice8->CreateTexture(Width, Height, 1, 0, D3DFormat,
                    D3DPOOL_MANAGED, &Texture);
                ChildRevisions.FArray::Empty(sizeof(INT), NumChildren);
            }
            if (ChildRevisions.Num() != NumChildren) {
                ChildRevisions.FArray::Empty(sizeof(INT), NumChildren);
                ChildRevisions.FArray::AddZeroed(sizeof(INT), NumChildren);
                D3DLOCKED_RECT LockedRect;
                Texture->LockRect(0, &LockedRect, 0, 0);
                BYTE *Data = (BYTE *)LockedRect.pBits;
                INT Pitch = LockedRect.Pitch;
                if (D3DFormat == D3DFMT_R5G6B5) {
                    Pitch = SourceWidth * 4;
                    Data = new BYTE[Pitch * SourceHeight];
                }
                for (INT i = 0; i < NumChildren; i++) {
                    INT X = 0;
                    INT Y = 0;
                    FTexture *Child = Composite->GetChild(i, &X, &Y);
                    INT Revision = Child->GetRevision();
                    Child->GetTextureData(0, TextureDataAddress(Format, Data, Pitch, X, Y), Pitch,
                        Format, 0);
                    ChildRevisions(i) = Revision;
                }
                if (D3DFormat == D3DFMT_R5G6B5) {
                    FColor *Src = (FColor *)Data;
                    _WORD *Dest = (_WORD *)LockedRect.pBits;
                    for (INT Y = 0; Y < Height; Y++) {
                        for (INT X = 0; X < Width; X++) {
                            FColor Color = *Src;
                            *Dest++ = ((Color.R >> 3) << 11) + ((Color.G >> 2) << 5) +
                                (Color.B >> 3);
                            Src += 2;
                        }
                        Src += Width * 2;
                    }
                    delete[] Data;
                }
                Texture->UnlockRect(0);
            }
        } else if (Cubemap && RenDev->SupportsCubemaps && RenDev->SupportsTextureFormat(Format)) {
            if (!CubeTexture || CachedWidth != Width || CachedHeight != Height ||
                CachedFirstMip != FirstMip || CachedMipCount != NumMips ||
                CachedFormat != D3DFormat) {
                if (CubeTexture)
                    CubeTexture->Release();
                RenDev->Direct3DDevice8->CreateCubeTexture(Width,
                    RenDev->SupportsMipCubeMap ? NumMips - FirstMip : 1, 0, D3DFormat,
                    D3DPOOL_MANAGED, &CubeTexture);
            }
            INT EndMip = RenDev->SupportsMipCubeMap ? NumMips : FirstMip + 1;
            for (INT MipIndex = FirstMip; MipIndex < EndMip; MipIndex++) {
                for (INT Face = 0; Face < 6; Face++) {
                    FTexture *FaceTexture = Cubemap->GetFace(Face);
                    if (FaceTexture) {
                        D3DLOCKED_RECT LockedRect;
                        CubeTexture->LockRect((D3DCUBEMAP_FACES)Face, MipIndex - FirstMip,
                            &LockedRect, 0, 0);
                        FaceTexture->GetTextureData(MipIndex, LockedRect.pBits, LockedRect.Pitch,
                            Format, 0);
                        CubeTexture->UnlockRect((D3DCUBEMAP_FACES)Face, MipIndex - FirstMip);
                    }
                }
            }
        } else if (RenderTarget) {
            HRESULT Result;
            if (!Texture || CachedWidth != Width || CachedHeight != Height ||
                CachedFirstMip != FirstMip || CachedMipCount != NumMips ||
                CachedFormat != D3DFormat) {
                if (Texture)
                    Texture->Release();
                Result = 0;
                for (INT Try = 0; Try < 2; Try++) {
                    Result = RenDev->Direct3DDevice8->CreateTexture(Width, Height,
                        NumMips - FirstMip, D3DUSAGE_RENDERTARGET, D3DFormat, D3DPOOL_DEFAULT,
                        &Texture);
                    if (Result >= 0)
                        break;
                    RenDev->Direct3DDevice8->ResourceManagerDiscardBytes(0);
                }
                if (Result < 0)
                    Failed = 1;
                else
                    Texture->GetSurfaceLevel(0, &RenderTargetSurface);
            }
            if (!Failed && (!DepthStencilSurface || CachedWidth != Width ||
                            CachedHeight != Height || CachedFirstMip != FirstMip ||
                            CachedMipCount != NumMips)) {
                if (DepthStencilSurface)
                    DepthStencilSurface->Release();
                Result = 0;
                for (INT Try = 0; Try < 2; Try++) {
                    Result = RenDev->Direct3DDevice8->CreateDepthStencilSurface(Width, Height,
                        (D3DFORMAT)RenDev->DepthFormat, D3DMULTISAMPLE_NONE, &DepthStencilSurface);
                    if (Result >= 0)
                        break;
                    RenDev->Direct3DDevice8->ResourceManagerDiscardBytes(0);
                }
                if (Result < 0)
                    Failed = 1;
            }
            if (Failed) {
                if (RenderTargetSurface)
                    RenderTargetSurface->Release();
                if (Texture)
                    Texture->Release();
                if (DepthStencilSurface)
                    DepthStencilSurface->Release();
                Texture = 0;
                CubeTexture = 0;
                RenderTargetSurface = 0;
                DepthStencilSurface = 0;
            }
        } else if (Bitmap) {
            BYTE *Data = 0;
            UBOOL NoDXT1 = 0;
            UBOOL Expanded = 0;
            if (!RenDev->SupportsTextureFormat(Format) &&
                (IsDXTCompressed(Format) || RenDev->Use16bitTextures)) {
                if (Format == TEXF_RGBA8) {
                    D3DFormat = D3DFMT_A4R4G4B4;
                    if (Shrink) {
                        Data = new BYTE[SourceWidth * SourceHeight * 4];
                        Bitmap->GetTextureData(FirstMip, Data, SourceWidth * 4, TEXF_RGBA8, 0);
                    } else {
                        Data = new BYTE[Width * Height * 4];
                        Bitmap->GetTextureData(FirstMip, Data, Width * 4, TEXF_RGBA8, 0);
                    }
                    Expanded = 1;
                } else {
                    Format = Bitmap->GetUTexture()->ConvertDXT(FirstMip,
                        !RenDev->SupportsTextureFormat(TEXF_DXT1), 0, &Data);
                    switch (Format) {
                    case TEXF_DXT1:
                        D3DFormat = D3DFMT_DXT1;
                        NoDXT1 = 0;
                        break;
                    case TEXF_RGBA8:
                        D3DFormat = RenDev->SupportsTextureFormat(TEXF_RGBA8) ?
                            D3DFMT_A8R8G8B8 : D3DFMT_A4R4G4B4;
                        NoDXT1 = 1;
                        break;
                    }
                }
            }
            if (!Texture || CachedWidth != Width || CachedHeight != Height ||
                CachedFirstMip != FirstMip || CachedMipCount != NumMips ||
                CachedFormat != D3DFormat) {
                if (Texture)
                    Texture->Release();
                RenDev->Direct3DDevice8->CreateTexture(Width, Height, NumMips - FirstMip, 0,
                    D3DFormat, D3DPOOL_MANAGED, &Texture);
            }
            for (INT MipIndex = FirstMip; MipIndex < NumMips; MipIndex++) {
                INT MipWidth = Width >> (MipIndex - FirstMip);
                INT MipHeight = Height >> (MipIndex - FirstMip);
                D3DLOCKED_RECT LockedRect;
                Texture->LockRect(MipIndex - FirstMip, &LockedRect, 0, 0);
                if (Data) {
                    INT RowWidth = MipWidth;
                    INT NumRows = MipHeight;
                    INT RowBytes;
                    if (IsDXTCompressed(Format)) {
                        if (RowWidth < 4)
                            RowWidth = 4;
                        NumRows = (NumRows < 4 ? 4 : NumRows) / 4;
                        RowBytes = TextureRowBytes(Format, RowWidth) * 4;
                    } else {
                        RowBytes = TextureRowBytes(Format, MipWidth);
                    }
                    if (RenDev->Use16bitTextures) {
                        RowBytes /= 2;
                        FColor *Src = (FColor *)Data;
                        _WORD *Dest = (_WORD *)Data;
                        if (Shrink) {
                            for (INT Y = 0; Y < NumRows; Y++) {
                                for (INT X = 0; X < RowWidth; X++) {
                                    FColor Color = *Src;
                                    *Dest++ = ((Color.A >> 4) << 12) + ((Color.R >> 4) << 8) +
                                        (Color.B >> 4) + ((Color.G >> 4) << 4);
                                    Src += StepX;
                                }
                                Src += (StepY - 1) * SourceWidth;
                            }
                        } else {
                            for (INT Y = 0; Y < NumRows; Y++) {
                                for (INT X = 0; X < RowWidth; X++) {
                                    FColor Color = *Src++;
                                    *Dest++ = ((Color.A >> 4) << 12) + ((Color.R >> 4) << 8) +
                                        ((Color.G >> 4) << 4) + (Color.B >> 4);
                                }
                            }
                        }
                    }
                    if (LockedRect.Pitch == RowBytes) {
                        appMemcpy(LockedRect.pBits, Data, NumRows * RowBytes);
                    } else {
                        BYTE *Dest = (BYTE *)LockedRect.pBits;
                        BYTE *Src = Data;
                        for (INT Y = 0; Y < NumRows; Y++) {
                            appMemcpy(Dest, Src, RowBytes);
                            Dest += LockedRect.Pitch;
                            Src += RowBytes;
                        }
                    }
                } else if (!RenDev->Use16bitTextures) {
                    Bitmap->GetTextureData(MipIndex, LockedRect.pBits, LockedRect.Pitch, Format,
                        MipIndex >= RenDev->FirstColoredMip);
                }
                if (Data) {
                    delete[] Data;
                    Data = 0;
                    if (MipIndex < NumMips - 1) {
                        if (Expanded) {
                            Data = new BYTE[MipWidth * MipHeight * 4];
                            Bitmap->GetTextureData(MipIndex + 1, Data, MipWidth * 2, Format, 0);
                        } else {
                            Bitmap->GetUTexture()->ConvertDXT(MipIndex + 1, NoDXT1, 0, &Data);
                        }
                    }
                }
                Texture->UnlockRect(MipIndex - FirstMip);
            }
            delete[] Data;
        } else {
            CubeTexture = 0;
            Texture = 0;
        }
    }

    CachedRevision = Source->GetRevision();
    CachedWidth = Width;
    CachedHeight = Height;
    CachedFirstMip = FirstMip;
    CachedMipCount = NumMips;
    CachedFormat = D3DFormat;
    // FAKEMATCH: the original is an unknown late use of Viewport, retail only stores the pointer.
    if (Viewport)
        return Failed;
    return Failed;
}

// Scaffolding for the link, not part of the unit.
void Driver_CacheTexture(FD3DTexture *Texture, FBaseTexture *Source)
{
    if (Texture->CachedRevision != Source->GetRevision() && Texture->Cache(Source))
        return;
    Texture->LastFrameUsed = 1;
}

// Scaffolding for the link, not part of the unit.
void Driver_CacheTarget(FD3DTexture *Texture, FBaseTexture *Source)
{
    Texture->Cache(Source);
    Texture->LastFrameUsed = 2;
}

// The link reads the functions below as context. Other sources record them.

// operator new (0x42e0)
void *operator new(unsigned int Size)
{
    return GMalloc->Malloc(Size, L"new");
}

// operator delete, which the link expands where it is called
void operator delete(void *Data)
{
    GMalloc->Free(Data);
}
