// stat_graph_render_link.cpp -- callees of the graph's drawing code, linked in as context
//
// The bodies are those of the units at the offsets given here. They give the caller retail's
// register conventions, and the linker expands two of them. Never a unit of its own.
#include "stat_graph_render.h"
#include "../object/cache_ids.h"

class FRenderState
{
public:
    virtual void Slot00(); virtual void Slot04(); virtual void Slot08(); virtual void Slot0c();
    virtual void Slot10();
    virtual void SetLight(FRenderInterface *RI, INT Index, INT A, INT B, INT C, FPlane Color); // +0x14
    virtual void SetTransform(FRenderInterface *RI, INT Type, const FMatrix *Matrix);        // +0x18
    virtual void Slot1c();
    virtual INT SetDynamicStream(FRenderInterface *RI, INT Index, FVertexStream *Stream);     // +0x20
    virtual void SetMaterial(FRenderInterface *RI, UMaterial *Material, INT Flags);          // +0x24
};

class FRenderInterface
{
public:
    virtual void PushState();                                      // +0x00
    virtual void PopState();                                       // +0x04
    virtual void Slot08();
    virtual void SetViewport(INT X, INT Y, INT Width, INT Height); // +0x0c
    virtual void Slot10(); virtual void Slot14(); virtual void Slot18();
    virtual void SetCullMode(INT Mode);                            // +0x1c
    virtual void Slot20();
    virtual void Clear(INT A, INT B, INT C, FColor Color);         // +0x24
    virtual void Slot28(); virtual void Slot2c(); virtual void Slot30(); virtual void Slot34();
    virtual void Slot38(); virtual void Slot3c(); virtual void Slot40(); virtual void Slot44();
    virtual void Slot48(); virtual void Slot4c(); virtual void Slot50(); virtual void Slot54();
    virtual void Slot58();
    virtual void EnableLighting(INT A, INT B);                     // +0x5c
    virtual void Slot60();
    virtual void DrawPrimitive(INT Type, INT FirstIndex, INT NumPrimitives, INT MinIndex, INT MaxIndex); // +0x64
    BYTE unk_4[0x14 - 0x04];
    FRenderState *State;                                           // +0x14
    void SetLight(INT Index, INT A, INT B, INT C, FPlane Color) { State->SetLight(this, Index, A, B, C, Color); }
    void SetTransform(INT Type, const FMatrix *Matrix) { State->SetTransform(this, Type, Matrix); }
    INT SetDynamicStream(INT Index, FVertexStream *Stream) { return State->SetDynamicStream(this, Index, Stream); }
    void SetMaterial(UMaterial *Material, INT Flags) { State->SetMaterial(this, Material, Flags); }
};

extern FMatrix GIdentityMatrix;
extern FVector *GAmbientLight;

typedef unsigned __int64 QWORD;
enum ECacheIDBase { CID_RenderTexture = 0xe0, CID_RenderVertices = 0xe1 };
inline QWORD MakeCacheID(ECacheIDBase Base)
{
    return GCacheIdCounter++ * 256 + Base;
}

class FTexture
{
public:
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual void Slot08(); virtual void Slot0c(); virtual void Slot10(); virtual void Slot14();
    virtual void Slot18();
    virtual INT GetWidth();                                        // +0x1c
    virtual INT GetHeight();                                       // +0x20
    virtual void Slot24(); virtual void Slot28();
    virtual BYTE GetFormat();                                      // +0x2c
    virtual BYTE GetUClamp();                                      // +0x30
    virtual BYTE GetVClamp();                                      // +0x34
};

// A one-texel texture of a solid colour (retail constructor 0x1129b0).
class FSolidColorTexture : public FTexture
{
public:
    FColor Color;                                                  // +0x04
    INT Revision;                                                  // +0x08
    QWORD CacheId;                                                 // +0x0c
    FSolidColorTexture(FColor InColor);
};

BYTE FLogTwo(DWORD Value);                                         // 0x12050

// UProxyBitmapMaterial (UE2): a bitmap material wrapping an FTexture.
class UProxyBitmapMaterial : public UMaterial
{
public:
    INT UClamp, VClamp;                                            // +0x4c
    INT USize, VSize;                                              // +0x54
    BYTE Format, UClampMode, VClampMode, UBits, VBits;             // +0x5c
    BYTE unk_61[3];
    FTexture *TextureInterface;                                    // +0x64
    static UClass PrivateStaticClass;                              // 0x10cc2a30
    void SetTextureInterface(FTexture *InTextureInterface);       // 0xe4780
};

// DrawLine's function-local statics, with the compiler's guard for the first.
extern FSolidColorTexture DrawLine_WhiteTexture;
extern DWORD DrawLine_WhiteTexture_Guard;
extern UProxyBitmapMaterial *DrawLine_LineTexture;
extern UFinalBlend *DrawLine_LineMaterial;

// 0x1129b0
FSolidColorTexture::FSolidColorTexture(FColor InColor)
{
    Color = InColor;
    Revision = 1;
    CacheId = GCacheIdCounter * 256 + 0xe0;
    GCacheIdCounter++;
}

