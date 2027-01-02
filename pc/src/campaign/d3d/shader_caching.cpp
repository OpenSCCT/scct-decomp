// shader_caching.cpp -- draws once with every shader of a level while its loading screen shows
#include "../actor/controllers.h"
#include "../actor/level_infos.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"
#include "../engine/engine.h"
#include "../engine/viewport.h"
#include "../input/interactions.h"
#include "d3d_render_device.h"
#include "d3d_resources.h"

// 0x111c8b58: how many frames stay hidden, or -1. The name is invented.
extern INT GFramesToSkip;

INT Unk_10963180();     // what Unk_1095dda0 stored for the other player, or 0
INT Unk_1095dda0(INT Value, INT Flag);

// VIEW: part of USCMagmaInteraction, to be joined with menus/magma_interaction.h
class UMenuInteraction : public UInteraction {
public:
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
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    // slot 40, the name is invented
    virtual void ShowMessage(UBOOL Show, const FString &Text, INT Option);
};

// The menu that shows the messages. The name is invented.
static __forceinline UMenuInteraction *GetMenu(UViewport *Viewport)
{
    return (UMenuInteraction *)Viewport->MenuInteraction;
}

// VIEW: part of FColor, to be joined with math/core_math.h. This one has a copy constructor: the
// caller of Clear builds it in place.
struct FClearColor {
    DWORD Value;

    FClearColor(DWORD InValue) : Value(InValue) {}
    FClearColor(const FClearColor &Color) : Value(Color.Value) {}
};

// VIEW: part of FRenderInterface, to be joined with render/render_interface.h
class FClearInterface {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void Clear(UBOOL UseColor, FClearColor Color, UBOOL UseDepth, FLOAT Depth,
                       UBOOL UseStencil, DWORD Stencil);
};

// Gives all sixteen switches of the pixel shader to the device. The name is invented.
static __forceinline void SetPixelShaderOptions(UD3DRenderDevice *RenDev, const UBOOL *Values)
{
    if (RenDev->ShaderLevel != 2 && RenDev->ShaderLevel != 3) {
        RenDev->Device->SetPixelShaderConstantB(0, Values, 16);
    } else {
        appMemcpy(RenDev->PixelShaderOptions, Values, sizeof(RenDev->PixelShaderOptions));
        RenDev->PixelShaderChanged = 1;
    }
}

