// level_scene_node_render.cpp -- drawing a level through one scene node (Versus)

#include "level_scene_node.h"
#include "../math/clipping_planes.h"
#include "render_proxy_materials.h"

// The distance, 32765, that fog ends at in a zone without distance fog.

// Static pointers of the function below in the original. They are named here because the build
// binds public symbols only.

// FLevelSceneNode::Render, 0x115da0
void FLevelSceneNode::Render(FRenderInterface *RI, UBOOL Nested)
{
    if (!StencilFillTexture) {
        StencilFillTexture = static_cast<UProxyBitmapMaterial *>(
            ConstructObject(&UProxyBitmapMaterial::PrivateStaticClass, UObject::GObjTransientPkg));
        GGlobalTempObjects->AddReference((UObject **)&StencilFillTexture);
        static FSolidColorTexture Texture(FColor(0, 0, 0));
        StencilFillTexture->SetTextureInterface(&Texture);
    }
    if (!StencilFillMaterial) {
        StencilFillMaterial = static_cast<UFinalBlend *>(
            ConstructObject(&UFinalBlend::PrivateStaticClass, UObject::GObjTransientPkg));
        GGlobalTempObjects->AddReference((UObject **)&StencilFillMaterial);
        StencilFillMaterial->Material = StencilFillTexture;
        StencilFillMaterial->FrameBufferBlending = FB_Invisible;
        StencilFillMaterial->ZWrite = 1;
        StencilFillMaterial->ZTest = 0;
    }

    RI->PushState();
    if (StencilRef && Viewport->RenDev->unk_5c) {
        RI->SetStencilOp(6, StencilRef, StencilRef, 1, 1, 7, 0);
        FCanvasUtil(&Viewport->RenderTarget, RI)
            .DrawTile(0.f, 0.f, Viewport->SizeX, Viewport->SizeY, 0.f, 0.f, 0.f, 0.f, 1.f,
                      StencilFillMaterial, FColor(0, 0, 0));
    }

    if (Viewport->Actor->RendMap != REN_EMF && Viewport->Actor->RendMap != REN_Heat &&
        Viewport->Actor->RendMap != REN_23) {
        APlayerController *Player = Viewport->Actor;
        AZoneInfo *Zone = Level->GetZoneActor(ViewZone);
        if (!Parent && Player) {
            if (Player->LastZone != ViewZone) {
                if (Zone->bDistanceFog && Player->LastDistanceFogStart == GFarClippingPlane)
                    Player->LastDistanceFogColor = Zone->DistanceFogColor;
                if (Player->LastZone == 0) {
                    Player->TimeSinceLastFogChange = Zone->DistanceFogBlendTime;
                } else if ((Player->LastViewOrigin - ViewOrigin).GetAbsMax() > 100.f) {
                    Player->TimeSinceLastFogChange = Zone->DistanceFogBlendTime;
                } else {
                    AZoneInfo *LastZone = Level->GetZoneActor(Player->LastZone);
                    if (!Zone->bDistanceFog && !LastZone->bDistanceFog) {
                        Player->TimeSinceLastFogChange = Zone->DistanceFogBlendTime;
                    } else {
                        if (Player->TimeSinceLastFogChange < LastZone->DistanceFogBlendTime) {
                            FLOAT Alpha = LastZone->DistanceFogBlendTime != 0.f
                                ? Player->TimeSinceLastFogChange / LastZone->DistanceFogBlendTime
                                : 1.f;
                            Player->LastDistanceFogStart +=
                                (LastZone->DistanceFogStart - Player->LastDistanceFogStart) * Alpha;
                            Player->LastDistanceFogEnd +=
                                (LastZone->DistanceFogEnd - Player->LastDistanceFogEnd) * Alpha;
                            Player->LastDistanceFogColor.R =
                                LerpByte(Player->LastDistanceFogColor.R,
                                         LastZone->DistanceFogColor.R, Alpha);
                            Player->LastDistanceFogColor.G =
                                LerpByte(Player->LastDistanceFogColor.G,
                                         LastZone->DistanceFogColor.G, Alpha);
                            Player->LastDistanceFogColor.B =
                                LerpByte(Player->LastDistanceFogColor.B,
                                         LastZone->DistanceFogColor.B, Alpha);
                        }
                        Player->TimeSinceLastFogChange = 0.f;
                    }
                }
                Player->LastZone = ViewZone;
            }
            Player->LastViewOrigin = ViewOrigin;

            FLOAT Alpha = Zone->DistanceFogBlendTime != 0.f
                ? Player->TimeSinceLastFogChange / Zone->DistanceFogBlendTime
                : 1.f;
            FLOAT TargetStart;
            FLOAT TargetEnd;
            FColor TargetColor;
            if (Zone->bDistanceFog) {
                TargetStart = Zone->DistanceFogStart;
                TargetEnd = Zone->DistanceFogEnd;
                TargetColor = Zone->DistanceFogColor;
            } else {
                TargetStart = GFarClippingPlane - 1.f;
                TargetEnd = GFarClippingPlane;
                TargetColor = Player->LastDistanceFogColor;
            }
            if (Alpha >= 1.f || ViewZone == 0) {
                Player->LastDistanceFogStart = TargetStart;
                Player->LastDistanceFogEnd = TargetEnd;
                Player->LastDistanceFogColor = TargetColor;
                Player->TimeSinceLastFogChange = 1000000.f;
                Alpha = 1.f;
            }
            FLOAT FogStart = Player->LastDistanceFogStart +
                (TargetStart - Player->LastDistanceFogStart) * Alpha;
            FLOAT FogEnd = Player->LastDistanceFogEnd +
                (TargetEnd - Player->LastDistanceFogEnd) * Alpha;
            FColor FogColor;
            FogColor.R = LerpByte(Player->LastDistanceFogColor.R, TargetColor.R, Alpha);
            FogColor.G = LerpByte(Player->LastDistanceFogColor.G, TargetColor.G, Alpha);
            FogColor.B = LerpByte(Player->LastDistanceFogColor.B, TargetColor.B, Alpha);
            Player->CurrentDistanceFogEnd = FogEnd;
            RI->SetDistanceFog(Zone->bDistanceFog || Alpha < 1.f, FogStart, FogEnd, FogColor);
        } else {
            RI->SetDistanceFog(Zone->bDistanceFog, Zone->DistanceFogStart, Zone->DistanceFogEnd,
                               Zone->DistanceFogColor);
        }
    } else if (Viewport->Actor->RendMap == REN_EMF) {
        RI->SetDistanceFog(1, 1500.f, 2000.f, FColor(255, 218, 133));
    }

    if (Nested) {
        FMemMark Mark(GSceneMem);
        RenderLevelScene(this, RI);
        Mark.Pop();
    } else {
        RenderLevelScene(this, RI);
    }

    if (StencilRef && Viewport->RenDev->unk_5c) {
        FCanvasUtil(&Viewport->RenderTarget, RI)
            .DrawTile(0.f, 0.f, Viewport->SizeX, Viewport->SizeY, 0.f, 0.f, 0.f, 0.f, 1.f,
                      StencilFillMaterial, FColor(0, 0, 0));
    }
    if (GStatGraph)
        GStatGraph->Render(Viewport, RI);
    RI->PopState();
}

