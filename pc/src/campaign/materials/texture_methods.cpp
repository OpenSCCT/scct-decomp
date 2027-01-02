// texture_methods.cpp -- UTexture: its frames, its sizes and its way to a render device
#include "static_textures.h"
#include "../core/feedback_context.h"
#include "../core/output_device.h"
#include "../engine/editor_globals.h"
#include "../engine/engine_clock.h"

// UTexture::UTexture: an empty texture and what a render device sees of it. An object that is read from a package has
// its values already.
UTexture::UTexture()
{
    RenderInterface = new(L"FStaticTexture") FStaticTexture(this);
    if (!(GUglyHackFlags & 8)) {
        MipZero = FColor(64, 128, 64, 0);
        Format = TEXF_P8;
        Palette = 0;
        UBits = 0;
        VBits = 0;
        USize = 0;
        VSize = 0;
        MaxColor = FColor(255, 255, 255, 255);
    }
    InternalTime = EngineSeconds();
    runtimeDownsizeStep = 0;
    Specular = 1.0f;
}

// UTexture::GetSimpleBitmap: the texture itself; it says whether its texels are masked. The name is from material.h.
UBitmapMaterial *UTexture::GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked, BYTE &AlphaRef,
                                           UBOOL &Blended)
{
    if (!Masked && (bMasked || bAlphaTexture)) {
        Masked = 1;
        AlphaRef = bAlphaTexture ? 0 : 127;
    }
    return this;
}

// UTexture::NextFrame: shows the next texture of the animation, or the first one again. The name is invented.
void UTexture::NextFrame()
{
    if (!AnimCurrent)
        AnimCurrent = this;
    AnimCurrent = AnimCurrent->AnimNext;
    if (!AnimCurrent)
        AnimCurrent = this;
}

// UTexture::UpdateDevice: gives the device new texels. The name is invented.
UBOOL UTexture::UpdateDevice(UTextureDevice *Device, INT Option1, INT Option2)
{
    return Device->UpdateTexture(GetRenderInterface(), Option1, Option2);
}

// UTexture::Update: lets the time run to the given one. The name is invented.
void UTexture::Update(DOUBLE Time)
{
    if (Time != InternalTime) {
        if (bRealtime)
            bRealtimeChanged = 1;
        Tick(Time - InternalTime);
        InternalTime = Time;
    }
}

// UTexture::GetFirstMip: the largest size that the detail settings of the player let through, 0 without a client
INT UTexture::GetFirstMip()
{
    return GClient ? Min<INT>((&GClient->TextureDetail)[LODSet - 1], Mips.ArrayNum - 1) : 0;
}

// UTexture::Get: the texture of the animation that shows at a time
UBitmapMaterial *UTexture::Get(DOUBLE Time, UViewport *Viewport, INT Option)
{
    Update(Time);
    return AnimCurrent ? AnimCurrent : this;
}

// UTexture::LoadMips: reads the texels of all sizes from the package. The name is invented.
void UTexture::LoadMips()
{
    for (INT i = 0; i < Mips.ArrayNum; i++)
        Mips(i).DataArray.Load();
}

// UTexture::UnloadMips: gives the memory of all sizes back. The name is invented.
void UTexture::UnloadMips()
{
    for (INT i = 0; i < Mips.ArrayNum; i++) {
        Mips(i).DataArray.Unload();
        Mips(i).DataArray.Empty();
    }
}

// UTexture::Clear: fills the texels of all sizes with 0
void UTexture::Clear(DWORD ClearFlags)
{
    if (ClearFlags & 2) {
        for (INT i = 0; i < Mips.ArrayNum; i++)
            Mips(i).Clear();
    }
}

// UTexture::Tick: shows the next textures of the animation that the time and its frame rates ask for
void UTexture::Tick(FLOAT DeltaSeconds)
{
    Prime();
    if (MaxFrameRate == 0.0f) {
        NextFrame();
    } else if (DeltaSeconds < 0.0f) {
        Accumulator = 0.0f;
        InternalTime += DeltaSeconds;
    } else {
        FLOAT MinTime = 1.0f / Clamp(MaxFrameRate, 0.1f, 100.0f);
        FLOAT MaxTime = 1.0f / Clamp(MinFrameRate, 0.1f, 100.0f);
        Accumulator += DeltaSeconds;
        if (Accumulator < MinTime) {
            return;
        } else if (Accumulator < MaxTime) {
            NextFrame();
            Accumulator = 0.0f;
        } else {
            NextFrame();
            Accumulator -= MaxTime;
            if (Accumulator > MaxTime)
                Accumulator = MaxTime;
        }
    }
}

// UTexture::CheckTextures: the editor warns of a texture for the processor without its mark. The name is from
// material.h.
void UTexture::CheckTextures()
{
    if (GIsEditor && CPUTexture && !CPUTexture->bCPUTexture)
        GWarn->AddMapWarning(0, 0, *FString::Printf(L"bCPUTexture flag missing (%s)", CPUTexture->GetPathName()));
}