// 0xe4780
void UProxyBitmapMaterial::SetTextureInterface(FTexture *InTextureInterface)
{
    TextureInterface = InTextureInterface;
    Format = TextureInterface->GetFormat();
    UClampMode = TextureInterface->GetUClamp();
    VClampMode = TextureInterface->GetVClamp();
    UClamp = USize = TextureInterface->GetWidth();
    VClamp = VSize = TextureInterface->GetHeight();
    UBits = FLogTwo(USize);
    VBits = FLogTwo(VSize);
}

// 0x111ad0
FCanvasUtil::FCanvasUtil(FRenderTarget *RenderTarget, FRenderInterface *InRI)
{
    CacheId = MakeCacheID(CID_RenderVertices);
    PrimitiveType = 4;
    Material = 0;
    NumPrimitives = 0;
    Vertices.FArray::Empty(sizeof(FCanvasVertex), 1362);
    Init(InRI, (FLOAT)RenderTarget->GetWidth(), (FLOAT)RenderTarget->GetHeight());
}

// 0x111c00
FCanvasUtil::~FCanvasUtil()
{
    Flush();
}

// 0x111c60
void FCanvasUtil::Flush()
{
    if (NumPrimitives > 0) {
        RI->PushState();
        RI->Clear(0, 0, 0, FColor(0, 0, 0));
        RI->SetTransform(0, &GIdentityMatrix);
        RI->SetTransform(1, &GIdentityMatrix);
        RI->SetTransform(2, &ScreenToClip);
        INT FirstVertex = RI->SetDynamicStream(0, this);
        RI->SetLight(0, 1, 0, 0, FPlane(*GAmbientLight, 0));
        RI->SetMaterial(Material, 0);
        RI->EnableLighting(0, 0);
        RI->SetCullMode(2);
        RI->DrawPrimitive(PrimitiveType, FirstVertex, NumPrimitives, 0, Vertices.ArrayNum - 1);
        RI->PopState();
        Vertices.ArrayNum = 0;
        NumPrimitives = 0;
    }
}

// 0x111d80
void FCanvasUtil::DrawLine(FLOAT X1, FLOAT Y1, FLOAT X2, FLOAT Y2, FColor Color)
{
    // static FSolidColorTexture WhiteTexture(FColor(255, 255, 255, 255));
    if (!(DrawLine_WhiteTexture_Guard & 1)) {
        DrawLine_WhiteTexture_Guard |= 1;
        new (&DrawLine_WhiteTexture) FSolidColorTexture(FColor(255, 255, 255, 255));
    }
    if (!DrawLine_LineTexture) {
        DrawLine_LineTexture = static_cast<UProxyBitmapMaterial *>(
            ConstructObject(&UProxyBitmapMaterial::PrivateStaticClass, GObjTransientPkg));
        GGlobalTempObjects->AddReference((UObject **)&DrawLine_LineTexture);
        DrawLine_LineTexture->SetTextureInterface(&DrawLine_WhiteTexture);
    }
    if (!DrawLine_LineMaterial) {
        DrawLine_LineMaterial = static_cast<UFinalBlend *>(
            ConstructObject(&UFinalBlend::PrivateStaticClass, GObjTransientPkg));
        GGlobalTempObjects->AddReference((UObject **)&DrawLine_LineMaterial);
        DrawLine_LineMaterial->Material = DrawLine_LineTexture;
    }
    BeginPrimitive(4, DrawLine_LineMaterial, 2);
    DWORD C = *(DWORD *)&Color;
    FCanvasVertex *V;
    V = &Vertices(Vertices.FArray::Add(1, sizeof(FCanvasVertex)));
    if (V) { V->X = X1; V->Y = Y1; V->Z = 0; V->Color = C; V->U = 0; V->V = 0; }
    V = &Vertices(Vertices.FArray::Add(1, sizeof(FCanvasVertex)));
    if (V) { V->X = X2; V->Y = Y2; V->Z = 0; V->Color = C; V->U = 0; V->V = 0; }
    NumPrimitives++;
}
// Other callers of FString::InStr, which retail has many of.
INT Driver_InStr(FString *Text, const TCHAR *First, const TCHAR *Second)
{
    INT Start = Text->InStr(First);
    INT End = Text->InStr(Second, 1);
    return Text[1].InStr(First, 1) + Start * End;
}
// 0xf890
INT FString::InStr(const TCHAR *SubStr, UBOOL Right) const
{
    if (!Right) {
        TCHAR *Tmp = wcsstr(**this, SubStr);
        return Tmp ? (Tmp - **this) : -1;
    } else {
        for (INT i = Len() - 1; i >= 0; i--) {
            INT j;
            for (j = 0; SubStr[j]; j++)
                if (((const TCHAR *)Data)[i + j] != SubStr[j])
                    break;
            if (!SubStr[j])
                return i;
        }
        return -1;
    }
}

