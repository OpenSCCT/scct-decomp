// texture_loading.cpp -- UTexture: how it is stored in a package and what is made of it afterwards
#include "static_textures.h"
#include "../core/app_text.h"
#include "../engine/editor_globals.h"
#include "../engine/engine.h"
#include "../engine/engine_clock.h"

struct FStreamEntry;
FStreamEntry *FindStreamEntry(UTexture *Texture);       // 0x7c490

// Whether the render device does without the textures of shader model 3. The name is invented.
// FAKEMATCH: SupportsShaderModel3 returns a bool, which the shared header does not say.
#define HAS_NO_SHADER_MODEL3()                                  \
    (!(BYTE)GClient->Engine->GRenDev->SupportsShaderModel3() && !GClient->Engine->GRenDev->VirtualSlot35())

// The memory for one more size at the end of the list; retail calls it here, so that its body may not be seen.
template<> void *operator new(unsigned int Size, TArray<FMipmap> &Array);               // 0x67320
// The same for one more colour
template<> void *operator new(unsigned int Size, TArray<FColor> &Array);                // 0x672d0

// Whether a file of the texture streamer holds the texels of a texture that is being loaded. The name is invented.
inline UBOOL IsStreamed(UTexture *Texture, FArchive &Ar)
{
    if (!GIsEditor && Ar.IsLoading() && FindStreamEntry(Texture))
        return 1;
    return 0;
}

// Reads or writes all sizes of a texture. With bToDevice their texels go to the render device at once if it can take
// them. The name is invented.
static void SerializeMips(FArchive &Ar, TArray<FMipmap> &Mips, UBOOL bToDevice)
{
    UBOOL OldLoadToDevice = GLoadToDevice;
    Mips.CountBytes(Ar);
    INT NumMips;
    if (Ar.IsLoading()) {
        Ar << *(FCompactIndex *)&NumMips;
        Mips.Empty(NumMips);
        if (bToDevice && GDeviceCanLoad)
            GLoadToDevice = 1;
        for (INT i = 0; i < NumMips; i++) {
            UBOOL OldLazyLoad = GLazyLoad;
            if (GUglyHackFlags & 8)
                GLazyLoad = 0;
            Ar << *new(Mips) FMipmap;
            GLazyLoad = OldLazyLoad;
        }
    } else {
        NumMips = Mips.ArrayNum;
        Ar << *(FCompactIndex *)&NumMips;
        for (INT i = 0; i < Mips.ArrayNum; i++)
            Ar << Mips(i);
    }
    GLoadToDevice = OldLoadToDevice;
}

// UTexture::Serialize: reads or writes the texture with all of its sizes
void UTexture::Serialize(FArchive &Ar)
{
    if (bShaderModel3 || bCPUTexture || bIsHiResTexture)
        bStreamable = 0;
    if (Ar.IsSaving() && !GSaveCacheIds)
        TexVerNumber++;
    UBitmapMaterial::Serialize(Ar);
    if (!GIsEditor && Ar.IsLoading() && appStristr(GetName(), L"fisheye"))
        bCPUTexture = 1;
    if ((Ar.IsSaving() || Ar.IsLoading()) && bParametric) {
        for (INT i = 0; i < Mips.ArrayNum; i++)
            Mips(i).DataArray.Empty();
    }
    UBOOL bStreamed = IsStreamed(this, Ar);
    UBOOL bToDevice = bStreamed;
    if (!GIsEditor && Ar.IsLoading() && bShaderModel3 && HAS_NO_SHADER_MODEL3())
        bToDevice = 1;
    SerializeMips(Ar, Mips, bToDevice);
    if ((Ar.IsSaving() || Ar.IsLoading()) && bParametric) {
        for (INT i = 0; i < Mips.ArrayNum; i++) {
            INT Size = Mips(i).USize * Mips(i).VSize;
            Mips(i).DataArray.Empty(Size);
            Mips(i).DataArray.AddZeroed(Size);
        }
    }
    if (!GIsEditor && Ar.IsLoading() && bShaderModel3 && HAS_NO_SHADER_MODEL3()) {
        UnloadMips();
        Mips.Empty();
        Palette = 0;
    }
    if (!GIsEditor && Ar.IsLoading() && AnimNext && MaxFrameRate == 0.0f)
        MaxFrameRate = 30.0f;
}

// UTexture::PostLoad: gives a texture without a palette a grey one and brings its values into their limits
void UTexture::PostLoad()
{
    UBitmapMaterial::PostLoad();
    if (bShaderModel3 || bIsHiResTexture)
        bStreamable = 0;
    if (bCPUTexture) {
        bStreamable = 0;
        LoadMips();
    }
    if (!Palette) {
        if (Format == TEXF_P8) {
            Palette = new(GetOuter()) UPalette;
            for (INT i = 0; i < 256; i++) {
                TArray<FColor> &Colors = Palette->Colors;
                INT Index = Colors.Add();
                new(&Colors(Index)) FColor(i, i, i, 0);
            }
        } else if (Format == TEXF_P4) {
            Palette = new(GetOuter()) UPalette;
            for (INT i = 0; i < 16; i++)
                new(Palette->Colors) FColor(i << 4, i << 4, i << 4, 0);
        } else if (Format == TEXT_RGBA32_4) {
            Palette = new(GetOuter()) UPalette;
            for (INT i = 0; i < 16; i++)
                new(Palette->Colors) FColor(i << 4, i << 4, i << 4, 0);
        } else if (Format == TEXT_RGBA32_8) {
            Palette = new(GetOuter()) UPalette;
            for (INT i = 0; i < 256; i++)
                new(Palette->Colors) FColor(i, i, i, 0);
        }
    }
    UClamp = Clamp(UClamp, 0, USize);
    VClamp = Clamp(VClamp, 0, VSize);
    Accumulator = 0.0f;
    InternalTime = EngineSeconds();
}
