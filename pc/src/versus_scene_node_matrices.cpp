// versus_scene_node_matrices.cpp -- the view and projection matrices of a camera scene node
#include "versus_build.h"
#include "unreal_types.h"

class UViewport;
class FRenderInterface;

extern FLOAT NEAR_CLIPPING_PLANE;
extern FLOAT FAR_CLIPPING_PLANE;            // 0x10c73b0c

#define PI (3.1415926535897932)

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator-() const { return FVector(-X, -Y, -Z); }
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW);
};

struct FRotator {
    INT Pitch, Yaw, Roll;
};

struct FMatrix {
    FLOAT M[4][4];

    FMatrix() {}
    FMatrix(const FPlane &InX, const FPlane &InY, const FPlane &InZ, const FPlane &InW);
    void operator*=(const FMatrix &Other);
    FMatrix operator*(const FMatrix &Other) const;
    FPlane TransformFPlane(const FPlane &Plane) const;
    FPlane TransformNormal(const FVector &Normal) const
    {
        return TransformFPlane(FPlane(Normal.X, Normal.Y, Normal.Z, 0.f));
    }
    FLOAT Determinant() const;
    FMatrix Inverse() const;
};

struct FTranslationMatrix : public FMatrix {
    FTranslationMatrix(const FVector &Delta);
};

struct FInverseRotationMatrix : public FMatrix {
    FInverseRotationMatrix(const FRotator &Rotation);
};

struct FPerspectiveMatrix : public FMatrix {
    FPerspectiveMatrix(FLOAT FOVX, FLOAT FOVY, FLOAT MultFOVX, FLOAT MultFOVY, FLOAT MinZ,
                       FLOAT MaxZ);
};

class FRenderTarget {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual INT GetWidth();                 // +0x1c
    virtual INT GetHeight();                // +0x20
};

class UViewport {
public:
    BYTE  unk_0[0xa0];
    INT   SizeX, SizeY;                     // +0xa0
    FLOAT unk_a8;                           // +0xa8, scales the view's first axis
    FLOAT AspectRatio;                      // +0xac
};

class FSceneNode {
public:
    virtual ~FSceneNode() {}

    UViewport     *Viewport;
    FRenderTarget *RenderTarget;
    FSceneNode    *Parent;
    INT            Recursion;
    FMatrix        WorldToCamera;           // +0x14
    FMatrix        CameraToWorld;           // +0x54
    FMatrix        CameraToScreen;          // +0x94
    FMatrix        ScreenToCamera;          // +0xd4
    FMatrix        WorldToScreen;           // +0x114
    FMatrix        ScreenToWorld;           // +0x154
    FVector        ViewOrigin;              // +0x194
    FVector        CameraX;                 // +0x1a0
    FVector        CameraY;                 // +0x1ac
    FLOAT          Determinant;             // +0x1b8
};

class FLevelSceneNode : public FSceneNode {
public:
    BYTE unk_1bc[0x1d8 - 0x1bc];
};

class FCameraSceneNode : public FLevelSceneNode {
public:
    void UpdateMatrices();

    FRotator ViewRotation;                  // +0x1d8
    FLOAT    FovAngle;                      // +0x1e4
};

// FCameraSceneNode::UpdateMatrices
void FCameraSceneNode::UpdateMatrices()
{
    WorldToCamera = FTranslationMatrix(-ViewOrigin);
    WorldToCamera *= FInverseRotationMatrix(ViewRotation);
    WorldToCamera *= FMatrix(FPlane(0.f, 0.f, 1.f, 0.f),
                             FPlane(Viewport->unk_a8, 0.f, 0.f, 0.f),
                             FPlane(0.f, Viewport->AspectRatio, 0.f, 0.f),
                             FPlane(0.f, 0.f, 0.f, 1.f));
    CameraToWorld = WorldToCamera.Inverse();

    FLOAT HalfFov = FovAngle * (FLOAT)(PI / 360.0);
    CameraToScreen = FPerspectiveMatrix(HalfFov, HalfFov, 1.f,
                                        (FLOAT)RenderTarget->GetWidth() / RenderTarget->GetHeight(),
                                        NEAR_CLIPPING_PLANE, FAR_CLIPPING_PLANE);
    ScreenToCamera = CameraToScreen.Inverse();
    WorldToScreen = WorldToCamera * CameraToScreen;
    ScreenToWorld = ScreenToCamera * CameraToWorld;
    Determinant = WorldToScreen.Determinant();
    CameraX = ScreenToWorld.TransformNormal(FVector(2.f / Viewport->SizeX, 0.f, 0.f));
    CameraY = ScreenToWorld.TransformNormal(FVector(0.f, 2.f / Viewport->SizeY, 0.f));
}

// Scaffolding for the link, not part of the unit.
void Driver_116670(FCameraSceneNode *Node, FCameraSceneNode *Other)
{
    Node->UpdateMatrices();
    Other->UpdateMatrices();
}
