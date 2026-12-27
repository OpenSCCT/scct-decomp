// vertex_stream_slots.cpp -- how the drawing helpers hand out their vertices and indices
//
// The classes are known by their vtables. Member names follow their roles.

#include "../build.h"
#include "../../unreal_types.h"
#include "../lib/mesh_striper/primitive_group.h"
#include "../core/memory_allocator.h"
#include "../math/core_math.h"
#include "../core/containers.h"
#include "../core/array_empty_all.h"
#include "raw_streams.h"

void appMemcpy(void *Dest, const void *Src, INT Count);

inline void *operator new(unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }
inline void operator delete(void *Ptr) { GMalloc->Free(Ptr); }
inline void *operator new[](unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }
inline void operator delete[](void *Ptr) { GMalloc->Free(Ptr); }

#include "vertex_component.h"
#include "line_batcher.h"
#include "../canvas/canvas_util.h"

#pragma pack(push, 4)
#pragma pack(pop)

// 0x111a60: slot 6 of FLineBatcher
INT FLineBatcher::GetComponents(FVertexComponent *Components)
{
    Components[0].Type = 1;
    Components[0].Function = 0;
    Components[1].Type = 4;
    Components[1].Function = 2;
    return 2;
}

// 0x111a90: slot 7 of FLineBatcher
void FLineBatcher::GetStreamData(void *Dest)
{
    appMemcpy(Dest, &Vertices(0), Vertices.Num() * sizeof(FLineVertex));
}

// 0x111ab0: slot 8 of FLineBatcher
void FLineBatcher::GetRawStreamData(void **Dest, INT FirstVertex)
{
    *Dest = &Vertices(FirstVertex);
}

// 0x112690: slot 7 of FCanvasUtil
void FCanvasUtil::GetStreamData(void *Dest)
{
    appMemcpy(Dest, &Vertices(0), Vertices.Num() * sizeof(FCanvasVertex));
}

// 0x1126c0: slot 8 of FCanvasUtil
void FCanvasUtil::GetRawStreamData(void **Dest, INT FirstVertex)
{
    *Dest = &Vertices(FirstVertex);
}

// 0x112740: slot 4 of FRawIndexBuffer: turns the triangle list into one strip
INT FRawIndexBuffer::Stripify()
{
    MeshPrimitiveGroup *Groups = 0;
    unsigned short GroupCount = 0;
    SetMeshListsOnly(false);
    GenerateMeshStrips(&Indices(0), Indices.Num(), &Groups, &GroupCount);
    Indices.Empty();
    Indices.Add(Groups->IndexCount);
    appMemcpy(&Indices(0), Groups->Indices, Indices.Num() * sizeof(_WORD));
    delete[] Groups;
    Revision++;
    return Indices.Num() - 2;
}

// 0x112800: slot 5 of FRawIndexBuffer: orders the triangle list for the vertex cache
void FRawIndexBuffer::CacheOptimize()
{
    MeshPrimitiveGroup *Groups = 0;
    unsigned short GroupCount = 0;
    SetMeshListsOnly(true);
    GenerateMeshStrips(&Indices(0), Indices.Num(), &Groups, &GroupCount);
    Indices.Empty();
    Indices.Add(Groups->IndexCount);
    appMemcpy(&Indices(0), Groups->Indices, Indices.Num() * sizeof(_WORD));
    delete[] Groups;
    Revision++;
}

// 0x1128b0: slot 3 of FRawIndexBuffer
void FRawIndexBuffer::GetContents(void *Dest)
{
    appMemcpy(Dest, &Indices(0), Indices.Num() * sizeof(_WORD));
}

// 0x112950: slot 6 of the color stream
INT FRawColorStream::GetComponents(FVertexComponent *Components)
{
    Components[0].Type = 4;
    Components[0].Function = 2;
    return 1;
}

// 0x112970: slot 7 of the color stream
void FRawColorStream::GetStreamData(void *Dest)
{
    appMemcpy(Dest, &Colors(0), Colors.Num() * sizeof(FColor));
}

// 0x112990: slot 8 of the color stream
void FRawColorStream::GetRawStreamData(void **Dest, INT FirstVertex)
{
    *Dest = &Colors(FirstVertex);
}
