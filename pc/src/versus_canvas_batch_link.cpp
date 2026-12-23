// versus_canvas_batch_link.cpp -- context for the canvas and line batches
//
// Never a unit of its own. The bodies are those of the recorded functions.
#include "versus_canvas_batch.h"
#include "versus_cache_ids.h"

// 0x1129b0
__declspec(noinline) FSolidColorTexture::FSolidColorTexture(FColor InColor)
    : Color(InColor), Revision(1)
{
    CacheId = GCacheIdCounter++ * 256 + 0xe0;
}

// 0x111c60
__declspec(noinline) void FCanvasUtil::Flush()
{
    if (NumPrimitives > 0) {
        RI->PushState();
        RI->EnableFog(0, 0, 0, FColor(0, 0, 0));
        RI->SetTransform(0, GIdentityMatrix);
        RI->SetTransform(1, GIdentityMatrix);
        RI->SetTransform(2, CanvasToScreen);
        INT FirstVertex = RI->SetDynamicStream(0, this);
        RI->SetAmbientLight(0, 1, 0, 0, FPlane(GMath_Zero, 0.0f));
        RI->SetMaterial(Material, 0);
        RI->SetIndexBuffer(0, 0);
        RI->SetCullMode(2);
        RI->DrawPrimitive(PrimitiveType, FirstVertex, NumPrimitives, 0, Vertices.Num() - 1);
        RI->PopState();
        Vertices.ArrayNum = 0;
        NumPrimitives = 0;
    }
}

BYTE appCeilLogTwo(DWORD Value);

class FBaseTexture {
public:
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual INT GetWidth();
    virtual INT GetHeight();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual BYTE GetFormat();
    virtual BYTE GetUClamp();
    virtual BYTE GetVClamp();
};

// The fields of UProxyBitmapMaterial that SetTexture fills in, from 0x4c on.
struct FProxyBitmapFields {
    BYTE unk_0[0x4c];
    INT UClamp, VClamp;
    INT USize, VSize;
    BYTE Format, UClampMode, VClampMode, UBits, VBits;
    FBaseTexture *Texture;
};

// 0xe4780
__declspec(noinline) void UProxyBitmapMaterial::SetTexture(FTexture *InTexture)
{
    FProxyBitmapFields *Fields = (FProxyBitmapFields *)this;
    Fields->Texture = (FBaseTexture *)InTexture;
    Fields->Format = Fields->Texture->GetFormat();
    Fields->UClampMode = Fields->Texture->GetUClamp();
    Fields->VClampMode = Fields->Texture->GetVClamp();
    Fields->UClamp = Fields->USize = Fields->Texture->GetWidth();
    Fields->VClamp = Fields->VSize = Fields->Texture->GetHeight();
    Fields->UBits = appCeilLogTwo(Fields->USize);
    Fields->VBits = appCeilLogTwo(Fields->VSize);
}
