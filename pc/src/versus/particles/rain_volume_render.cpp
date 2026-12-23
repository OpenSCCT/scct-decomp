// rain_volume_render.cpp -- drawing the rain planes of a rain volume
#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#define VERSUS_MATRIX_TRANSFORM_VECTOR_CALLED   // retail calls the copy out of line
#include "rain_volume_render.h"

// FAKEMATCH: the original is FSphere(const FVector &, FLOAT). Retail copies the center once more here, as
// a parameter that is passed by value does. The name is invented.
inline FSphere SphereAt(FVector Center, FLOAT Radius)
{
    return FSphere(Center, Radius);
}

// FAKEMATCH: the original indexes the arrays themselves. The bytes need one more inline call between
// the source and the element here.
template<class T> inline T *DataOf(TArray<T> &Array) { return (T *)Array.Data; }
template<class T> inline T &ItemAt(TArray<T> &Array, INT Index) { return DataOf(Array)[Index]; }

// FAKEMATCH: the original is an expression in RenderRainVolume, 0x104d70, that is not found yet.
//
// Retail keeps the conversion of these lengths to DOUBLE in the frame and shares it between the
// corners. The compiler does that here only when the conversion sits under arithmetic that folds
// away late, and the operand order of the sums depends on how many such nodes there are. A factor
// of one, eight times over, gives the same bytes. It has no meaning of its own.
#define WIDEN(Value) ((Value) * K * K * K * K * K * K * K * K)

