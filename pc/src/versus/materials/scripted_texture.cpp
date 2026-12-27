// Work item 0206: Versus RVA 0xe65c0-0xe69c1, UScriptedTexture (UnScriptedTexture.cpp, Engine).
//   0xe65c0 UScriptedTexture::Destroy
//   0xe6600 UScriptedTexture::execSetSize
//   0xe6690 UScriptedTexture::execDrawText
//   0xe6800 UScriptedTexture::execTextSize
// The unit is link-time optimised (VC7.0 /GL, /LTCG): appCeilLogTwo takes its
// argument in EDX and the FCanvasUtil methods take `this` on the stack.
// Field names follow UE2 UBitmapMaterial / UScriptedTexture where the offsets
// agree; RenderTarget/Client at +0x64/+0x68 are named from their use.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../object/property_globals.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../canvas/font.h"
#include "../canvas/canvas_util.h"
#include "../script/frame.h"


class UProperty;
class FRenderInterface;

inline void appFree(void *Ptr) { GMalloc->Free(Ptr); }

BYTE appCeilLogTwo(DWORD Arg);                        // RVA 0x12050

struct FScriptedClient {
    BYTE unk_0[0x140];
    FRenderInterface *RI;             // +0x140
};

class UScriptedTexture : public UObject {
public:
    BYTE unk_28[0x4c - 0x28];
    INT USize;                  // +0x4c
    INT VSize;                  // +0x50
    INT UClamp;                 // +0x54
    INT VClamp;                 // +0x58
    BYTE unk_5c[3];
    BYTE UBits;                 // +0x5f
    BYTE VBits;                 // +0x60
    BYTE unk_61[3];
    FRenderTarget *RenderTarget; // +0x64
    FScriptedClient *Client;    // +0x68
    INT unk_6c;
    INT Revision;               // +0x70

    void Destroy();
    void execSetSize(FFrame &Stack, RESULT_DECL);
    void execDrawText(FFrame &Stack, RESULT_DECL);
    void execTextSize(FFrame &Stack, RESULT_DECL);
};

#define P_GET_INT(var) INT var = 0; Stack.Step(Stack.Object, &var);
#define P_GET_STR(var) FString var; Stack.Step(Stack.Object, &var);
#define P_GET_OBJECT(cls, var) cls *var = 0; Stack.Step(Stack.Object, &var);
#define P_GET_STRUCT(typ, var) typ var; Stack.Step(Stack.Object, &var);
#define P_GET_INT_REF(var) INT var##T = 0; Stack.StepRef(Stack.Object, &var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    INT *var = GPropAddr ? (INT *)GPropAddr : &var##T;
#define P_FINISH Stack.Code++;

void UScriptedTexture::Destroy()
{
    UObject::Destroy();
    if (RenderTarget)
        appFree(RenderTarget);
}

void UScriptedTexture::execSetSize(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Width);
    P_GET_INT(Height);
    P_FINISH;
    UClamp = USize = Width;
    UBits = appCeilLogTwo(USize);
    VClamp = VSize = Height;
    VBits = appCeilLogTwo(VSize);
    Revision++;
}

void UScriptedTexture::execDrawText(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(X);
    P_GET_INT(Y);
    P_GET_STR(Text);
    P_GET_OBJECT(UFont, Font);
    P_GET_STRUCT(FColor, Color);
    P_FINISH;
    if (!Font)
        return;
    FCanvasUtil(RenderTarget, Client->RI).DrawString(X, Y, *Text, Font, Color);
}

void UScriptedTexture::execTextSize(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Text);
    P_GET_OBJECT(UFont, Font);
    P_GET_INT_REF(XL);
    P_GET_INT_REF(YL);
    P_FINISH;
    if (!Font)
        return;
    *XL = FCanvasUtil(RenderTarget, Client->RI).DrawString(0, 0, *Text, Font, FColor(0, 0, 0, 0));
    *YL = Font->Characters(0).VSize;
}

// Scaffolding for the LTCG link, not part of the unit. The callees are defined
// here only so the linker gives them the register conventions retail uses.
extern const BYTE GLogs[256];   // VA 0x10c78bc8
__declspec(noinline) BYTE appCeilLogTwo(DWORD Arg)
{
    if (--Arg == (DWORD)-1)
        return 0;
    BYTE Shift = Arg <= 0x10000 ? (Arg > 0x100 ? 8 : 0) : (Arg > 0x1000000 ? 24 : 16);
    return GLogs[Arg >> Shift] + Shift;
}
void Escape(void *);
// FCanvasUtil (RVA 0xa11ad0 constructor, 0xa11c00 destructor) has a vtable and
// an array member at +0x94, so both carry exception frames; the linker then
// passes `this` on the stack. DrawString walks Text first, so Text arrives in EAX.
void CanvasFlush(FCanvasUtil *Canvas);
__declspec(noinline) FCanvasUtil::FCanvasUtil(FRenderTarget *InRenderTarget, FRenderInterface *InRI)
{
    CanvasFlush(this);
    PrimitiveType = (INT)InRenderTarget;
    CanvasFlush(this);
    RI = InRI;
    CanvasFlush(this);
}
__declspec(noinline) FCanvasUtil::~FCanvasUtil()
{
    CanvasFlush(this);
}
__declspec(noinline) INT FCanvasUtil::DrawString(INT X, INT Y, const TCHAR *Text, UFont *Font, FColor Color)
{
    INT W = 0, H = 0, Count = 0;
    for (const TCHAR *P = Text; *P; P++)
    {
        FFontCharacter &C = Font->Characters(*P);
        CanvasFlush(this);
        W += C.USize + X;
        H += C.VSize + Y;
        Count += Color.R;
    }
    return W + H + Count;
}
void Driver_e65c0() { UScriptedTexture Texture; Escape(&Texture); Escape(&GMalloc); }
void Driver_e6600(Native *Out) { *Out = (Native)&UScriptedTexture::execSetSize; Escape(GNatives); }
void Driver_e6690(Native *Out) { *Out = (Native)&UScriptedTexture::execDrawText; Escape(GNatives); }
void Driver_e6800(Native *Out) { *Out = (Native)&UScriptedTexture::execTextSize; Escape(&GPropAddr); Escape(&GPropObject); Escape(&GProperty); Escape(GNatives); }
