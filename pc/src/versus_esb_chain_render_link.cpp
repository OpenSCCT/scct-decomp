// versus_esb_chain_render_link.cpp -- link context for versus_esb_chain_render.cpp: the line batcher
// under the class names of versus_esb_chain_render.h, for its register conventions. Nothing here is
// counted.
#include "versus_esb_chain_render.h"

extern QWORD GCacheId;

// 0x1116c0. This body and the two below follow versus_vd5_item_0349.cpp.
__declspec(noinline) FLineBatcher::FLineBatcher(FRenderInterface *InRI, UBOOL InZTest)
{
    RI = InRI;
    ZTest = InZTest;
    CacheId = GCacheId++ * 256 + 0xe1;
}

class FOutputDevice;
extern FOutputDevice *GError;
enum EWhere { WHERE_Here };
inline void *operator new(unsigned int, EWhere *Where) { return Where; }

// Engine objects used by Flush.
// FSolidColorTexture (0x1129b0, same unit): vtable 0x10c03738, +4 Color,
// +8 Revision, +0xc CacheId.
class FBaseTexture
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06();
    virtual INT GetWidth();      // 0x1c
    virtual INT GetHeight();     // 0x20
    virtual void V09(); virtual void V10();
    virtual BYTE GetFormat();    // 0x2c
    virtual BYTE GetUClamp();    // 0x30
    virtual BYTE GetVClamp();    // 0x34
};
class FSolidColorTexture : public FBaseTexture
{
public:
    FColor Color;
    INT Revision;
    QWORD CacheId;
    FSolidColorTexture(FColor InColor) : Color(InColor), Revision(1)
    {
        CacheId = GCacheId++ * 256 + 0xe0;
    }
};
class UClass {
public:
    BYTE unk_00[0x104];
    void (*ClassConstructor)(void *);
};
extern UClass UProxyBitmapMaterial_PrivateStaticClass;   // 0x10cc2a30
extern UClass UFinalBlend_PrivateStaticClass;            // 0x10cc4470
enum EName { NAME_None = 0 };
class FName
{
public:
    FName(EName N) : Index(N) {}
    INT Index;
};
UObject *StaticConstructObject(UClass *Class, UObject *Outer, FName Name, DWORD SetFlags,
                               UObject *Template, FOutputDevice *Error, UObject *SubobjectRoot, void *Extra);
extern UObject *GObjTransientPkg;                        // 0x10c925b4
template <class T> T *ConstructObject(UClass *Class, UObject *Outer = (UObject *)-1, FName Name = NAME_None,
                                      DWORD SetFlags = 0, UObject *Template = 0, FOutputDevice *Error = GError,
                                      UObject *SubobjectRoot = 0)
{
    if (Outer == (UObject *)-1)
        Outer = GObjTransientPkg;
    UObject *Result = StaticConstructObject(Class, Outer, Name, SetFlags, Template, Error, SubobjectRoot, 0);
    if (Result)
        Class->ClassConstructor(Result);
    return (T *)Result;
}
BYTE appCeilLogTwo(DWORD Arg);
class UProxyBitmapMaterial
{
public:
    BYTE unk_0[0x4c];
    INT UClamp, VClamp, USize, VSize;   // 0x4c..0x58
    BYTE Format, UClampMode, VClampMode, UBits, VBits;
    BYTE unk_61[3];
    FBaseTexture *TextureInterface;     // 0x64
    void SetTextureInterface(FBaseTexture *InTextureInterface);
};
class UFinalBlend
{
public:
    BYTE unk_0[0x4c];
    UProxyBitmapMaterial *Material;   // 0x4c
    BYTE unk_50[4];
    DWORD Bit0 : 1;
    DWORD ZTest : 1;                  // 0x54 bit 1
};
struct FStaticRefs { BYTE unk_0[0x28]; TArray<void *> Refs; };
extern FStaticRefs *GStaticRefs;                         // 0x10c92540

// Function-local statics of Flush.
extern FSolidColorTexture Flush_WhiteTexture;            // 0x10d51998, local static
extern DWORD Flush_WhiteTexture_Init;                    // 0x10d519ac, its guard
extern UProxyBitmapMaterial *Flush_HackMaterial;         // 0x10ccad54, local static
extern UFinalBlend *Flush_FinalBlend;                    // 0x10ccad50, local static
extern FVector *GLineFogColor;                           // 0x10ccacc0 (neutral name)

// FAKEMATCH: the original is FLineBatcher::Flush (0x111790), exact in versus_canvas_batch.cpp; this
// one names its static objects instead of declaring them in the function.
void FLineBatcher::Flush(DWORD PolyFlags)
{
    if (Vertices.Num()) {
        INT OldFillMode = RI->FillMode;
        if (OldFillMode != 4) {
            RI->SetFillMode(0);
            INT BaseVertexIndex = RI->SetDynamicStream(0, this);
            if (!(Flush_WhiteTexture_Init & 1)) {
                Flush_WhiteTexture_Init |= 1;
                new ((EWhere *)&Flush_WhiteTexture) FSolidColorTexture(FColor(128, 128, 128));
            }
            if (!Flush_HackMaterial) {
                Flush_HackMaterial = ConstructObject<UProxyBitmapMaterial>(&UProxyBitmapMaterial_PrivateStaticClass);
                GStaticRefs->Refs.AddItem(&Flush_HackMaterial);
                Flush_HackMaterial->SetTextureInterface(&Flush_WhiteTexture);
            }
            if (!Flush_FinalBlend) {
                Flush_FinalBlend = ConstructObject<UFinalBlend>(&UFinalBlend_PrivateStaticClass);
                GStaticRefs->Refs.AddItem(&Flush_FinalBlend);
                Flush_FinalBlend->Material = Flush_HackMaterial;
            }
            Flush_FinalBlend->ZTest = ZTest;
            FVector Fog(*GLineFogColor);
            RI->EnableLighting(0, 1, 0, 0, FSphere(Fog, 0));
            RI->SetMaterial((UMaterial *)Flush_FinalBlend);
            RI->SetIndexBuffer(0, 0);
            RI->DrawPrimitive(4, BaseVertexIndex, Vertices.Num() / 2, 0, Vertices.Num() - 1);
            Vertices.ArrayNum = 0;
            if (Vertices.Data) {
                GMalloc->Free(Vertices.Data);
                Vertices.Data = 0;
                Vertices.ArrayMax = 0;
            }
            RI->SetFillMode(OldFillMode);
        }
    }
}

// 0x1119a0
void FLineBatcher::DrawLine(FVector Start, FVector End, FColor Color)
{
    new (Vertices) FLineVertex(Start, Color);
    new (Vertices) FLineVertex(End, Color);
}
