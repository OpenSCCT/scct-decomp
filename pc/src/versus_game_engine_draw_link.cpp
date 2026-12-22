// versus_game_engine_draw_link.cpp -- bodies UGameEngine::Draw is linked with
#include "versus_game_engine_draw_layout.h"

struct FGlobalMath {
    void SinCos(INT Angle, FLOAT *OutSin, FLOAT *OutCos);
};
extern FGlobalMath GMath;
extern const FVector &GMath_UnitY;
extern const FVector &GMath_UnitZ;
extern const FVector &GMath_Zero;
extern const FVector &GMath_UnitX;

// FMatrix::operator*=, RVA 0x4fc30
__declspec(noinline) void FMatrix::operator*=(const FMatrix &Other)
{
    FMatrix Result;
    Result.M[0][0] = M[0][0] * Other.M[0][0] + M[0][1] * Other.M[1][0] + M[0][2] * Other.M[2][0]
        + M[0][3] * Other.M[3][0];
    Result.M[0][1] = M[0][0] * Other.M[0][1] + M[0][1] * Other.M[1][1] + M[0][2] * Other.M[2][1]
        + M[0][3] * Other.M[3][1];
    Result.M[0][2] = M[0][0] * Other.M[0][2] + M[0][1] * Other.M[1][2] + M[0][2] * Other.M[2][2]
        + M[0][3] * Other.M[3][2];
    Result.M[0][3] = M[0][0] * Other.M[0][3] + M[0][1] * Other.M[1][3] + M[0][2] * Other.M[2][3]
        + M[0][3] * Other.M[3][3];

    Result.M[1][0] = M[1][0] * Other.M[0][0] + M[1][1] * Other.M[1][0] + M[1][2] * Other.M[2][0]
        + M[1][3] * Other.M[3][0];
    Result.M[1][1] = M[1][0] * Other.M[0][1] + M[1][1] * Other.M[1][1] + M[1][2] * Other.M[2][1]
        + M[1][3] * Other.M[3][1];
    Result.M[1][2] = M[1][0] * Other.M[0][2] + M[1][1] * Other.M[1][2] + M[1][2] * Other.M[2][2]
        + M[1][3] * Other.M[3][2];
    Result.M[1][3] = M[1][0] * Other.M[0][3] + M[1][1] * Other.M[1][3] + M[1][2] * Other.M[2][3]
        + M[1][3] * Other.M[3][3];

    Result.M[2][0] = M[2][0] * Other.M[0][0] + M[2][1] * Other.M[1][0] + M[2][2] * Other.M[2][0]
        + M[2][3] * Other.M[3][0];
    Result.M[2][1] = M[2][0] * Other.M[0][1] + M[2][1] * Other.M[1][1] + M[2][2] * Other.M[2][1]
        + M[2][3] * Other.M[3][1];
    Result.M[2][2] = M[2][0] * Other.M[0][2] + M[2][1] * Other.M[1][2] + M[2][2] * Other.M[2][2]
        + M[2][3] * Other.M[3][2];
    Result.M[2][3] = M[2][0] * Other.M[0][3] + M[2][1] * Other.M[1][3] + M[2][2] * Other.M[2][3]
        + M[2][3] * Other.M[3][3];

    Result.M[3][0] = M[3][0] * Other.M[0][0] + M[3][1] * Other.M[1][0] + M[3][2] * Other.M[2][0]
        + M[3][3] * Other.M[3][0];
    Result.M[3][1] = M[3][0] * Other.M[0][1] + M[3][1] * Other.M[1][1] + M[3][2] * Other.M[2][1]
        + M[3][3] * Other.M[3][1];
    Result.M[3][2] = M[3][0] * Other.M[0][2] + M[3][1] * Other.M[1][2] + M[3][2] * Other.M[2][2]
        + M[3][3] * Other.M[3][2];
    Result.M[3][3] = M[3][0] * Other.M[0][3] + M[3][1] * Other.M[1][3] + M[3][2] * Other.M[2][3]
        + M[3][3] * Other.M[3][3];
    *this = Result;
}

// FInverseRotationMatrix::FInverseRotationMatrix, RVA 0x50ed0
__declspec(noinline) FInverseRotationMatrix::FInverseRotationMatrix(const FRotator &Rot)
{
    FLOAT S, C;
    GMath.SinCos(-Rot.Yaw, &S, &C);
    FPlane W(GMath_Zero, 1.f);
    *(FMatrix *)this = FMatrix(FPlane(+C, +S, 0.f, 0.f), FPlane(-S, +C, 0.f, 0.f),
        FPlane(GMath_UnitZ, 0.f), W);
    GMath.SinCos(-Rot.Pitch, &S, &C);
    *this *= FMatrix(FPlane(+C, 0.f, +S, 0.f), FPlane(GMath_UnitY, 0.f), FPlane(-S, 0.f, +C,
        0.f), W);
    GMath.SinCos(-Rot.Roll, &S, &C);
    *this *= FMatrix(FPlane(GMath_UnitX, 0.f), FPlane(0.f, +C, -S, 0.f), FPlane(0.f, +S, +C,
        0.f), W);
}

void Escape(void *);

// FAKEMATCH: the original is FCanvasUtil::Flush, RVA 0x111c60. Only the register of `this` matters.
__declspec(noinline) void FCanvasUtil::Flush()
{
    Escape(this);
    Escape(unk_0);
}

