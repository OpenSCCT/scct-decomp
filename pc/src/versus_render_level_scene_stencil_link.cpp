// versus_render_level_scene_stencil_link.cpp --
// the stencil and light draw lists of a BSP section, as context
//
// Never a unit. Bodies as in versus_bsp_light_draw_lists.cpp; the defines keep the types apart.
#define FSolidColorTexture FSolidColorTexture_s
#define FBspProjectorDrawList FBspProjectorDrawList_s
#define FArray FArray_s
#define TArray TArray_s
#define appCeilLogTwo appCeilLogTwo_s
// versus_bsp_light_draw_lists.cpp -- drawing the parts of a BSP section that a dynamic light or a
// stencil reaches
//
// Members of script classes carry their script names. The other names are placeholders or invented
// from the role.
#include "versus_render_level_scene_stencil.h"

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

// FAKEMATCH: the original is FBspStencilDrawList::Render, 0x1505e0. This copy does not build to
// retail's bytes in this link; versus_bsp_light_draw_lists.cpp has the exact one.
// Sets the stencil bits of the list's nodes, in grey.
void FBspStencilDrawList::Render(FLevelSceneNode *SceneNode, FRenderInterface *RI)
{
    if (NumTriangles > 0) {
        RI->PushState();

        static FSolidColorTexture GreyTexture(FColor(128, 128, 128));
        if (!Stencil_Proxy) {
            Stencil_Proxy = (UProxyBitmapMaterial *)ConstructObject(
                &UProxyBitmapMaterial::PrivateStaticClass, GObjTransientPkg);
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
// versus_bsp_light_draw_lists_link.cpp -- the callees of the BSP light draw lists, for their link
//
// None of these is recorded from here. The retail functions are noted at each one.
#include "versus_render_level_scene_stencil.h"

extern const BYTE CeilLogTable[256];

// appCeilLogTwo, 0x12050
__declspec(noinline) BYTE appCeilLogTwo(DWORD Value)
{
    Value--;
    if (Value == (DWORD)-1)
        return 0;
    if (Value <= 0x10000) {
        BYTE Shift = (Value > 0x100) ? 8 : 0;
        return CeilLogTable[Value >> Shift] + Shift;
    }
    BYTE Shift = (Value > 0x1000000) ? 24 : 16;
    return CeilLogTable[Value >> Shift] + Shift;
}

// UProxyBitmapMaterial::Init, 0xe4780
__declspec(noinline) void UProxyBitmapMaterial::Init(FTexture *Texture)
{
    TextureInterface = Texture;
    Format = TextureInterface->GetFormat();
    UClampMode = TextureInterface->GetUClamp();
    VClampMode = TextureInterface->GetVClamp();
    UClamp = USize = TextureInterface->GetWidth();
    INT Height = TextureInterface->GetHeight();
    VSize = Height;
    VClamp = Height;
    UBits = appCeilLogTwo(UClamp);
    VBits = appCeilLogTwo(Height);
}

// FSolidColorTexture::FSolidColorTexture, 0x1129b0
__declspec(noinline) FSolidColorTexture::FSolidColorTexture(FColor InColor) throw()
    : Color(InColor), Revision(1)
{
    CacheId = MakeCacheID(CID_RenderTexture);
}

// FBspLightVertexStream::FBspLightVertexStream, 0x14fae0
__declspec(noinline) FBspLightVertexStream::FBspLightVertexStream(FBspProjectorDrawList *InSection,
                                                                  FDynamicLight *InLight)
    : Section(InSection), Light(InLight)
{
    CacheId = MakeCacheID(CID_RenderVertices);
}

// UnnamedBspSpotlightStream_14ff00::UnnamedBspSpotlightStream_14ff00, 0x14ff00
__declspec(noinline) UnnamedBspSpotlightStream_14ff00::UnnamedBspSpotlightStream_14ff00(
    FBspProjectorDrawList *InSection, FDynamicLight *InLight)
    : Section(InSection), Light(InLight)
{
    CacheId = MakeCacheID(CID_RenderVertices);
}

// FIndexBuffer_14f4a0::FIndexBuffer_14f4a0, 0x14f4a0
__declspec(noinline) FIndexBuffer_14f4a0::FIndexBuffer_14f4a0(void *InDrawList)
    : DrawList(InDrawList), CacheId(MakeCacheID(CID_RenderIndices)), MinIndex(0x7fff), MaxIndex(0)
{
}

// Scaffolding for the link: the loop that draws the stencil lists, as its retail caller at
// 0x13d3b0 has it.
struct FBspStencilLink {
    FBspStencilDrawList *Element;
    FBspStencilLink *Next;
};

void Driver_Stencils(FBspStencilLink *First, FLevelSceneNode *SceneNode, FRenderInterface *RI)
{
    for (FBspStencilLink *Link = First; Link; Link = Link->Next)
        Link->Element->Render(SceneNode, RI);
    RI->PushState();
}

struct FBspProjectorLink {
    FBspProjectorDrawList *Element;
    FBspProjectorLink *Next;
};

// The end of FBspDrawList::Render, 0x14f5d0.
void Driver_ProjectorLists(FBspProjectorLink *First, FLevelSceneNode *SceneNode,
                           FRenderInterface *RI)
{
    RI->PushState();
    RI->SetRenderPass(3);
    for (FBspProjectorLink *Link = First; Link; Link = Link->Next) {
        if (Link->Element->Light->Actor->LightEffect != 22)
            Link->Element->Render(SceneNode, RI);
    }
    RI->PopState();
}
