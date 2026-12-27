// player_scene_node.cpp -- the viewport pass of the player's scene node
#include "../engine/stats_render_context.h"
#include "../math/core_math_functions.h"
#include "scene_level_types.h"
#include "../canvas/canvas_constants.h"
#include "../engine/viewport_types.h"
#include "scene_node_types.h"
#include "../canvas/canvas_util.h"
#include "../engine/client_types.h"
#include "../game/hud/hud_types.h"
#include "../engine/interaction_types.h"
#include "../engine/interaction_master.h"
#include "../canvas/canvas_materials.h"
#include "../materials/solid_color_texture.h"
#include "../core/global_temp_objects.h"
#include "../engine/stats_data.h"
#include "../core/output_device.h"

#include "../object/object_factory.h"
#include "../core/core_globals.h"
#include "../engine/engine_globals.h"
#include "render_proxy_materials.h"
void UpdateVertexPools(UViewport *Viewport);

// Static pointers of Render in the original. They are named here because the build binds public
// symbols only.

// Indices of the two script events in the name table.

// APawn::eventFirstPersonRender
void APawn::eventFirstPersonRender(UCanvas *Canvas)
{
    struct { UCanvas *Canvas; } Parms;
    Parms.Canvas = Canvas;
    ProcessEvent(FindFunctionChecked(NAME_FirstPersonRender, 0), &Parms, 0);
}

// AHUD::eventPostRender
void AHUD::eventPostRender(UCanvas *Canvas)
{
    struct { UCanvas *Canvas; } Parms;
    Parms.Canvas = Canvas;
    ProcessEvent(FindFunctionChecked(NAME_PostRender, 0), &Parms, 0);
}

// FPlayerSceneNode::Render
void FPlayerSceneNode::Render(FRenderInterface *RI, UBOOL Clear)
{
    RI->PushState();
    Viewport->Canvas->Update();
    Viewport->Canvas->pCanvasUtil->Flush();
    if (Viewport->InteractionMaster)
        Viewport->InteractionMaster->MasterProcessPreRender(Viewport->Canvas);
    if (Viewport->bLetterBox) {
        RI->Clear(1, FColor(0, 0, 0), 0, 0.f, 0, 0);
        Viewport->AspectRatio = Viewport->DesiredAspectRatio;
        UpdateMatrices();
        FLOAT Height = Viewport->SizeY / Viewport->AspectRatio;
        RI->SetViewport(0, (INT)((Viewport->SizeY - Height) * 0.5f), Viewport->SizeX, (INT)Height);
    }
    FLevelSceneNode::Render(RI, 1);
    if (Viewport->Actor->Pawn)
        Viewport->Actor->Pawn->eventFirstPersonRender(Viewport->Canvas);
    Viewport->DrawPendingView();
    Viewport->Canvas->pCanvasUtil->Flush();
    if (Viewport->bLetterBox) {
        Viewport->AspectRatio = 1.f;
        UpdateMatrices();
        RI->SetViewport(0, 0, Viewport->SizeX, Viewport->SizeY);
    }

    UClient *Client = static_cast<UClient *>(Viewport->Outer);
    bool bFlash = Client->ScreenFlashes != 0;
    FVector One, Zero;
    One.X = GMath_One.Vector->X;
    One.Y = GMath_One.Vector->Y;
    One.Z = GMath_One.Vector->Z;
    Zero.X = GMath_Zero.Vector->X;
    Zero.Y = GMath_Zero.Vector->Y;
    Zero.Z = GMath_Zero.Vector->Z;
    FPlane FlashScale(bFlash ? Viewport->Actor->FlashScale : One, 0.f);
    FPlane FlashFog(bFlash ? Viewport->Actor->FlashFog : Zero, 0.f);
    FlashScale.X = Clamp(FlashScale.X, 0.f, 1.f);
    FlashFog.X = Clamp(FlashFog.X, 0.f, 1.f);
    FlashFog.Y = Clamp(FlashFog.Y, 0.f, 1.f);
    FlashFog.Z = Clamp(FlashFog.Z, 0.f, 1.f);
    if (FlashScale.X < 1.f) {
        static FSolidColorTexture Texture(FColor(128, 128, 128));
        if (!FlashProxy) {
            FlashProxy = static_cast<UProxyBitmapMaterial *>(
                ConstructObject(&UProxyBitmapMaterial::PrivateStaticClass, UObject::GObjTransientPkg));
            GGlobalTempObjects->AddReference((UObject **)&FlashProxy);
            FlashProxy->SetTextureInterface(&Texture);
        }
        if (!FlashBlend) {
            FlashBlend = static_cast<UFinalBlend *>(
                ConstructObject(&UFinalBlend::PrivateStaticClass, UObject::GObjTransientPkg));
            GGlobalTempObjects->AddReference((UObject **)&FlashBlend);
            FlashBlend->FrameBufferBlending = 2;
            FlashBlend->Material = FlashProxy;
            FlashBlend->ZWrite = 0;
        }
        FCanvasUtil(&Viewport->RenderTarget, RI).DrawTile(
            0.f, 0.f, Viewport->SizeX, Viewport->SizeY, 0.f, 0.f, 0.f, 0.f, 0.f, FlashBlend,
            FColor(FPlane(FlashFog, 1.f - FlashScale.X)));
    }
    GUglyHackFlags |= 1;
    if (Viewport->Actor->myHUD)
        Viewport->Actor->myHUD->eventPostRender(Viewport->Canvas);
    Viewport->Canvas->pCanvasUtil->Flush();
    GUglyHackFlags &= ~1;
    if (Viewport->InteractionMaster)
        Viewport->InteractionMaster->MasterProcessPostRender(Viewport->Canvas);
    GStats.Render(Viewport, Level->Engine);
    UpdateVertexPools(Viewport);
    Viewport->Canvas->pCanvasUtil->Flush();
    RI->PopState();
}
