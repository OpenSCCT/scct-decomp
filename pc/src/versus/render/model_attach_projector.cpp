// model_attach_projector.cpp -- attaches a projector to one node of the BSP

#include "../core/array_remove_plain.h"
#include "model_attach_projector.h"

// UModel::AttachProjector: makes the node's polygon a surface for the projector to draw on, cut to
// the planes of the projector's frustum when they are given.
void UModel::AttachProjector(INT iNode, FProjectorRenderInfo *RenderInfo, FPlane *FrustumPlanes)
{
    FBspNode &Node = Nodes(iNode);
    FBspSurf &Surf = Surfs(Node.iSurf);

    for (INT i = 0; i < Node.StaticProjectors.Num(); i++) {
        if (!Node.StaticProjectors(i)->RenderInfo->Render(
                RenderInfo->Projector->Level->TimeSeconds)) {
            delete Node.StaticProjectors(i);
            Node.StaticProjectors.Remove(i--);
        }
    }

    FStaticProjectorInfo *Info = new(L"BSP FStaticProjectorInfo") FStaticProjectorInfo;
    FVector Direction(0.f, 0.f, 0.f);
    Direction = RenderInfo->Projector->Rotation.Vector();
    FLOAT InvTraceDistance = 1.0f / RenderInfo->Projector->MaxTraceDistance;

    for (INT i = 0; i < Node.NumVertices; i++) {
        FStaticProjectorPoint &Point = Info->Vertices(Info->Vertices.Add());
        FLOAT NormalAlpha = 1.0f;
        Point.Position = Points(Verts(Node.iVertPool + Node.NumVertices - i - 1).pVertex);
        if (!(RenderInfo->ProjectorFlags & PRF_ProjectOnBackfaces))
            NormalAlpha = Max(Node.Plane | -Direction, 0.0f);
        FLOAT GradientAlpha = 1.0f;
        if (RenderInfo->ProjectorFlags & PRF_Gradient)
            GradientAlpha = Clamp(1.0f - ((Point.Position - RenderInfo->Projector->Location)
                | Direction) * InvTraceDistance, 0.0f, 1.0f);
        Point.Alpha = NormalAlpha * GradientAlpha;
    }

    Info->BaseMaterial = NULL;
    Info->bTwoSided = 0;
    if (RenderInfo->MaterialBlendingOp) {
        Info->BaseMaterial = Surf.Material;
    } else {
        UMaterial *Material = Surf.Material;
        if (Material && Material->IsA(&UTexture::PrivateStaticClass)
            && (((UTexture *)Material)->bMasked || ((UTexture *)Material)->bAlphaTexture)) {
            Info->BaseMaterial = Material;
        } else if (Material && Material->IsA(&UShader::PrivateStaticClass)) {
            if (((UShader *)Material)->Opacity)
                Info->BaseMaterial = Material;
            Info->bTwoSided = ((UShader *)Material)->TwoSided;
        } else if (Material && Material->IsA(&ULitSpecularMaterial::PrivateStaticClass)) {
            Info->bTwoSided = ((ULitSpecularMaterial *)Material)->TwoSided;
        } else if (Material && Material->IsA(&UFinalBlend::PrivateStaticClass)
            && ((UFinalBlend *)Material)->FrameBufferBlending == FB_AlphaBlend) {
            Info->BaseMaterial = Material;
            Info->bTwoSided = ((UFinalBlend *)Material)->TwoSided;
        }
    }

    if (Info->BaseMaterial) {
        FVector Base = Points(Surf.pBase);
        // Declared here and set below: the order of the terms in the first product needs it.
        FVector TextureU(0.f, 0.f, 0.f);
        const FVector &AxisU = Vectors(Surf.vTextureU);
        FLOAT ScaleU = 1.0f / Info->BaseMaterial->MaterialUSize();
        TextureU = FVector(AxisU.X * ScaleU, AxisU.Y * ScaleU, AxisU.Z * ScaleU);
        const FVector &AxisV = Vectors(Surf.vTextureV);
        FLOAT ScaleV = 1.0f / Info->BaseMaterial->MaterialVSize();
        FVector TextureV = AxisV * ScaleV;
        Info->BaseUVs.Add(Info->Vertices.Num());
        for (INT i = 0; i < Info->Vertices.Num(); i++) {
            Info->BaseUVs(i).U = (Info->Vertices(i).Position - Base) | TextureU;
            Info->BaseUVs(i).V = (Info->Vertices(i).Position - Base) | TextureV;
        }
    }

    if (FrustumPlanes) {
        TArray<FLOAT> Distances;
        for (INT PlaneIndex = 0; PlaneIndex < 6; PlaneIndex++) {
            Distances.Empty(Info->Vertices.Num());
            Distances.Add(Info->Vertices.Num());
            for (INT i = 0; i < Info->Vertices.Num(); i++)
                Distances(i) = FrustumPlanes[PlaneIndex].PlaneDot(Info->Vertices(i).Position);

            INT Previous = Info->Vertices.Num() - 1;
            for (INT i = 0; i < Info->Vertices.Num(); i++) {
                FStaticProjectorPoint &Current = Info->Vertices(i);
                FStaticProjectorPoint &Last = Info->Vertices(Previous);
                FLOAT Distance = Distances(i);
                FLOAT LastDistance = Distances(Previous);
                if (LastDistance * Distance < 0.0f) {
                    FLOAT Blend = -LastDistance / (Distance - LastDistance);
                    FVector Position = (Current.Position - Last.Position) * Blend + Last.Position;
                    FLOAT Alpha = (Current.Alpha - Last.Alpha) * Blend + Last.Alpha;
                    Info->Vertices.Insert(i);
                    Info->Vertices(i).Position = Position;
                    Info->Vertices(i).Alpha = Alpha;
                    if (Info->BaseMaterial) {
                        Info->BaseUVs.Insert(i);
                        Info->BaseUVs(i).U +=
                            (Info->BaseUVs(i).U - Info->BaseUVs(Previous).U) * Blend;
                        Info->BaseUVs(i).V +=
                            (Info->BaseUVs(i).V - Info->BaseUVs(Previous).V) * Blend;
                    }
                    Distances.Insert(i);
                    Distances(i) = 0.0f;
                    i++;
                }
                Previous = i;
            }

            INT Vertex = 0;
            for (INT i = 0; i < Distances.Num(); i++) {
                if (Distances(i) < 0.0f)
                    Info->Vertices.Remove(Vertex);
                else
                    Vertex++;
            }
        }
    }

    if (Info->Vertices.Num() > 0) {
        Info->RenderInfo = RenderInfo->AddReference();
        RenderInfo->Projector->XLevel->StaticProjectors.AddUniqueItem(&Node.StaticProjectors);
        Node.StaticProjectors.AddItem(Info);
    } else {
        delete Info;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_AttachProjector(UModel *Model, INT iNode, FProjectorRenderInfo *RenderInfo,
                            FPlane *FrustumPlanes)
{
    Escape(&GMalloc);
    Model->AttachProjector(iNode, RenderInfo, FrustumPlanes);
    (Model + 1)->AttachProjector(iNode + 1, RenderInfo + 1, NULL);
}

// The link reads the functions below as context. Other sources record them.

// FArray::Remove (versus-array-remove)
void FArray::Remove(INT Index, INT Count, INT ElementSize)
{
    if (Count) {
        memmove((BYTE *)Data + Index * ElementSize, (BYTE *)Data + (Index + Count) * ElementSize,
                (ArrayNum - Index - Count) * ElementSize);
        ArrayNum -= Count;
        if ((3 * ArrayNum < 2 * ArrayMax || (ArrayMax - ArrayNum) * ElementSize >= 16384)
            && (ArrayMax - ArrayNum > 64 || ArrayNum == 0)) {
            ArrayMax = ArrayNum;
            if (!ArrayNum) {
                GMalloc->Free(Data);
                Data = 0;
            } else
                Realloc(ElementSize);
        }
    }
}

// Scaffolding for the link: keeps the two calls out of line.
void (FArray::*GLinkRemove)(INT, INT, INT) = &FArray::Remove;
void (FArray::*GLinkEmpty)(INT, INT) = &FArray::Empty;
