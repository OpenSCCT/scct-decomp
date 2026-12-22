// versus_static_mesh_batch_streams.cpp -- vertex layout, vertices and indices of a static mesh
// batch (Versus 0x14ac20, 0x14ac80, 0x14b070).
#include "versus_static_mesh_batch_streams.h"

// The component types and functions as the stream declarations store them (invented names).
enum { COMPONENT_Float3 = 1, COMPONENT_Float2 = 2, COMPONENT_Color = 4 };
enum { FUNCTION_Position = 0, FUNCTION_Normal = 1, FUNCTION_Diffuse = 2, FUNCTION_TexCoord0 = 4 };

// FStaticMeshBatchVertexStream::GetComponents
INT FStaticMeshBatchVertexStream::GetComponents(FVertexComponent *Components)
{
    INT NumComponents = 0;
    Components[NumComponents].Type = COMPONENT_Float3;
    Components[NumComponents++].Function = FUNCTION_Position;
    if (HasNormals) {
        Components[NumComponents].Type = COMPONENT_Float3;
        Components[NumComponents++].Function = FUNCTION_Normal;
    }
    Components[NumComponents].Type = COMPONENT_Color;
    Components[NumComponents++].Function = FUNCTION_Diffuse;
    for (INT i = 0; i < NumUVs; i++) {
        Components[NumComponents].Type = COMPONENT_Float2;
        Components[NumComponents++].Function = FUNCTION_TexCoord0 + i;
    }
    return NumComponents;
}

// FStaticMeshBatchVertexStream::GetStreamData
void FStaticMeshBatchVertexStream::GetStreamData(void *Dest)
{
    BYTE *Positions = (BYTE *)Dest;
    BYTE *Normals = HasNormals ? Positions + sizeof(FVector) : Positions;
    BYTE *Colors = Normals + sizeof(FVector);
    BYTE *UVs = Colors + sizeof(FColor);

    for (INT i = 0; i < Batch->Elements.Num(); i++) {
        AActor *Actor = Batch->Elements(i).Actor;
        FDynamicActor *RenderData = Actor->GetActorRenderData();
        UStaticMeshInstance *Instance = 0;
        UStaticMesh *StaticMesh = Actor->StaticMesh;
        FStaticMeshSection &Section = StaticMesh->Sections(Batch->Elements(i).SectionIndex);
        UStaticMeshInstance *MeshInstance = Actor->StaticMeshInstance;
        if (MeshInstance
            && MeshInstance->ColorStream.Colors.Num() == StaticMesh->VertexStream.Vertices.Num()) {
            UBOOL bValid = 1;
            for (INT j = 0; j < MeshInstance->Lights.Num(); j++) {
                if (MeshInstance->Lights(j).VisibilityBits.Num()
                    != (StaticMesh->VertexStream.Vertices.Num() + 7) / 8) {
                    bValid = 0;
                    break;
                }
            }
            if (bValid)
                Instance = MeshInstance;
        }

        INT NumMeshUVs = Min(NumUVs, StaticMesh->UVStreams.Num());
        for (INT v = Section.MinVertexIndex; v <= Section.MaxVertexIndex; v++) {
            FStaticMeshVertex &Vertex = StaticMesh->VertexStream.Vertices(v);
            *(FVector *)Positions = RenderData->LocalToWorld.TransformFVector(Vertex.Position);
            if (HasNormals)
                *(FVector *)Normals = RenderData->LocalToWorld.TransformNormal(Vertex.Normal);
            if (Actor->bUnlit) {
                *(FColor *)Colors = FColor(0, 0, 0, 255);
            } else if (Instance) {
                *(FColor *)Colors = Instance->ColorStream.Colors(v);
                *(FColor *)Colors += RenderData->AmbientColor;
            } else {
                *(FColor *)Colors = RenderData->AmbientColor;
            }
            for (INT j = 0; j < NumMeshUVs; j++) {
                ((FStaticMeshUV *)UVs)[j].U = StaticMesh->UVStreams(j).UVs(v).U;
                ((FStaticMeshUV *)UVs)[j].V = StaticMesh->UVStreams(j).UVs(v).V;
            }
            for (INT k = NumMeshUVs; k < NumUVs; k++) {
                ((FStaticMeshUV *)UVs)[k].U = 0.f;
                ((FStaticMeshUV *)UVs)[k].V = 0.f;
            }
            Positions += Stride;
            Normals += Stride;
            Colors += Stride;
            UVs += Stride;
        }
    }
}

// FStaticMeshBatchIndexBuffer::GetContents
void FStaticMeshBatchIndexBuffer::GetContents(void *Data)
{
    _WORD *Dest = (_WORD *)Data;
    INT BaseVertex = 0;
    for (INT i = 0; i < Batch->Elements.Num(); i++) {
        AActor *Actor = Batch->Elements(i).Actor;
        FDynamicActor *RenderData = Actor->GetActorRenderData();
        FStaticMeshSection &Section = Actor->StaticMesh->Sections(Batch->Elements(i).SectionIndex);
        _WORD *Indices = &Actor->StaticMesh->IndexBuffer.Indices(Section.FirstIndex);
        if (RenderData->Determinant < 0.f) {
            for (INT j = 0; j < Section.NumPrimitives; j++) {
                _WORD Corner[3];
                Corner[0] = *Indices++;
                Corner[1] = *Indices++;
                Corner[2] = *Indices++;
                *Dest++ = BaseVertex - Section.MinVertexIndex + Corner[2];
                *Dest++ = BaseVertex - Section.MinVertexIndex + Corner[1];
                *Dest++ = BaseVertex - Section.MinVertexIndex + Corner[0];
            }
        } else {
            for (INT j = 0; j < Section.NumPrimitives; j++) {
                *Dest++ = *Indices++ - Section.MinVertexIndex + BaseVertex;
                *Dest++ = *Indices++ - Section.MinVertexIndex + BaseVertex;
                *Dest++ = *Indices++ - Section.MinVertexIndex + BaseVertex;
            }
        }
        BaseVertex += Section.MaxVertexIndex - Section.MinVertexIndex + 1;
    }
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void *operator new(unsigned Size, void *Place) { return Place; }
unsigned __int64 FStaticMeshBatchVertexStream::GetCacheId() { return CacheId; }
INT FStaticMeshBatchVertexStream::GetRevision() { return 1; }
INT FStaticMeshBatchVertexStream::GetStride() { return Stride; }
INT FStaticMeshBatchVertexStream::GetSize() { return Size; }
INT FStaticMeshBatchVertexStream::HintDynamic() { return 0; }
INT FStaticMeshBatchVertexStream::UseNPatches() { return 0; }
void FStaticMeshBatchVertexStream::GetRawStreamData(void **Dest, INT FirstVertex) { *Dest = 0; }
unsigned __int64 FStaticMeshBatchIndexBuffer::GetCacheId() { return CacheId; }
INT FStaticMeshBatchIndexBuffer::GetRevision() { return 1; }
INT FStaticMeshBatchIndexBuffer::GetSize() { return Size; }
void Driver_Streams(void *Place)
{
    Escape(new (Place) FStaticMeshBatchVertexStream);
    Escape(new (Place) FStaticMeshBatchIndexBuffer);
}
