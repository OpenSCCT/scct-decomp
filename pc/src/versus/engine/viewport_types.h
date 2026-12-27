#ifndef VERSUS_ENGINE_VIEWPORT_TYPES_H
#define VERSUS_ENGINE_VIEWPORT_TYPES_H

#include "../materials/base_texture.h"
#include "../core/exec.h"
#include "../render/render_targets.h"

class APlayerController;
class UCanvas;
class UInteraction;
class FRenderInterface;

class AActor;
class URenderDevice;
class UViewport;

// The viewport owns its render target. Its cache ID and owner are set by UViewport's constructor.
#pragma pack(push, 4)
#pragma pack(pop)

#include "../math/plane_array.h"
#include "player.h"

class UViewport : public UPlayer {
public:
    virtual void ReadInput(FLOAT DeltaSeconds);
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void Present();
    UCanvas *Canvas;
    BYTE unk_6c[4];
    URenderDevice *RenDev;
    BYTE unk_74[0x80 - 0x74];
    UnnamedPlaneArray_68dc0 RenderEntries;
    BYTE unk_8c[0xa0 - 0x8c];
    INT SizeX, SizeY;
    BYTE unk_a8[4];
    FLOAT AspectRatio;
    BYTE unk_b0[8];
    INT ColorBytes;
    BYTE unk_bc[0xe4 - 0xbc];
    FViewportRenderTarget RenderTarget;
    BYTE unk_f4[0x114 - 0xf4];
    UBOOL bLetterBox;
    FLOAT DesiredAspectRatio;
    BYTE unk_11c[0x130 - 0x11c];
    DOUBLE CurrentTime;
    BYTE unk_138[0x140 - 0x138];
    FRenderInterface *RI;
    BYTE unk_144[4];
    BYTE NextStencilBit;
    BYTE unk_149[3];
    UBOOL Precaching;
    UBOOL PendingPresent;
    UBOOL bHitTesting;
    BYTE unk_158[0x18c - 0x158];
    AActor *FirstPersonActor;

    void Precache();
    void DrawPendingView();
    void UpdateScreenEffects();
};

#endif
