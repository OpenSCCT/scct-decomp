// versus_actor_sprite_render.cpp -- draws an actor as a sprite that faces the camera (Versus)
#include "versus_actor_sprite_render.h"

// RenderSprite: the size of the sprite is its texture's width times the actor's draw scale. The
// height takes the width as well, as retail calls the same virtual function for both.
void RenderSprite(AActor *Actor, FSceneNode *SceneNode, FRenderInterface *RI)
{
    if (RI->CurrentPass == 7 || RI->CurrentPass == 8 || RI->CurrentPass == 2)
        return;
    if (SceneNode->Viewport->Actor->RendMap == REN_23)
        return;

    FVector XAxis = SceneNode->CameraX.SafeNormal() * Actor->DrawScale * Actor->DrawScale3D.X
        * Actor->Texture->MaterialUSize() * 0.5f;
    FVector YAxis = -SceneNode->CameraY.SafeNormal() * Actor->DrawScale * Actor->DrawScale3D.Y
        * Actor->Texture->MaterialUSize() * 0.5f;
    FPlane Color(0.5f, 0.5f, 0.5f, 1.f);
    FCoronaVertexStream Stream;
    FColor VertexColor(Color);
    FVector Location = Actor->Location;
    UMaterial *Material = Actor->Texture;
    UTexture *Texture = Cast<UTexture>(Material);

    if (Texture) {
        static UFinalBlend *FinalBlend;
        if (!FinalBlend) {
            FinalBlend = (UFinalBlend *)ConstructObject(&UFinalBlend::PrivateStaticClass,
                                                        GObjTransientPkg);
            GGlobalTempObjects->AddReference((UObject **)&FinalBlend);
        }
        FinalBlend->Material = Texture;
        FinalBlend->TwoSided = 1;
        if (Texture->bMasked || Actor->Style == STY_Masked) {
            FinalBlend->FrameBufferBlending = FB_Overwrite;
            FinalBlend->ZWrite = 1;
            FinalBlend->ZTest = 1;
            FinalBlend->AlphaTest = 1;
            FinalBlend->AlphaRef = 127;
        } else if (Texture->bAlphaTexture) {
            FinalBlend->FrameBufferBlending = FB_AlphaBlend;
            FinalBlend->ZWrite = 0;
            FinalBlend->ZTest = 1;
            FinalBlend->AlphaTest = 1;
            FinalBlend->AlphaRef = 0;
        } else if (Actor->Style == STY_Translucent) {
            FinalBlend->FrameBufferBlending = FB_Translucent;
            FinalBlend->ZWrite = 0;
            FinalBlend->ZTest = 1;
            FinalBlend->AlphaTest = 0;
        } else if (Actor->Style == STY_Modulated) {
            FinalBlend->FrameBufferBlending = FB_Modulate;
            FinalBlend->ZWrite = 0;
            FinalBlend->ZTest = 1;
            FinalBlend->AlphaTest = 0;
        } else if (Actor->Style == STY_Additive) {
            FinalBlend->FrameBufferBlending = FB_Brighten;
            FinalBlend->ZWrite = 0;
            FinalBlend->ZTest = 1;
            FinalBlend->AlphaTest = 0;
        } else if (Actor->Style == STY_Subtractive) {
            FinalBlend->FrameBufferBlending = FB_Darken;
            FinalBlend->ZWrite = 0;
            FinalBlend->ZTest = 1;
            FinalBlend->AlphaTest = 0;
        }
        Material = FinalBlend;
    }

    Stream.Vertices[0].Position = Location - XAxis - YAxis;
    Stream.Vertices[0].Color = VertexColor;
    Stream.Vertices[0].U = 0.f;
    Stream.Vertices[0].V = 0.f;
    Stream.Vertices[1].Position = Location + XAxis - YAxis;
    Stream.Vertices[1].Color = VertexColor;
    Stream.Vertices[1].U = 1.f;
    Stream.Vertices[1].V = 0.f;
    Stream.Vertices[2].Position = Location + XAxis + YAxis;
    Stream.Vertices[2].Color = VertexColor;
    Stream.Vertices[2].U = 1.f;
    Stream.Vertices[2].V = 1.f;
    Stream.Vertices[3].Position = Location - XAxis + YAxis;
    Stream.Vertices[3].Color = VertexColor;
    Stream.Vertices[3].U = 0.f;
    Stream.Vertices[3].V = 1.f;

    INT FirstVertex = RI->SetDynamicStream(0, &Stream);
    RI->SetTransform(TT_LocalToWorld, GIdentityMatrix);
    RI->EnableLighting(0, 1, 0, 0, 0, FSphere(GMath_Zero, 0.f));
    if (RI->CurrentPass == 1)
        RI->SetHeatMaterial(2, Actor->bSideFadeEffect, Actor->HeatIntensity);
    else if (RI->CurrentPass == 13)
        RI->SetEMFMaterial(Actor->bEMFIsOn, Actor->EMFIntensity, 0);
    else if (RI->CurrentPass == 14)
        RI->SetEMFOpacity(Actor->bEMFIsOn, Actor->EMFOpacity, 0);
    RI->SetMaterial(Material);
    RI->SetIndexBuffer(0, 0);
    RI->DrawPrimitive(PT_TriangleFan, FirstVertex, 2);
}

// Scaffolding for the link, not part of the unit.
void Driver_1142d0(AActor **Actors, FSceneNode *SceneNode, FRenderInterface *RI)
{
    RenderSprite(Actors[0], SceneNode, RI);
    RenderSprite(Actors[1], SceneNode, RI);
}
