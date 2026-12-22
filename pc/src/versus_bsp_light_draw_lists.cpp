// versus_bsp_light_draw_lists.cpp -- drawing the parts of a BSP section that a dynamic light or a
// stencil reaches
//
// Members of script classes carry their script names. The other names are placeholders or invented
// from the role.
#include "versus_bsp_light_draw_lists.h"

// The materials each function makes once. guess: function statics in the original; here they have
// names of their own because the link gives a local static none.
extern UFinalBlend *Stencil_FinalBlend;     // 0x10ccacf8
extern UProxyBitmapMaterial *Stencil_Proxy; // 0x10ccacfc
extern UCombiner *Light_Combiner;           // 0x10ccad00
extern UFinalBlend *Light_FinalBlend;       // 0x10ccad04

// FBspProjectorDrawList::Render
// Adds one dynamic light to the nodes it reaches, with a material made from the section's own.
void FBspProjectorDrawList::Render(FLevelSceneNode *SceneNode, FRenderInterface *RI)
{
    static UnnamedLightMap_10c03348 PointLightMap;
    static UnnamedLightMap_10c033e0 SpotLightMap;

    if (NumTriangles > 0 &&
        (Light->Actor->LightEffect == LE_None ||
         Light->Actor->LightEffect == LE_PointAmbient ||
         Light->Actor->LightEffect == LE_NonIncidence ||
         Light->Actor->LightEffect == LE_Spotlight ||
         Light->Actor->LightEffect == LE_QuadraticNonIncidence)) {
        FBspSection *Section = &Model->Sections(SectionIndex);
        RI->PushState();
        INT SavedPass = RI->CurrentPass;
        if (Light->Actor->LightEffect == LE_Spotlight) {
            RI->SetCurrentLight(Light);
            RI->SetRenderPass(15);
        }

        if (!Light_FinalBlend) {
            Light_FinalBlend = (UFinalBlend *)ConstructObject(&UFinalBlend::PrivateStaticClass,
                GObjTransientPkg);
            GGlobalTempObjects->AddReference((UObject **)&Light_FinalBlend);
            Light_FinalBlend->ZWrite = 0;
        }
        Light_FinalBlend->AlphaTest = 0;
        Light_FinalBlend->AlphaRef = 0;

        UMaterial *Diffuse;
        UMaterial *Opacity = NULL;
        UShader *Shader;
        ULitSpecularMaterial *LitSpecular;
        UTexture *Texture;
        UFinalBlend *Blend;
        if ((Shader = Cast<UShader>(Section->Material)) != NULL) {
            Diffuse = Shader->Diffuse;
            if (Shader->Opacity) {
                Opacity = Shader->Opacity;
                Light_FinalBlend->FrameBufferBlending = FB_Brighten;
            } else {
                Light_FinalBlend->FrameBufferBlending = FB_Translucent;
            }
            if (Shader->OutputBlending == OB_Masked)
                Light_FinalBlend->FrameBufferBlending = FB_Translucent;
        } else if ((LitSpecular = Cast<ULitSpecularMaterial>(Section->Material)) != NULL) {
            Diffuse = LitSpecular;
            Light_FinalBlend->FrameBufferBlending = FB_Translucent;
        } else if ((Texture = CastCalled<UTexture>(Section->Material)) != NULL) {
            Diffuse = Texture;
            if (Texture->bAlphaTexture) {
                Opacity = Texture;
                Light_FinalBlend->FrameBufferBlending = FB_Brighten;
            } else if (Texture->bMasked) {
                Opacity = Texture;
                Light_FinalBlend->AlphaTest = 1;
                Light_FinalBlend->AlphaRef = 127;
                Light_FinalBlend->FrameBufferBlending = FB_Translucent;
            } else {
                Light_FinalBlend->FrameBufferBlending = FB_Translucent;
            }
        } else if ((Blend = CastCalled<UFinalBlend>(Section->Material)) != NULL) {
            Diffuse = Blend->Material;
            switch (Blend->FrameBufferBlending) {
            case FB_AlphaBlend:
                Opacity = Diffuse;
                Light_FinalBlend->FrameBufferBlending = FB_Brighten;
                break;
            default:
                Light_FinalBlend->FrameBufferBlending = FB_Translucent;
                break;
            }
            Light_FinalBlend->AlphaTest = Blend->AlphaTest;
            Light_FinalBlend->AlphaRef = Blend->AlphaRef;
        } else if (Section->Material) {
            Diffuse = Section->Material;
        } else {
            Diffuse = GetDefault<UMaterial>()->DefaultMaterial;
        }

        Light_FinalBlend->Material = Diffuse;
        if (Opacity && Opacity != Diffuse) {
            if (!Light_Combiner) {
                Light_Combiner = (UCombiner *)ConstructObject(&UCombiner::PrivateStaticClass,
                    GObjTransientPkg);
                GGlobalTempObjects->AddReferenceCalled((UObject **)&Light_Combiner);
            }
            Light_Combiner->Material1 = Diffuse;
            Light_Combiner->Mask = Opacity;
            Light_Combiner->CombineOperation = 0;
            Light_Combiner->AlphaOperation = 0;
            Light_FinalBlend->Material = Light_Combiner;
        }

        RI->EnableLighting(0, 1, &PointLightMap, 0, FSphere(GMath_Zero, 0.0f));
        RI->SetMaterial(Light_FinalBlend);
        INT FirstVertex;
        if (Light->Actor->LightEffect == LE_Spotlight) {
            UnnamedBspSpotlightStream_14ff00 Vertices(this, Light);
            FirstVertex = RI->SetDynamicStream(VS_FixedFunction, &Vertices);
        } else {
            FBspLightVertexStream Vertices(this, Light);
            FirstVertex = RI->SetDynamicStream(VS_FixedFunction, &Vertices);
        }
        RI->SetIndexBuffer(NULL, 0);
        RI->DrawPrimitive(PT_TriangleList, FirstVertex, NumTriangles, INDEX_NONE, INDEX_NONE);
        RI->SetRenderPass(SavedPass);
        RI->PopState();
    }
}