// FAKEMATCH: the original is UViewport::UpdateScreenEffects, RVA 0x10af70. Only the register of
// `this` matters.
__declspec(noinline) void UViewport::UpdateScreenEffects()
{
    Escape(this);
    Escape(Actor);
}

class AZoneInfo;

struct FPointRegion {
    AZoneInfo *Zone;
    INT        iLeaf;
    BYTE       ZoneNumber;

    FPointRegion() {}
    FPointRegion(AZoneInfo *InZone) : Zone(InZone), iLeaf(-1), ZoneNumber(0) {}
};

struct FZoneProperties {
    AZoneInfo *ZoneActor;
    BYTE       unk_4[0x10 - 0x4];
};

struct FBspNode {
    FPlane Plane;
    BYTE   unk_10[0x30 - 0x10];
    INT    iChild[2];                       // +0x30: behind, in front
    BYTE   unk_38[0x4c - 0x38];
    short  iLeaf[2];
    BYTE   unk_50[0x58 - 0x50];
    BYTE   iZone[2];
    BYTE   NumVertices;
    BYTE   NodeFlags;

    UBOOL IsCsg() const { return NumVertices > 0 && !(NodeFlags & 0x21); }
};

class ULevel : public UObject {
public:
    BYTE    unk_28[0x13c - 0x28];
    UModel *Model;                          // +0x13c
    BYTE    unk_140[0x4ae0 - 0x140];
    INT     unk_4ae0;

    void __stdcall BuildRenderData();
};

class UModel : public UObject {
public:
    BYTE                    unk_28[0x54 - 0x28];
    TArray<FBspNode>        Nodes;          // +0x54
    BYTE                    unk_60[0xd8 - 0x60];
    INT                     NumSections;    // +0xd8
    BYTE                    unk_dc[0x104 - 0xdc];
    UBOOL                   RootOutside;    // +0x104
    BYTE                    unk_108[0x114 - 0x108];
    TArray<FZoneProperties> Zones;          // +0x114

    AZoneInfo *GetZoneActor(INT Index)
    {
        return Index < Zones.Num() ? Zones(Index).ZoneActor : 0;
    }
    void BuildRenderData();
    FPointRegion PointRegion(AZoneInfo *Zone, const FVector &Location);
};

// UModel::PointRegion, RVA 0x143370
__declspec(noinline) FPointRegion UModel::PointRegion(AZoneInfo *Zone, const FVector &Location)
{
    FPointRegion Result(Zone);
    if (Nodes.Num()) {
        INT iNode = 0;
        INT iPrevNode = 0;
        INT IsFront = 0;
        UBOOL Outside = RootOutside;
        while (iNode != -1) {
            const FBspNode &Node = Nodes(iNode);
            IsFront = Node.Plane.X * Location.X + Node.Plane.Y * Location.Y +
                Node.Plane.Z * Location.Z - Node.Plane.W >= 0.f;
            Outside = IsFront ? (Outside || Node.IsCsg()) : (Outside && !Node.IsCsg());
            iPrevNode = iNode;
            iNode = Node.iChild[IsFront];
        }

        Result.iLeaf = Nodes(iPrevNode).iLeaf[IsFront];
        Result.ZoneNumber = Zones.Num() ? Nodes(iPrevNode).iZone[IsFront] : 0;
        Result.Zone = GetZoneActor(Result.ZoneNumber) ? GetZoneActor(Result.ZoneNumber) : Zone;
    }
    return Result;
}

// FAKEMATCH: the original is UModel::BuildRenderData, RVA 0x1090c0.
__declspec(noinline) void UModel::BuildRenderData()
{
    Escape(this);
    Escape(&NumSections);
}

// FLevelSceneNode::FLevelSceneNode, RVA 0x115450
__declspec(noinline) FLevelSceneNode::FLevelSceneNode(UViewport *InViewport,
                                                      FRenderTarget *InTarget)
    : FSceneNode(InViewport, InTarget)
{
    Level = InViewport->Actor->XLevel;
    Model = Level->Model;
    ViewZone = -1;
    InvisibleZone = -1;
    ViewActor = 0;
    StencilRef = 0;
    if (!Model->NumSections)
        Model->BuildRenderData();
    if (!Level->unk_4ae0)
        Level->BuildRenderData();
}

// FCameraSceneNode::FCameraSceneNode, RVA 0x1165a0
__declspec(noinline) FCameraSceneNode::FCameraSceneNode(UViewport *InViewport,
    FRenderTarget *InRenderTarget, AActor *InViewActor, AActor *CameraActor, FLOAT InFovAngle)
    : FLevelSceneNode(InViewport, InRenderTarget)
{
    CameraActor->GetViewpoint(ViewOrigin, ViewRotation);
    Model->PointRegion((AZoneInfo *)InViewActor->Level, ViewOrigin);
    ViewActor = InViewActor;
    ViewZone = Viewport->Precaching
        ? 0 : Model->PointRegion((AZoneInfo *)InViewActor->Level, ViewOrigin).ZoneNumber;
    FovAngle = InFovAngle;
    UpdateMatrices();
}

void Driver_DrawLink(const FRotator *Rotation, void *Mem)
{
    Escape(&GMath);
    Escape(new (Mem) FInverseRotationMatrix(*Rotation));
}
