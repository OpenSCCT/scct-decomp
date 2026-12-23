// versus_player_scene_node_render_link.cpp -- link context for versus_player_scene_node_render.cpp:
// functions it calls that no other linked source defines
#include "versus_build.h"
#include "versus_unreal_object.h"
#include "versus_canvas_util.h"
#include "versus_render_interface.h"
#include "versus_global_temp_objects.h"
#include "versus_canvas_materials.h"
#include "versus_solid_color_texture.h"
#include "versus_malloc.h"

// UGlobalTempObjects::AddReference, 0x81a50
void UGlobalTempObjects::AddReference(UObject **Ref)
{
    GlobalObjectPtrs.AddItem(Ref);
}

static const DWORD CID_RenderTexture = 0xe0;
static const DWORD CID_RenderVertices = 0xe1;

inline unsigned __int64 MakeCacheID(DWORD Base) { return GCacheIdCounter++ * 256 + Base; }

// Retail expands FArray::Empty in both functions that call this. Here it is a function of its own,
// because a visible body of that member would change how other callers are compiled.
inline void ResizeEmpty(FArray &Array, INT ElementSize, INT Slack)
{
    Array.ArrayNum = 0;
    if (Array.ArrayMax != Slack) {
        Array.ArrayMax = Slack;
        if (!Array.Data)
            Array.Data = GMalloc->Malloc(Array.ArrayMax * ElementSize, L"FArray::Empty");
        else
            Array.Data = GMalloc->Realloc(Array.Data, Array.ArrayMax * ElementSize, L"FArray");
    }
}

// FCanvasUtil::FCanvasUtil, 0x111ad0
FCanvasUtil::FCanvasUtil(FRenderTarget *RenderTarget, FRenderInterface *InRI)
{
    CacheId = MakeCacheID(CID_RenderVertices);
    PrimitiveType = 4;
    Material = 0;
    NumPrimitives = 0;
    ResizeEmpty(Vertices, sizeof(FCanvasVertex), 1362);
    SetTransforms(InRI, (FLOAT)RenderTarget->GetWidth(), (FLOAT)RenderTarget->GetHeight());
}

// FCanvasUtil::~FCanvasUtil, 0x111c00
__declspec(noinline) FCanvasUtil::~FCanvasUtil()
{
    Flush();
}

// FAKEMATCH: the original is FCanvasUtil::Flush, 0x111c60, which sets more render state before it
// draws.
__declspec(noinline) void FCanvasUtil::Flush()
{
    if (NumPrimitives > 0) {
        RI->PushState();
        RI->Clear(0, FColor(0, 0, 0), 0, 0.f, 0, 0);
        INT FirstVertex = RI->SetDynamicStream(0, this);
        RI->SetMaterial(Material);
        RI->SetCullMode(2);
        RI->DrawPrimitive(PrimitiveType, FirstVertex, NumPrimitives, 0, Vertices.Num() - 1);
        RI->PopState();
        Vertices.ArrayNum = 0;
        NumPrimitives = 0;
    }
}

// FSolidColorTexture::FSolidColorTexture, 0x1129b0
__declspec(noinline) FSolidColorTexture::FSolidColorTexture(FColor InColor)
    : Color(InColor), Revision(1)
{
    CacheId = MakeCacheID(CID_RenderTexture);
}

BYTE appCeilLogTwo(DWORD Value);            // 0x12050

// UProxyBitmapMaterial::SetTextureInterface, 0xe4780
__declspec(noinline) void UProxyBitmapMaterial::SetTextureInterface(FTexture *Texture)
{
    TextureInterface = Texture;
    Format = (BYTE)TextureInterface->GetFormat();
    UClampMode = (BYTE)TextureInterface->GetUClamp();
    VClampMode = (BYTE)TextureInterface->GetVClamp();
    USize = UClamp = TextureInterface->GetWidth();
    INT Height = TextureInterface->GetHeight();
    VClamp = Height;
    VSize = Height;
    unk_5f[0] = appCeilLogTwo(USize);
    unk_5f[1] = appCeilLogTwo(Height);
}

// The array of planes a viewport resets when it has drawn them. Name of the class neutral.
class UnnamedPlaneArray_68dc0 : public FArray {
public:
    void Reset();
};

// UnnamedPlaneArray_68dc0::Reset, 0x68dc0
__declspec(noinline) void UnnamedPlaneArray_68dc0::Reset()
{
    ResizeEmpty(*this, 16, 4);
}

class UEngine;
void Escape(void *);

struct FStatsScope {
    void *Object;

    FStatsScope(void *InObject) : Object(InObject) { Escape(Object); }
    ~FStatsScope() { Escape(Object); }
};

class FStats {
public:
    void Render(UViewport *Viewport, UEngine *Engine);
};

// FAKEMATCH: the original is FStats::Render, 0xce3f0, which prints the statistics. Like it, this
// body needs every register for its loops, which leaves all three parameters on the stack.
__declspec(noinline) void FStats::Render(UViewport *Viewport, UEngine *Engine)
{
    FStatsScope Scope(Viewport);
    INT Count = 0;
    for (INT i = 0; i < 8; i++) {
        for (INT j = 0; j < 8; j++) {
            for (INT k = 0; k < 8; k++) {
                Escape((void *)(i + j));
                Escape((void *)(j + k));
                Count += i * k;
            }
        }
    }
    Escape((void *)Count);
    Escape(this);
    Escape(Engine);
}
