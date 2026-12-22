// versus_shadow_bitmap_render_link.cpp -- link context for UShadowBitmapMaterial::Get
//
// Never a unit of its own. The bodies are the source of the functions recorded at the offsets
// given; they tell the link which registers the engine passes the arguments in.
// appCeilLogTwo and FCanvasUtil::SetTransforms stay outside, so the code that calls them receives
// its registers a little differently here.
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
