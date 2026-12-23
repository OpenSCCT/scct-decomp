// versus_shadow_bitmap_render_link.cpp -- link context for UShadowBitmapMaterial::Get
//
// Never a unit of its own. The bodies are the source of the functions recorded at the offsets
// given; they tell the link which registers the engine passes the arguments in.
// appCeilLogTwo and FCanvasUtil::SetTransforms stay outside, so the code that calls them receives
// its registers a little differently here.
#define VERSUS_VECTOR_SIZE_CALLED   // retail calls the copy out of line
#include "versus_shadow_bitmap_render.h"

BYTE appCeilLogTwo(DWORD Value);                            // 0x12050

// UProxyBitmapMaterial::SetTextureInterface (0xe4780)
__declspec(noinline) void UProxyBitmapMaterial::SetTextureInterface(FBaseTexture *InTexture)
{
    TextureInterface = InTexture;
    Format = TextureInterface->GetFormat();
    UClampMode = TextureInterface->GetUClamp();
    VClampMode = TextureInterface->GetVClamp();
    UClamp = USize = TextureInterface->GetWidth();
    VClamp = VSize = TextureInterface->GetHeight();
    UBits = appCeilLogTwo(UClamp);
    VBits = appCeilLogTwo(VClamp);
}

// UGlobalTempObjects::AddReference (0x81a50)
__declspec(noinline) void UGlobalTempObjects::AddReference(UObject **Reference)
{
    GlobalObjectPtrs.AddItem(Reference);
}

// FRenderInterface::EnableLighting (0x68e00)
void FRenderInterface::EnableLighting(UBOOL Dynamic, UBOOL Static, UBOOL Unused, UBOOL Modulate,
                                      UBOOL LightingOnly, FSphere LightSphere)
{
    State->EnableLighting(this, Dynamic, Static, Modulate, LightingOnly, LightSphere);
}

// FShadowRenderInterface::FShadowRenderInterface (0xe3950)
FShadowRenderInterface::FShadowRenderInterface(FRenderInterface *InRI, BYTE InDarkness)
{
    State = &ShadowState;
    FillMode = 5;
    RI = InRI;
    ShadowState.Darkness = InDarkness;
    RI->PushState();
    RI->EnableLighting(0, 0, 0, 0, 0, FSphere(GMath_Zero, 0.f));
}

// Static pointers of FShadowRenderState::SetMaterial in the original (0x10ccad84 and 0x10ccad80)
extern UConstantColor *ShadowColor;
extern UShader *ShadowShader;

// The state's calls carry the shadow interface; they go on with the interface behind it.
// FShadowRenderState::SetTransform (0xe3ab0)
void FShadowRenderState::SetTransform(FRenderInterface *RI, INT Type, const FMatrix &Matrix)
{
    ((FShadowRenderInterface *)RI)->RI->SetTransform(Type, Matrix);
}

// FShadowRenderState::SetVertexStreams (0xe3ad0)
void FShadowRenderState::SetVertexStreams(FRenderInterface *RI, INT Shader,
                                          FVertexStream **Streams, INT NumStreams)
{
    ((FShadowRenderInterface *)RI)->RI->SetVertexStreams(Shader, Streams, NumStreams);
}

// FShadowRenderState::SetDynamicStream (0xe3b00)
INT FShadowRenderState::SetDynamicStream(FRenderInterface *RI, INT Index, FVertexStream *Stream)
{
    return ((FShadowRenderInterface *)RI)->RI->SetDynamicStream(Index, Stream);
}

// FShadowRenderState::SetMaterial (0xe3b20) puts one colour in place of the material. Of a shader
// it keeps the opacity.
void FShadowRenderState::SetMaterial(FRenderInterface *RI, UMaterial *Material, INT Flags)
{
    FShadowRenderInterface *ShadowRI = (FShadowRenderInterface *)RI;
    UShader *Shader = Cast<UShader>(Material);
    if (!ShadowColor) {
        ShadowColor = ConstructObject<UConstantColor>(&UConstantColor::PrivateStaticClass,
                                                      GObjTransientPkg);
        GGlobalTempObjects->GlobalObjectPtrs.AddItem((UObject **)&ShadowColor);
    }
    ShadowColor->Color = FColor(128, 128, 128, 255 - ShadowRI->ShadowState.Darkness);
    if (Shader) {
        if (!ShadowShader) {
            ShadowShader = ConstructObject<UShader>(&UShader::PrivateStaticClass,
                                                    GObjTransientPkg);
            GGlobalTempObjects->GlobalObjectPtrs.AddItem((UObject **)&ShadowShader);
        }
        ShadowShader->Diffuse = ShadowColor;
        ShadowShader->Opacity = Shader->Opacity;
        ShadowRI->RI->SetMaterial(ShadowShader, 0);
    } else
        ShadowRI->RI->SetMaterial(ShadowColor, 0);
}

extern FMatrix GIdentityMatrix;

// FCanvasUtil::FCanvasUtil (0x111ad0)
FCanvasUtil::FCanvasUtil(FRenderTarget *RenderTarget, FRenderInterface *InRI)
{
    CacheId = MakeCacheID(CID_RenderVertices);
    PrimitiveType = 4;
    Material = 0;
    NumPrimitives = 0;
    Vertices.Empty(1362);
    SetTransforms(InRI, (FLOAT)RenderTarget->GetWidth(), (FLOAT)RenderTarget->GetHeight());
}

// FCanvasUtil::Flush (0x111c60)
__declspec(noinline) void FCanvasUtil::Flush()
{
    if (NumPrimitives > 0) {
        RI->PushState();
        RI->EnableFog(0, 0, 0, FColor(0, 0, 0));
        RI->SetTransform(0, GIdentityMatrix);
        RI->SetTransform(1, GIdentityMatrix);
        RI->SetTransform(2, CanvasToScreen);
        INT FirstVertex = RI->SetDynamicStream(0, this);
        RI->EnableLighting(0, 1, 0, 0, 0, FSphere(GMath_Zero, 0.f));
        RI->SetMaterial(Material, 0);
        RI->SetIndexBuffer(0, 0);
        RI->SetCullMode(2);
        RI->DrawPrimitive(PrimitiveType, FirstVertex, NumPrimitives, 0, Vertices.ArrayNum - 1);
        RI->PopState();
        Vertices.ArrayNum = 0;
        NumPrimitives = 0;
    }
}
