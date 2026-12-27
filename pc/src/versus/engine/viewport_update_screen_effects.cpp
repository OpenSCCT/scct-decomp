// Work item 0321: Versus RVA 0x10af70 and 0x10b050 (LTCG unit, Engine viewport
// code). Both functions are UViewport members (Actor at +0x30, RenderTarget at
// +0xe4, RI at +0x140, Precaching at +0x14c, as recovered in item 0293). The
// render interface here carries Versus-specific screen-effect state and
// virtuals, so those keep neutral names.
//
// 0x10b050 constructs a camera scene node whose base constructor (0x1164b0)
// takes the render target in ECX, the camera actor in EBX and the location in
// EDI, and empties a TArray at +0x80 with a helper (0x68dc0) taking the array
// in ESI. Those callees are defined below, following their retail bodies, so
// the link gives them the same conventions; only the two viewport functions
// are the units being matched.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../math/core_math.h"
#include "../core/containers.h"
#include "../actor/actor_types.h"
#include "../actor/info.h"
#include "../actor/controller.h"
#include "../materials/base_texture.h"

#define NULL 0

// A TArray of 16-byte elements; Empty4 (0x68dc0) empties it to a slack of four.
struct FViewportEntry { DWORD A, B, C, D; };   // 16-byte element, unidentified

// Viewport render interface with Versus screen-effect state (neutral names).
// noinline: retail calls this helper (0x68dc0) rather than inlining it.
template <class T> __declspec(noinline) void Empty4(TArray<T> &Array)
{
    Array.ArrayNum = 0;
    if (Array.ArrayMax != 4) {
        Array.ArrayMax = 4;
        if (Array.Data == NULL)
            Array.Data = GMalloc->Malloc(4 * sizeof(T), L"FArray::Empty");
        else
            Array.Data = GMalloc->Realloc(Array.Data, 4 * sizeof(T), L"FArray");
    }
}

class FRenderInterface
{
public:
    virtual void PushState();                                      // +0x00
    virtual void PopState();                                       // +0x04
    virtual void Slot08();
    virtual void SetViewport(INT X, INT Y, INT Width, INT Height); // +0x0c
    virtual void Clear(UBOOL UseColor, FColor Color, UBOOL UseDepth, FLOAT Depth,
                       UBOOL UseStencil, DWORD Stencil);           // +0x10
    virtual void Slot14(); virtual void Slot18(); virtual void Slot1c();
    virtual void Slot20(); virtual void Slot24(); virtual void Slot28(); virtual void Slot2c();
    virtual void Slot30(); virtual void Slot34(); virtual void Slot38(); virtual void Slot3c();
    virtual void Slot40(); virtual void Slot44(); virtual void Slot48(); virtual void Slot4c();
    virtual void Slot50(); virtual void Slot54(); virtual void Slot58(); virtual void Slot5c();
    virtual void Slot60(); virtual void Slot64(); virtual void Slot68(); virtual void Slot6c();
    virtual void Slot70(); virtual void Slot74();
    virtual void UpdateEffects();                                  // +0x78
    virtual void Slot7c();
    virtual void Effect80(INT SizeX, INT SizeY);                   // +0x80
    virtual void Effect84(INT SizeX, INT SizeY, FLOAT Amount);     // +0x84
    virtual void BeginFade(INT SizeX, INT SizeY);                  // +0x88
    virtual void BeginFlash(INT SizeX, INT SizeY);                 // +0x8c
    virtual void Effect90(INT SizeX, INT SizeY, FLOAT Amount);     // +0x90
    virtual void Effect94(INT SizeX, INT SizeY, FLOAT Amount);     // +0x94
    virtual void Effect98();                                       // +0x98
    INT  Fading;                                                   // +0x04
    INT  Flashing;                                                 // +0x08
    BYTE EffectAlpha;                                              // +0x0c
};

class ULevel
{
public:
    BYTE unk_0[0x2c];
    ALevelInfo **Actors;                                           // +0x2c (Actors.Data)
    BYTE unk_30[0x13c - 0x30];
    void *Model;                                                   // +0x13c
};

#include "../render/render_targets.h"

