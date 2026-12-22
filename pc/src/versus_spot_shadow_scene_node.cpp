// versus_spot_shadow_scene_node.cpp -- the scene that a spot light sees: its view volume and its
// render pass (Versus)
typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
};

struct FConvexVolume {
    FPlane BoundingPlanes[32];
    INT NumPlanes;

    FConvexVolume() {}
};

struct FColor {
    BYTE B, G, R, A;

    FColor(BYTE InR, BYTE InG, BYTE InB, BYTE InA = 255) : B(InB), G(InG), R(InR), A(InA) {}
};

class FRenderInterface {
public:
    virtual void PushState();
    virtual void PopState();
    virtual void unk_08();
    virtual void unk_0c();
    virtual void Clear(UBOOL UseColor, FColor Color, UBOOL UseDepth, FLOAT Depth, UBOOL UseStencil,
                       DWORD Stencil);
};

// The render data of a spot light, kept at AActor::LightRenderData.
class FSpotShadowLight {
public:
    BYTE unk_00[0x50];
    FVector Vertices[8]; // 0x50
    FPlane Planes[6];    // 0xb0
};

class AActor {
public:
    BYTE unk_00[0x130];
    FSpotShadowLight *LightRenderData; // 0x130
};

class APlayerController : public AActor {
public:
    BYTE unk_134[0x4fc - 0x134];
    INT RendMap; // 0x4fc
};

class UViewport {
public:
    BYTE unk_00[0x30];
    APlayerController *Actor; // 0x30
};

class FSceneNode {
public:
    virtual ~FSceneNode();
    virtual FSceneNode *AsSceneNode();
    virtual void Render(FRenderInterface *RI, UBOOL Nested);
    virtual void unk_0c();
    virtual void unk_10();
    virtual void unk_14();
    virtual void unk_18();
    virtual void unk_1c();
    virtual void unk_20();

    UViewport *Viewport; // 0x04
    BYTE unk_08[0x1bc - 0x08];
};

class FLevelSceneNode : public FSceneNode {
public:
    virtual void Render(FRenderInterface *RI, UBOOL Nested); // 0x115da0
    virtual FConvexVolume GetViewFrustum();                 // 0x115780

    BYTE unk_1bc[0x1d8 - 0x1bc];
};

// The render map of the shadow scenes. Its original name is not established.
enum { REN_23 = 0x23 };

class FSpotShadowSceneNode : public FLevelSceneNode {
public:
    virtual void Render(FRenderInterface *RI, UBOOL Nested);
    virtual FConvexVolume GetViewFrustum();

    FLevelSceneNode *ViewScene; // 0x1d8
    AActor *LightActor;         // 0x1dc
};

// 0x117090: FSpotShadowSceneNode::GetViewFrustum. The planes of the light's own volume, turned
// around; the sixth is left out.
FConvexVolume FSpotShadowSceneNode::GetViewFrustum()
{
    FConvexVolume Result;
    FSpotShadowLight *Light = LightActor->LightRenderData;
    Result.NumPlanes = 5;
    for (INT i = 0; i < Result.NumPlanes; i++) {
        Result.BoundingPlanes[i] = Light->Planes[i];
        Result.BoundingPlanes[i].X *= -1.f;
        Result.BoundingPlanes[i].Y *= -1.f;
        Result.BoundingPlanes[i].Z *= -1.f;
        Result.BoundingPlanes[i].W *= -1.f;
    }
    return Result;
}

// 0x117170: FSpotShadowSceneNode::Render. Clears the target, then draws the level with the render
// map of the shadow scenes.
void FSpotShadowSceneNode::Render(FRenderInterface *RI, UBOOL Nested)
{
    RI->PushState();
    RI->Clear(0, FColor(0, 0, 0), 1, 1.f, 0, 0);
    INT RendMap = Viewport->Actor->RendMap;
    Viewport->Actor->RendMap = REN_23;
    FLevelSceneNode::Render(RI, Nested);
    Viewport->Actor->RendMap = RendMap;
    RI->PopState();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_117090(const FSpotShadowSceneNode *Node)
{
    Escape(new FSpotShadowSceneNode(*Node));
}