// The bodies are those of the recorded functions at the offsets given.

// The link reads the functions below as context. Other sources record them.

// ULevel::GetZoneActor
__declspec(noinline) AZoneInfo *ULevel::GetZoneActor(INT iZone)
{
    AZoneInfo *Zone;
    if (iZone < Model->Zones.Num() && (Zone = Model->Zones(iZone).ZoneActor) != 0)
        return Zone;
    return (AZoneInfo *)Actors(0);
}

// LerpByte
__declspec(noinline) INT LerpByte(const BYTE &A, const BYTE &B, FLOAT Alpha)
{
    return (INT)((B - A) * Alpha + A);
}

INT NextGraphLine(INT Line);
void DrawGraphLine(FStatGraph *Graph, INT First, INT Second, INT Third);

// FAKEMATCH: the original is FStatGraph::Render, 0x135050. The stand-in keeps the graph in ebp as
// the original does, which leaves the graph and the render interface on the stack and the viewport
// in ecx.
__declspec(noinline) void FStatGraph::Render(UViewport *Viewport, FRenderInterface *RI)
{
    if (bHideGraph)
        return;
    INT First = NextGraphLine(0);
    FCanvasUtil Canvas(&Viewport->RenderTarget, RI);
    INT SizeX = Viewport->SizeX;
    INT SizeY = Viewport->SizeY;
    for (INT i = First; i < SizeX; i++)
        for (INT j = i; j < SizeY; j++) {
            INT Line = NextGraphLine(i + j);
            DrawGraphLine(0, i, j, Line);
            DrawGraphLine(0, j, Line, i);
            DrawGraphLine(0, Line, j, i);
        }
    DrawGraphLine(this, 0, 0, 0);
}
