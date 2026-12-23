// versus_player_scene_node_render.cpp -- the viewport pass of the player's scene node
#include "versus_stats_render_context.h"
#include "versus_scene_level_types.h"
#include "versus_canvas.h"
#include "versus_viewport_types.h"
#include "versus_scene_node_types.h"
#include "versus_canvas_util.h"
#include "versus_client_types.h"
#include "versus_hud_types.h"
#include "versus_interaction_types.h"
#include "versus_interaction_master.h"
#include "versus_canvas_materials.h"
#include "versus_solid_color_texture.h"
#include "versus_global_temp_objects.h"
#include "versus_stats_data.h"

extern FOutputDevice *GError;
#include "versus_object_factory.h"
#include "versus_core_globals.h"
extern UObject *GObjTransientPkg;
extern UGlobalTempObjects *GGlobalTempObjects;
extern const FVector &GMath_One;
extern const FVector &GMath_Zero;
void UpdateVertexPools(UViewport *Viewport);

// Static pointers of Render in the original. They are named here because the build binds public
// symbols only.
extern UProxyBitmapMaterial *FlashProxy;    // 0x10ccad34, invented name
extern UFinalBlend *FlashBlend;             // 0x10ccad30, invented name

// Indices of the two script events in the name table.
static const EName NAME_FirstPersonRender = (EName)2843;
static const EName NAME_PostRender = (EName)2844;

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
    One.X = GMath_One.X;
    One.Y = GMath_One.Y;
    One.Z = GMath_One.Z;
    Zero.X = GMath_Zero.X;
    Zero.Y = GMath_Zero.Y;
    Zero.Z = GMath_Zero.Z;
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
                ConstructObject(&UProxyBitmapMaterial::PrivateStaticClass, GObjTransientPkg));
            GGlobalTempObjects->AddReference((UObject **)&FlashProxy);
            FlashProxy->SetTextureInterface(&Texture);
        }
        if (!FlashBlend) {
            FlashBlend = static_cast<UFinalBlend *>(
                ConstructObject(&UFinalBlend::PrivateStaticClass, GObjTransientPkg));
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
