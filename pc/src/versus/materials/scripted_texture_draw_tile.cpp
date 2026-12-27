// Work item 0207: UScriptedTexture::execDrawTile (RVA 0xe69d0).
// The callees (FCanvasUtil constructor, DrawTile, destructor) were link-time
// optimised in retail: `this` on the stack for the constructor/destructor and
// in EAX for DrawTile, which retail calls on the constructor's returned
// pointer, so the canvas is a temporary. Field names at 0x64/0x68 are neutral
// guesses. Matches with try_ltcg.py, root Driver_e69d0, /O2 /Gy /GX.

#include "../build.h"
#include "../../unreal_types.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "material.h"
#include "../canvas/canvas_util.h"
#include "../core/array_new.h"
#include "../script/frame.h"


#define P_GET_FLOAT(v) FLOAT v = 0.f; Stack.Step(Stack.Object, &v);
#define P_GET_OBJECT(cls, v) cls *v = 0; Stack.Step(Stack.Object, &v);
#define P_GET_STRUCT(typ, v) typ v; Stack.Step(Stack.Object, &v);
#define P_FINISH Stack.Code++;

class FRenderTarget;
class FRenderInterface;

// Neutral name: object at 0x68 holding the render interface at 0x140.
struct UnnamedClient_e69d0
{
    BYTE unk_0[0x140];
    FRenderInterface *RI;
};

struct FCanvasVertexArray
{
    FCanvasVertex *Data;
    INT ArrayNum;
    INT ArrayMax;
    INT Add(INT Count, INT ElementSize);
    FCanvasVertexArray();
    ~FCanvasVertexArray();
};

class UScriptedTexture : public UObject
{
public:
    BYTE unk_28[0x64 - 0x28];
    FRenderTarget *RenderTarget;          // 0x64
    UnnamedClient_e69d0 *Client;          // 0x68
    void execDrawTile(FFrame &Stack, RESULT_DECL);
};

void UScriptedTexture::execDrawTile(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(X);
    P_GET_FLOAT(Y);
    P_GET_FLOAT(XL);
    P_GET_FLOAT(YL);
    P_GET_FLOAT(U);
    P_GET_FLOAT(V);
    P_GET_FLOAT(UL);
    P_GET_FLOAT(VL);
    P_GET_OBJECT(UMaterial, Material);
    P_GET_STRUCT(FColor, Color);
    P_FINISH;

    FCanvasUtil(RenderTarget, Client->RI).DrawTile(X, Y, X + XL, Y + YL, U, V, U + UL, V + VL, 0, Material, Color);
}

// Scaffolding for the link, not part of the unit: stand-in bodies for the
// LTCG callees (retail 0x131ad0 ctor, 0x131f50 DrawTile, 0x131c00 dtor) so the
// linker picks retail's custom conventions at the call sites.
__declspec(noinline) void FCanvasUtil::DrawTile(FLOAT X1, FLOAT Y1, FLOAT X2, FLOAT Y2, FLOAT U1, FLOAT V1,
                  FLOAT U2, FLOAT V2, FLOAT Z, UMaterial *InMaterial, FColor Color)
{
    if (PrimitiveType != 0 || Material != InMaterial || Vertices.ArrayNum + 6 > 0x552)
    {
        Flush();
        PrimitiveType = 0;
        Material = InMaterial;
    }
    INT USize, VSize;
    if (InMaterial) { USize = InMaterial->MaterialUSize(); VSize = InMaterial->MaterialVSize(); }
    else { USize = 1; VSize = 1; }
    FLOAT UScale = 1.f / USize, VScale = 1.f / VSize;
    new (Vertices) FCanvasVertex(X1, Y1, Z, Color, U1 * UScale, V1 * VScale);
    new (Vertices) FCanvasVertex(X2, Y1, Z, Color, U2 * UScale, V1 * VScale);
    new (Vertices) FCanvasVertex(X2, Y2, Z, Color, U2 * UScale, V2 * VScale);
    new (Vertices) FCanvasVertex(X1, Y1, Z, Color, U1 * UScale, V1 * VScale);
    new (Vertices) FCanvasVertex(X2, Y2, Z, Color, U2 * UScale, V2 * VScale);
    new (Vertices) FCanvasVertex(X1, Y2, Z, Color, U1 * UScale, V2 * VScale);
}
void Escape(void *);
void Driver_e69d0(UScriptedTexture *T, FFrame *S, void *R)
{
    Escape(&GNatives);
    void (UScriptedTexture::*P)(FFrame &, void *) = &UScriptedTexture::execDrawTile;
    Escape(&P);
    (T->*P)(*S, R);
}