// RenderRainVolume: fills the volume with planes of rain that face the camera
//
// The planes stand parallel to the YZ and the XZ sides of the volume, in pairs before and behind
// the camera, and fade with their distance. Every corner is in the volume's own space.
// FAKEMATCH: the original is a plain function whose stack convention the linker chose, 0x104d70
void __stdcall RenderRainVolume(AERainVolume *Volume, FLevelSceneNode *SceneNode,
                                FRenderInterface *RI)
{
    static FLOAT ScrollX = 0.f;
    static FLOAT ScrollY = 0.f;
    static FLOAT ScrollV1 = 0.f;
    static FLOAT ScrollV2 = 0.f;

    if (RI->CurrentPass != 0 && RI->CurrentPass != 6)
        return;
    if (!Volume->m_weatherProperties.m_RainMaterial
        || Volume->m_weatherProperties.m_RainMatScale <= 0.0)
        return;
    if (Volume->m_weatherProperties.m_RainThickness == 0.0)
        Volume->m_weatherProperties.m_RainThickness = 80.f;

    RI->TransformTarget->EnableLighting(RI, 0, 1, 0, 0, SphereAt(GMath_Zero, 0.f));
    RI->TransformTarget->SetMaterial(RI, Volume->m_weatherProperties.m_RainMaterial, 0);
    RI->SetCullMode(2);
    Volume->m_pPrimitive->VertexStream.Vertices.Empty();

    FMatrix LocalToWorld = FRotationMatrix(Volume->Rotation) * FTranslationMatrix(Volume->Location);
    FMatrix WorldToLocal = LocalToWorld.Inverse();
    FBox Box(FVector(Volume->m_RainVolume.Min.X * Volume->DrawScale * Volume->DrawScale3D.X,
                     Volume->m_RainVolume.Min.Y * Volume->DrawScale * Volume->DrawScale3D.Y,
                     (Volume->m_RainVolume.Min.Z * Volume->DrawScale3D.Z) * Volume->DrawScale),
             FVector(Volume->m_RainVolume.Max.X * Volume->DrawScale * Volume->DrawScale3D.X,
                     Volume->m_RainVolume.Max.Y * Volume->DrawScale * Volume->DrawScale3D.Y,
                     (Volume->m_RainVolume.Max.Z * Volume->DrawScale3D.Z) * Volume->DrawScale));
    FVector ViewDirection = WorldToLocal.TransformNormal(FVector(SceneNode->WorldToCamera.M[0][2],
                                                                SceneNode->WorldToCamera.M[1][2],
                                                                SceneNode->WorldToCamera.M[2][2]));
    FVector ViewLocation = WorldToLocal.TransformFVector(FVector(SceneNode->CameraToWorld.M[3][0],
                                                                 SceneNode->CameraToWorld.M[3][1],
                                                                 SceneNode->CameraToWorld.M[3][2]));
    FLOAT TiltTop = ViewDirection.Z >= 0.f ? ViewDirection.Z * 0.5f : 0.f;
    FLOAT TiltBottom = ViewDirection.Z < 0.f ? ViewDirection.Z * -0.5f : 0.f;

    ScrollX = 0.f;
    ScrollY = 0.f;
    ScrollV1 = 0.f;
    ScrollV2 = 0.f;

    // FAKEMATCH: the original has no such factor; it belongs to WIDEN
    DOUBLE K = 1.0;
    FLOAT Fade;
    FRainVertex Vertex;
    FLOAT InvScale = 1.f / Volume->m_weatherProperties.m_RainMatScale;
    FLOAT SizeV = (Box.Max.Z - Box.Min.Z) * InvScale;
    FLOAT SizeY = Box.Max.Y - Box.Min.Y;
    FLOAT SizeU = SizeY * InvScale;

    FLOAT HalfDistance = Volume->m_DistanceToCamera * 0.5f;
    FLOAT Center = ViewLocation.X;
    Center = Clamp(Center, Box.Min.X - HalfDistance, Box.Max.X + HalfDistance);
    FLOAT Front = Center + HalfDistance;
    FLOAT Back = Center - HalfDistance;
    INT RandomIndex = 0;
    UBOOL bContinue;
    do {
        bContinue = 0;
        Fade = Clamp((Volume->m_RainFalloff - (Front - Center)) / Volume->m_RainFalloff
                               * Volume->m_RainFadeScale, 0.f, 1.f) * 255.f;
        Vertex.Color.R = Vertex.Color.G = Vertex.Color.B = (BYTE)Fade;
        Vertex.Color.A = 255;
        INT TableIndex = RandomIndex % 16;
        FLOAT RandomU = AERainVolume_RandomTable[TableIndex];
        FLOAT RandomV = AERainVolume_RandomTable[TableIndex + 1];
        for (INT i = 0; i < 2; i++) {
            FLOAT OffsetX = ScrollX;
            FLOAT OffsetY = ScrollY;
            FLOAT Top, Bottom;
            if (i == 0) {
                if (!(Front >= Box.Min.X && Front <= Box.Max.X && Fade != 0.f
                      && fabs(Front - ViewLocation.X) <= Volume->m_maxDistFromCamera))
                    continue;
                Top = Max(Front - TiltTop * Volume->m_DistanceToCamera, Box.Min.X);
                Bottom = Max(Front - TiltBottom * Volume->m_DistanceToCamera, Box.Min.X);
                bContinue = 1;
            } else {
                if (!(Back >= Box.Min.X && Back <= Box.Max.X && Fade != 0.f
                      && fabs(Back - ViewLocation.X) <= Volume->m_maxDistFromCamera))
                    continue;
                Top = Min(Back + TiltTop * Volume->m_DistanceToCamera, Box.Max.X);
                Bottom = Min(Back + TiltBottom * Volume->m_DistanceToCamera, Box.Max.X);
                bContinue = 1;
            }
            if (Volume->m_clampOutsidePlanes) {
                if (Top - ScrollX < Box.Min.X)
                    OffsetX = Top - Box.Min.X;
                if (Top - OffsetX > Box.Max.X)
                    OffsetX = Top - Box.Max.X;
            } else if (Top - ScrollX < Box.Min.X || Top - ScrollX > Box.Max.X) {
                continue;
            }
            if (fabs(ScrollY) > WIDEN(SizeY))
                OffsetY = SizeY;

            INT Index = Volume->m_pPrimitive->VertexStream.Vertices.ArrayNum;
            Volume->m_pPrimitive->VertexStream.Vertices.FArray::AddZeroed(
                sizeof(FRainVertex), 6);
            Vertex.Position.X = (-OffsetX) + Top;
            Vertex.Position.Y = WIDEN(Box.Min.Y) + (WIDEN(OffsetY) < 0.0 ? -OffsetY : 0.0);
            Vertex.Position.Z = Box.Max.Z;
            Vertex.U = RandomU;
            Vertex.V = RandomV;
            ItemAt(Volume->m_pPrimitive->VertexStream.Vertices, Index) = Vertex;
            Vertex.Position.Y = WIDEN(Box.Max.Y) + (WIDEN(OffsetY) > 0.0 ? -OffsetY : 0.0);
            Vertex.U = RandomU + SizeU;
            ItemAt(Volume->m_pPrimitive->VertexStream.Vertices, Index + 1) = Vertex;
            Vertex.Position.X = Bottom;
            Vertex.Position.Y = WIDEN(Box.Min.Y) + (WIDEN(OffsetY) > 0.0 ? WIDEN(OffsetY) : 0.0);
            Vertex.Position.Z = Box.Min.Z;
            Vertex.U = RandomU + ScrollV1;
            Vertex.V = RandomV + SizeV;
            ItemAt(Volume->m_pPrimitive->VertexStream.Vertices, Index + 2) = Vertex;
            Vertex.Position.Y = WIDEN(Box.Max.Y) + (WIDEN(OffsetY) < 0.0 ? WIDEN(OffsetY) : 0.0);
            Vertex.U = RandomU + SizeU + ScrollV1;
            ItemAt(Volume->m_pPrimitive->VertexStream.Vertices, Index + 3) = Vertex;
            ItemAt(Volume->m_pPrimitive->VertexStream.Vertices, Index + 4) =
                Volume->m_pPrimitive->VertexStream.Vertices(Index + 2);
            ItemAt(Volume->m_pPrimitive->VertexStream.Vertices, Index + 5) =
                Volume->m_pPrimitive->VertexStream.Vertices(Index + 1);

            if (WIDEN(OffsetY) != 0.0 && fabs(WIDEN(OffsetY)) <= WIDEN(SizeY)) {
                Index = Volume->m_pPrimitive->VertexStream.Vertices.ArrayNum;
                Volume->m_pPrimitive->VertexStream.Vertices.FArray::AddZeroed(
                    sizeof(FRainVertex), 3);
                FLOAT OffsetU = fabs(WIDEN(OffsetY)) / Volume->m_weatherProperties.m_RainMatScale;
                if (WIDEN(OffsetY) < 0.0) {
                    Vertex.Position.X = (-OffsetX) + Top;
                    Vertex.Position.Y = Box.Min.Y;
                    Vertex.Position.Z = Box.Max.Z;
                    Vertex.U = RandomU;
                    Vertex.V = RandomV;
                    ItemAt(Volume->m_pPrimitive->VertexStream.Vertices, Index) = Vertex;
                    Vertex.Position.Y = (-OffsetY) + Box.Min.Y;
                    Vertex.U = OffsetU + RandomU;
                    ItemAt(Volume->m_pPrimitive->VertexStream.Vertices, Index + 1) = Vertex;
                    Vertex.Position.X = Bottom;
                    Vertex.Position.Y = Box.Min.Y;
                    Vertex.Position.Z = Box.Min.Z;
                    Vertex.V = RandomV + SizeV;
                    ItemAt(Volume->m_pPrimitive->VertexStream.Vertices, Index + 2) = Vertex;
                } else {
                    Vertex.Position.X = (-OffsetX) + Top;
                    Vertex.Position.Y = (-OffsetY) + Box.Max.Y;
                    Vertex.Position.Z = Box.Max.Z;
                    Vertex.U = OffsetU + RandomU;
                    Vertex.V = RandomV;
                    ItemAt(Volume->m_pPrimitive->VertexStream.Vertices, Index) = Vertex;
                    Vertex.Position.Y = Box.Max.Y;
                    Vertex.U = RandomU;
                    ItemAt(Volume->m_pPrimitive->VertexStream.Vertices, Index + 1) = Vertex;
                    Vertex.Position.X = Bottom;
                    Vertex.Position.Z = Box.Min.Z;
                    Vertex.U = OffsetU + RandomU;
                    Vertex.V = RandomV + SizeV;
                    ItemAt(Volume->m_pPrimitive->VertexStream.Vertices, Index + 2) = Vertex;
                }
            }
        }
        Front += Volume->m_weatherProperties.m_RainThickness;
        Back -= Volume->m_weatherProperties.m_RainThickness;
        RandomIndex += 2;
    } while (bContinue);

    {
        FLOAT SizeX = Box.Max.X - Box.Min.X;
        FLOAT SizeU = SizeX / Volume->m_weatherProperties.m_RainMatScale;
        FLOAT HalfDistance = Volume->m_DistanceToCamera * 0.5f;
        FLOAT Center = ViewLocation.Y;
        Center = Clamp(Center, Box.Min.Y - HalfDistance, Box.Max.Y + HalfDistance);
        Front = Center + HalfDistance;
        FLOAT Back = Center - HalfDistance;
        INT RandomIndex = 0;
        UBOOL bContinue;
        do {
            INT TableIndex = 15 - RandomIndex % 16;
            FLOAT RandomU = AERainVolume_RandomTable[TableIndex];
            FLOAT RandomV = AERainVolume_RandomTable[TableIndex + 1];
            bContinue = 0;
            Fade = Clamp((Volume->m_RainFalloff - (Front - Center)) / Volume->m_RainFalloff
                                   * Volume->m_RainFadeScale, 0.f, 1.f) * 255.f;
            Vertex.Color.R = Vertex.Color.G = Vertex.Color.B = (BYTE)Fade;
            Vertex.Color.A = 255;
            for (INT i = 0; i < 2; i++) {
                FLOAT OffsetX = ScrollX;
                FLOAT OffsetY = ScrollY;
                FLOAT Top, Bottom;
                if (i == 0) {
                    if (!(Front >= Box.Min.Y && Front <= Box.Max.Y && Fade != 0.f
                          && fabs(Front - ViewLocation.Y) <= Volume->m_maxDistFromCamera))
                        continue;
                    Top = Max(Front - TiltTop * Volume->m_DistanceToCamera, Box.Min.Y);
                    Bottom = Max(Front - TiltBottom * Volume->m_DistanceToCamera, Box.Min.Y);
                    bContinue = 1;
                } else {
                    if (!(Back >= Box.Min.Y && Back <= Box.Max.Y && Fade != 0.f
                          && fabs(Back - ViewLocation.Y) <= Volume->m_maxDistFromCamera))
                        continue;
                    Top = Min(Back + TiltTop * Volume->m_DistanceToCamera, Box.Max.Y);
                    Bottom = Min(Back + TiltBottom * Volume->m_DistanceToCamera, Box.Max.Y);
                    bContinue = 1;
                }
                if (Volume->m_clampOutsidePlanes) {
                    if (Top - ScrollY < Box.Min.Y)
                        OffsetY = Top - Box.Min.Y;
                    if (Top - OffsetY > Box.Max.Y)
                        OffsetY = Top - Box.Max.Y;
                } else if (Top - ScrollY < Box.Min.Y || Top - ScrollY > Box.Max.Y) {
                    continue;
                }
                if (fabs(ScrollX) > WIDEN(SizeX))
                    OffsetX = SizeX;

                INT Index = Volume->m_pPrimitive->VertexStream.Vertices.ArrayNum;
                Volume->m_pPrimitive->VertexStream.Vertices.FArray::AddZeroed(
                    sizeof(FRainVertex), 6);
                Vertex.Position.X = WIDEN(Box.Min.X) + (WIDEN(OffsetX) < 0.0 ? -OffsetX : 0.0);
                Vertex.Position.Y = (-OffsetY) + Top;
                Vertex.Position.Z = Box.Max.Z;
                Vertex.U = RandomU;
                Vertex.V = RandomV;
                ItemAt(Volume->m_pPrimitive->VertexStream.Vertices, Index) = Vertex;
                Vertex.Position.X = WIDEN(Box.Max.X) + (WIDEN(OffsetX) > 0.0 ? -OffsetX : 0.0);
                Vertex.U = RandomU + SizeU;
                ItemAt(Volume->m_pPrimitive->VertexStream.Vertices, Index + 1) = Vertex;
                Vertex.Position.X = WIDEN(Box.Min.X)
                    + (WIDEN(OffsetX) > 0.0 ? WIDEN(OffsetX) : 0.0);
                Vertex.Position.Y = Bottom;
                Vertex.Position.Z = Box.Min.Z;
                Vertex.U = RandomU + ScrollV2;
                Vertex.V = RandomV + SizeV;
                ItemAt(Volume->m_pPrimitive->VertexStream.Vertices, Index + 2) = Vertex;
                Vertex.Position.X = WIDEN(Box.Max.X)
                    + (WIDEN(OffsetX) < 0.0 ? WIDEN(OffsetX) : 0.0);
                Vertex.U = RandomU + SizeU + ScrollV2;
                Vertex.V = RandomV + SizeV;
                ItemAt(Volume->m_pPrimitive->VertexStream.Vertices, Index + 3) = Vertex;
                ItemAt(Volume->m_pPrimitive->VertexStream.Vertices, Index + 4) =
                    Volume->m_pPrimitive->VertexStream.Vertices(Index + 2);
                ItemAt(Volume->m_pPrimitive->VertexStream.Vertices, Index + 5) =
                    Volume->m_pPrimitive->VertexStream.Vertices(Index + 1);

                if (WIDEN(OffsetX) != 0.0 && fabs(WIDEN(OffsetX)) < WIDEN(SizeX)) {
                    Index = Volume->m_pPrimitive->VertexStream.Vertices.ArrayNum;
                    Volume->m_pPrimitive->VertexStream.Vertices.FArray::AddZeroed(
                        sizeof(FRainVertex), 3);
                    FLOAT OffsetU = fabs(WIDEN(OffsetX))
                        / Volume->m_weatherProperties.m_RainMatScale;
                    if (WIDEN(OffsetX) < 0.0) {
                        Vertex.Position.X = Box.Min.X;
                        Vertex.Position.Y = (-OffsetY) + Top;
                        Vertex.Position.Z = Box.Max.Z;
                        Vertex.U = RandomU;
                        Vertex.V = RandomV;
                        ItemAt(Volume->m_pPrimitive->VertexStream.Vertices, Index) = Vertex;
                        Vertex.Position.X = (-OffsetX) + Box.Min.X;
                        Vertex.U = OffsetU + RandomU;
                        ItemAt(Volume->m_pPrimitive->VertexStream.Vertices, Index + 1) = Vertex;
                        Vertex.Position.X = Box.Min.X;
                        Vertex.Position.Y = Bottom;
                        Vertex.Position.Z = Box.Min.Z;
                        Vertex.V = RandomV + SizeV;
                        ItemAt(Volume->m_pPrimitive->VertexStream.Vertices, Index + 2) = Vertex;
                    } else {
                        Vertex.Position.X = (-OffsetX) + Box.Max.X;
                        Vertex.Position.Y = (-OffsetY) + Top;
                        Vertex.Position.Z = Box.Max.Z;
                        Vertex.U = OffsetU + RandomU;
                        Vertex.V = RandomV;
                        ItemAt(Volume->m_pPrimitive->VertexStream.Vertices, Index) = Vertex;
                        Vertex.Position.X = Box.Max.X;
                        Vertex.U = RandomU;
                        ItemAt(Volume->m_pPrimitive->VertexStream.Vertices, Index + 1) = Vertex;
                        Vertex.Position.Y = Bottom;
                        Vertex.Position.Z = Box.Min.Z;
                        Vertex.U = OffsetU + RandomU;
                        Vertex.V = RandomV + SizeV;
                        ItemAt(Volume->m_pPrimitive->VertexStream.Vertices, Index + 2) = Vertex;
                    }
                }
            }
            Front += Volume->m_weatherProperties.m_RainThickness;
            Back -= Volume->m_weatherProperties.m_RainThickness;
            RandomIndex += 2;
        } while (bContinue);
    }

    if (Volume->m_pPrimitive->VertexStream.Vertices.ArrayNum) {
        INT FirstVertex = RI->TransformTarget->SetDynamicStream(
            RI, 0, &Volume->m_pPrimitive->VertexStream);
        RI->SetIndexBuffer(0, 0);
        RI->TransformTarget->SetTransform(RI, 0, LocalToWorld);
        RI->DrawPrimitive(0, FirstVertex,
                          Volume->m_pPrimitive->VertexStream.Vertices.ArrayNum / 3, 0,
                          Volume->m_pPrimitive->VertexStream.Vertices.ArrayNum - 1);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_Render(AERainVolume **Volumes, FLevelSceneNode *SceneNode, FRenderInterface *RI)
{
    RenderRainVolume(Volumes[0], SceneNode, RI);
    RenderRainVolume(Volumes[1], SceneNode, RI);
}