class UViewport
{
public:
    BYTE unk_0[0x30];
    APlayerController *Actor;                                      // +0x30
    BYTE unk_34[0x80 - 0x34];
    TArray<FViewportEntry> Entries;                                // +0x80
    BYTE unk_8c[0xa0 - 0x8c];
    INT SizeX;                                                     // +0xa0
    INT SizeY;                                                     // +0xa4
    BYTE unk_a8[0xe4 - 0xa8];
    FViewportRenderTarget RenderTarget;                                    // +0xe4
    BYTE unk_f4[0x140 - 0xf4];
    FRenderInterface *RI;                                          // +0x140
    BYTE unk_144[0x14c - 0x144];
    INT Precaching;                                                // +0x14c
    BYTE unk_150[0x154 - 0x150];
    INT Suspended;                                                 // +0x154
    BYTE unk_158[0x18c - 0x158];
    void *PendingView;                                             // +0x18c

    void UpdateScreenEffects();                                    // 0x10af70
    // FAKEMATCH: the original is an ordinary member function; the link passes its
    // object on the stack, which __stdcall imitates here.
    void __stdcall DrawPendingView();                                      // 0x10b050
};

// --- 0x10af70 ---------------------------------------------------------------
void UViewport::UpdateScreenEffects()
{
    if (Suspended || Precaching)
        return;
    APlayerController *A = Actor;
    INT S = A->RendMap;
    if (S == 0x22) {
        A->RendMap = 5;
        RI->Fading = 1;
        RI->EffectAlpha = 30;
        RI->UpdateEffects();
    } else if (S == 0x25) {
        A->RendMap = 5;
        RI->Flashing = 1;
        RI->UpdateEffects();
    } else if (S == 5) {
        if (A->SquintingFactor != 0.0f)
            RI->EffectAlpha = (BYTE)(INT)(A->SquintingFactor * 28.0f);
        RI->UpdateEffects();
    } else if (S == 0x24) {
        RI->UpdateEffects();
    } else if (S == 0x26) {
        RI->UpdateEffects();
    }
}

// --- scene nodes (callees of 0x10b050, defined for their link conventions) --
class FRenderBase
{
public:
    virtual ~FRenderBase() {}
};

class FSceneNode : public FRenderBase
{
public:
    UViewport *Viewport;                                           // +0x04
    FRenderTarget *RenderTarget;                                   // +0x08
    FSceneNode *Parent;                                            // +0x0c
    INT Recursion;                                                 // +0x10
    BYTE unk_14[0x194 - 0x14];
    FVector ViewOrigin;                                            // +0x194
    BYTE unk_1a0[0x1bc - 0x1a0];
    ULevel *Level;                                                 // +0x1bc
    void *Model;                                                   // +0x1c0
    AActor *ViewActor;                                             // +0x1c4
    INT ViewZone;                                                  // +0x1c8
    INT InvisibleZone;                                             // +0x1cc
    INT Flags;                                                     // +0x1d0
    BYTE unk_1d4[0x1d8 - 0x1d4];
    FRotator ViewRotation;                                         // +0x1d8
    FLOAT FovAngle;                                                // +0x1e4

    FSceneNode(UViewport *InViewport, FRenderTarget *InRenderTarget); // 0x115450
    virtual ~FSceneNode() {}
    virtual void Slot04();
    virtual void Render(FRenderInterface *RI, UBOOL Clear);
};

void SceneNode_NoModel();                                          // 0x1090c0
// FAKEMATCH: the original is an ordinary member function; the link passes its
// object on the stack, which __stdcall imitates here.
void __stdcall Level_Initialise(ULevel *Level);                    // 0xf5830

FSceneNode::FSceneNode(UViewport *InViewport, FRenderTarget *InRenderTarget)
{
    Parent = NULL;
    Viewport = InViewport;
    RenderTarget = InRenderTarget;
    Recursion = 0;
    Level = InViewport->Actor->XLevel;
    Model = Level->Model;
    ViewZone = -1;
    InvisibleZone = -1;
    ViewActor = NULL;
    Flags = 0;
    if (*(INT *)((BYTE *)Model + 0xd8) == 0)
        SceneNode_NoModel();
    if (*(INT *)((BYTE *)Level + 0x4ae0) == 0)
        Level_Initialise(Level);
}

FPointRegion *PointRegion(const FVector *Location, void *Model, FPointRegion *Result, void *Hint); // 0x143370
void SceneNode_Setup(FSceneNode *Node);                            // 0x116670

class FCameraSceneNode : public FSceneNode
{
public:
    FCameraSceneNode(UViewport *InViewport, FRenderTarget *InRenderTarget, AActor *CameraActor,
                     const FVector &CameraLocation, const FRotator &CameraRotation, FLOAT CameraFOV); // 0x1164b0
    virtual void Render(FRenderInterface *RI, UBOOL Clear);
};