// FBspStencilDrawList::Render
// Sets the stencil bits of the list's nodes, in grey.
void FBspStencilDrawList::Render(FLevelSceneNode *SceneNode, FRenderInterface *RI)
{
    if (NumTriangles > 0) {
        RI->PushState();

        static FSolidColorTexture GreyTexture(FColor(128, 128, 128));
        if (!Stencil_Proxy) {
            Stencil_Proxy = (UProxyBitmapMaterial *)ConstructObject(&UProxyBitmapMaterial::PrivateStaticClass,
                GObjTransientPkg);
            GGlobalTempObjects->AddReference((UObject **)&Stencil_Proxy);
            Stencil_Proxy->Init(&GreyTexture);
        }
        if (!Stencil_FinalBlend) {
            Stencil_FinalBlend = (UFinalBlend *)ConstructObject(&UFinalBlend::PrivateStaticClass,
                GObjTransientPkg);
            GGlobalTempObjects->AddReference((UObject **)&Stencil_FinalBlend);
            Stencil_FinalBlend->Material = Stencil_Proxy;
            Stencil_FinalBlend->FrameBufferBlending = FB_Overwrite;
            Stencil_FinalBlend->ZWrite = 1;
            Stencil_FinalBlend->TwoSided = 1;
        }

        RI->EnableLighting(0, 0, NULL, 0, FSphere(GMath_Zero, 0.0f));
        RI->SetMaterial(Stencil_FinalBlend);
        if (SceneNode->StencilRef)
            RI->SetStencilOp(6, SceneNode->StencilRef, SceneNode->StencilRef, 1, 1, 3, StencilMask);
        else
            RI->SetStencilOp(3, ~StencilMask, ~StencilMask, 1, 1, 3, StencilMask);

        FVertexStream *Streams[1] = { &Model->Sections(SectionIndex).Vertices };
        RI->SetVertexStreams(VS_FixedFunction, Streams, 1);
        FIndexBuffer_14f4a0 Indices(this);
        INT FirstIndex = RI->SetDynamicIndexBuffer(&Indices, 0);
        RI->DrawPrimitive(PT_TriangleList, FirstIndex, NumTriangles, Indices.MinIndex,
                          Indices.MaxIndex);
        RI->PopState();
    }
}
