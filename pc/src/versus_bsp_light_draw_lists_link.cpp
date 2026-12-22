// versus_bsp_light_draw_lists_link.cpp -- the callees of the BSP light draw lists, for their link
//
// None of these is recorded from here. The retail functions are noted at each one.
#include "versus_bsp_light_draw_lists.h"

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
__declspec(noinline) FSolidColorTexture::FSolidColorTexture(FColor InColor)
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