// UD3DRenderDevice::Unk_386c20: shows a message and a bar and draws with some or all shaders of
// the level. unk_4cc8 says that there are shaders to draw with and unk_4cc9 that this happens now.
// unk_4ccc counts the frames before the start and unk_4cd0 the shaders that are done.
void UD3DRenderDevice::Unk_386c20()
{
    if (GIsEditor || !unk_4cc8) {
        unk_4cc9 = false;
        return;
    }
    ALevelInfo *Level = RenderInterface.Viewport->Actor->Level;
    DWORD Count = Level->BM_ShaderBools.Num();
    if (Count == 0) {
        unk_4cc8 = false;
        unk_4cc9 = false;
        return;
    }
    bool bOnline = GEngine->IsOnlineGame() != 0;
    if (!bOnline && ShaderLevel < 4) {
        unk_4cc9 = false;
        return;
    }
    if (bOnline && ShaderLevel < 4) {
        // guess: this computer has no such shaders and waits for the one of the teammate
        if (!Unk_10963180() && ((DWORD)unk_4ccc == 0 || (DWORD)unk_4ccc > 7)) {
            unk_4ccc = 0;
            unk_4cc9 = false;
            return;
        }
        unk_4cc9 = true;
        if (unk_4ccc == 0) {
            FString Text = Localize(L"PAUSEMENU", L"GameOverWaitingTeammate",
                                    L"Localization\\InGameMenus", 0, 0, 1);
            GetMenu(RenderInterface.Viewport)->ShowMessage(1, Text, 0);
        }
        if (unk_4ccc == 7) {
            FString Text = L"";
            GetMenu(RenderInterface.Viewport)->ShowMessage(0, Text, 0);
        }
        if ((DWORD)unk_4ccc < 7) {
            FLOAT ScaleX = TargetWidth / 640.f;
            FLOAT ScaleY = TargetHeight / 480.f;
            FLOAT X = ScaleX * 215.25f;
            FLOAT Y = ScaleY * 224.25f;
            FLOAT Width = ScaleX * 211.f;
            FLOAT Height = ScaleY * 4.f;
            FLOAT Progress = (DWORD)unk_4ccc / 6.f;
            DrawQuad(X, Y, Progress * Width + X, Height + Y, 0.f, 0.f, 1.f, 1.f, 0.8156863f,
                     0.8862745f, 0.6862745f);
        }
        unk_4ccc++;
        return;
    }
    unk_4cc9 = true;
    if (unk_4ccc == 0) {
        {
            FString Text = Localize(L"SAVELOAD", L"CachingShaders", L"Localization\\System",
                                    0, 0, 1);
            GetMenu(RenderInterface.Viewport)->ShowMessage(1, Text, 0);
        }
        unk_4ccc++;
        unk_4cd0 = 0;
        return;
    }
    DWORD Wait = bOnline ? 1 : 5;
    if ((DWORD)unk_4ccc <= Wait) {
        unk_4ccc++;
        return;
    }
    if (unk_4cd0 == 0 || bOnline)
        RenderInterface.VirtualSlot76(TargetWidth, TargetHeight);

    // The shaders of model 3 and the vertices for each of the four kinds.
    DWORD VertexShaderIndices[4] = { 1, 13, 5, 17 };
    DWORD PixelShaderIndices[4] = { 4, 25, 5, 25 };
    DWORD Strides[4] = { 28, 28, 36, 28 };
    Device->SetVertexShaderConstantF(8, FMatrix::Identity.M[0], 4);
    UINT i;
    for (i = 1; i <= 19; i++)
        SetPixelShaderConstant(i, 0.123f, 0.321f, 0.345f, 0.145f);
    for (i = 0; i <= 2; i++)
        SetTexture(i, RenderInterface.GetTexture(RenderInterface.GetSharedTexture(1))->Texture);
    SetTexture(3, RenderInterface.GetTexture(RenderInterface.GetSharedTexture(2))->CubeTexture);
    for (i = 4; i <= 12; i++)
        SetTexture(i, RenderInterface.GetTexture(RenderInterface.GetSharedTexture(1))->Texture);

    // An online game does a fifth of them each time.
    DWORD Most = (Count + 4) / 5;
    if (!bOnline)
        Most = Count;
    DWORD Num = Min<DWORD>(Count - unk_4cd0, Most);
    for (DWORD n = 0; n < Num; n++, unk_4cd0++) {
        if (n == 0 || Num == n || (!bOnline && n % 10 == 0)) {
            // Shows how far it is.
            SetRenderState(D3DSI_ZEnable, 1);
            SetRenderState(D3DSI_StencilEnable, 1);
            SetCullMode(D3DCULL_CCW, D3DCULL_CW);
            if (unk_4d4c)
                SetTargets(BackBuffer, DepthBuffer);
            else
                SetRenderState(D3DSI_ColorWriteEnable, 0xf);
            FLOAT ScaleX = TargetWidth / 640.f;
            FLOAT ScaleY = TargetHeight / 480.f;
            FLOAT X = ScaleX * 215.25f;
            FLOAT Width = ScaleX * 211.f;
            FLOAT Y = ScaleY * 224.25f;
            FLOAT Height = ScaleY * 4.f;
            FLOAT Progress = (FLOAT)(DWORD)unk_4cd0 / (FLOAT)(Count - 1);
            RenderInterface.VirtualSlot77(TargetWidth, TargetHeight);
            RenderInterface.Viewport->InteractionMaster->ProcessPostRender(
                RenderInterface.Viewport);
            DrawQuad(X, Y, Progress * Width + X, Height + Y, 0.f, 0.f, 1.f, 1.f, 0.8156863f,
                     0.8862745f, 0.6862745f);
            Device->EndScene();
            Present(RenderInterface.Viewport, 0);
            ((FClearInterface *)&RenderInterface)->Clear(1, FClearColor(0), 0, 0.f, 0, 0);
            Device->BeginScene();
            if (unk_4d4c)
                SetTargets(HdrSceneSurface, HdrDepth);
            else
                SetRenderState(D3DSI_ColorWriteEnable, 7);
            SetRenderState(D3DSI_ZEnable, 0);
            SetRenderState(D3DSI_StencilEnable, 0);
            SetRenderState(D3DSI_CullMode, D3DCULL_NONE);
        }

        // One number holds the switches of both shaders and the kind.
        UBOOL VertexOptions[8];
        UBOOL PixelOptions[16];
        DWORD Bools = Level->BM_ShaderBools(unk_4cd0);
        INT Bit = 0;
        UINT j;
        for (j = 0; j < 16; j++) {
            PixelOptions[j] = (Bools & (1 << Bit)) >> Bit;
            Bit++;
        }
        for (j = 0; j < 8; j++) {
            VertexOptions[j] = (Bools & (1 << Bit)) >> Bit;
            Bit++;
        }
        DWORD Kind = (Bools & (3 << Bit)) >> Bit;
        {
            FD3DStreamSource Sources[2] = { FD3DStreamSource(ExtraVertices[Kind], Strides[Kind]),
                                            FD3DStreamSource(ExtraVertices2, 4) };
            SetStreams(Sources, Kind == 3 ? 2 : 1, QuadIndices, 0);
        }
        SetVertexShader3(VertexShaderIndices[Kind], Kind);
        SetPlainPixelShader3(PixelShaderIndices[Kind]);
        Device->SetVertexShaderConstantB(0, VertexOptions, 8);
        SetPixelShaderOptions(this, PixelOptions);
        DrawPrimitive(D3DPT_TRIANGLESTRIP, 0, 2);
        PixelOptions[15] = 1;
        SetPixelShaderOptions(this, PixelOptions);
        DrawPrimitive(D3DPT_TRIANGLESTRIP, 0, 2);
    }

    for (i = 0; i <= 12; i++)
        SetTexture(i, 0);
    SetRenderState(D3DSI_ZEnable, 1);
    SetRenderState(D3DSI_StencilEnable, 1);
    SetCullMode(D3DCULL_CCW, D3DCULL_CW);
    if (unk_4d4c)
        SetTargets(BackBuffer, DepthBuffer);
    else
        SetRenderState(D3DSI_ColorWriteEnable, 0xf);
    if (Count == unk_4cd0) {
        if (bOnline)
            Unk_1095dda0(0, 1);
        {
            FString Text = L"";
            GetMenu(RenderInterface.Viewport)->ShowMessage(0, Text, 0);
        }
        RenderInterface.VirtualSlot77(TargetWidth, TargetHeight);
        unk_4cc8 = false;
        unk_4ccc = 0;
        return;
    }
    GFramesToSkip = 0;
}