FCameraSceneNode::FCameraSceneNode(UViewport *InViewport, FRenderTarget *InRenderTarget, AActor *CameraActor,
                                   const FVector &CameraLocation, const FRotator &CameraRotation, FLOAT CameraFOV)
    : FSceneNode(InViewport, InRenderTarget)
{
    FPointRegion Temp;
    PointRegion(&CameraLocation, Model, &Temp, CameraActor->Level);
    ViewOrigin = CameraLocation;
    ViewActor = CameraActor;
    ViewZone = Viewport->Precaching ? 0 : PointRegion(&ViewOrigin, Model, &Temp, CameraActor->Level)->ZoneNumber;
    ViewRotation = CameraRotation;
    FovAngle = CameraFOV;
    SceneNode_Setup(this);
}

// Versus scene node rendering the viewport's pending view (vtable 0x10c036bc).
class FPendingViewSceneNode : public FCameraSceneNode
{
public:
    void *PendingView;                                             // +0x1e8
    FPendingViewSceneNode(UViewport *InViewport, FRenderTarget *InRenderTarget, AActor *CameraActor,
                          const FVector &CameraLocation, const FRotator &CameraRotation, FLOAT CameraFOV,
                          void *InPendingView)
        : FCameraSceneNode(InViewport, InRenderTarget, CameraActor, CameraLocation, CameraRotation, CameraFOV),
          PendingView(InPendingView) {}
    virtual void Render(FRenderInterface *RI, UBOOL Clear);
};

// --- 0x10b050 ---------------------------------------------------------------
void __stdcall UViewport::DrawPendingView()
{
    if (Suspended || Precaching)
        return;

    if (PendingView) {
        APlayerController *A = Actor;
        AActor *ViewActor = (AActor *)A;
        FVector CameraLocation = A->Location;
        FRotator CameraRotation = A->Rotation;
        RI->Clear(0, FColor(0, 0, 0), 1, 1.0f, 0, 0);
        Actor->PlayerCalcView(ViewActor, CameraLocation, CameraRotation, 1);
        {
            FPendingViewSceneNode Node(this, &RenderTarget, ViewActor, CameraLocation, CameraRotation,
                                       Actor->FovAngle, PendingView);
            FSceneNode *N = &Node;
            N->Render(RI, 1);
        }
        PendingView = NULL;
    }

    if (Actor->bCaptureRemanence) {
        RI->Effect80(SizeX, SizeY);
        Actor->bCaptureRemanence = 0;
    }
    INT S = Actor->RendMap;
    if (S != 0x24 && S != 0x26 && !RI->Flashing && Actor->RemanenceBlendFactor > 0.0039f)
        RI->Effect84(SizeX, SizeY, Actor->RemanenceBlendFactor);

    if (RI->Fading) {
        RI->BeginFade(SizeX, SizeY);
        RI->EffectAlpha = 0;
        RI->Fading = 0;
        Actor->RendMap = 0x22;
    } else if (RI->Flashing) {
        RI->BeginFlash(SizeX, SizeY);
        RI->Flashing = 0;
        Actor->RendMap = 0x25;
    } else {
        S = Actor->RendMap;
        if (S == 5) {
            RI->EffectAlpha = 0;
            RI->Effect98();
        } else if (S == 0x24) {
            RI->Effect90(SizeX, SizeY, *(FLOAT *)&Actor->XLevel->Actors[0]->pThermalTexture_A);
        } else if (S == 0x26) {
            RI->Effect94(SizeX, SizeY, *(FLOAT *)&Actor->XLevel->Actors[0]->pThermalTexture_A);
        }
    }
    RI->SetViewport(0, 0, SizeX, SizeY);
    Empty4(Entries);

    S = Actor->RendMap;
    if ((S == 0x24 || S == 0x26 || S == 0x25) && Actor->RemanenceBlendFactor > 0.0039f)
        RI->Effect84(SizeX, SizeY, Actor->RemanenceBlendFactor);
}

// Scaffolding for the link, not part of the unit. Taking DrawPendingView's
// address keeps its standard __stdcall convention (this on the stack, ret 4),
// as retail has it; with only in-file callers the link moves `this` into ESI.
void Escape(void *);
void Driver_10af70(UViewport *P) { P->UpdateScreenEffects(); }
typedef void (__stdcall UViewport::*ViewportFn)();
extern ViewportFn KeepDrawPendingView;
void Driver_10b050() { KeepDrawPendingView = &UViewport::DrawPendingView; }
