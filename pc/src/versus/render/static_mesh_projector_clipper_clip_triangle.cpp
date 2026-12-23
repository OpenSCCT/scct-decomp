// static_mesh_projector_clipper_clip_triangle.cpp -- a triangle clipper. A triangle given as three
// vertex indices is clipped (Sutherland-Hodgman) against the six outcode
// planes, then the resulting polygon is fan-triangulated into a 16-bit index
// list. Names are neutral: the owning class is not identified.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../math/core_clip_vertex.h"
#include "../core/containers.h"
#include "../core/array_add_item_grow.h"

// TArray<T>::AddUniqueItem
template<class T> INT TArray<T>::AddUniqueItem(const T &Item)
{
    for (INT Index = 0; Index < ArrayNum; Index++)
        if ((*this)(Index) == Item)
            return Index;
    return AddItem(Item);
}

struct FClipVertexData  // 0x34 bytes
{
    BYTE unk_0[0x34];
};

struct FStaticMeshProjectorClipper
{
    BYTE unk_0[8];
    BYTE *SharedVerts;              // 0x08, negative indices count back from here (0x20-byte entries)
    BYTE unk_c[8];
    TArray<FClipVertexData> Verts;  // 0x14
    TArray<INT> Indices;            // 0x20

    FClipVertex *GetVertex(INT Index)
    {
        if (Index < 0)
            return (FClipVertex *)(SharedVerts - (Index + 1) * 32);
        return (FClipVertex *)&Verts(Index);
    }
    void ClipTriangle(TArray<_WORD> *Out, INT A, INT B, INT C);
};

// makes the intersection vertex on edge Prev-Cur for one plane.
INT __stdcall ClipEdge(FStaticMeshProjectorClipper *This, INT Prev, INT Cur, BYTE Plane);

// FStaticMeshProjectorClipper::ClipTriangle
void FStaticMeshProjectorClipper::ClipTriangle(TArray<_WORD> *Out, INT A, INT B, INT C)
{
    INT Cur = 0;
    FClipVertex *VA = GetVertex(A);
    FClipVertex *VB = GetVertex(B);
    FClipVertex *VC = GetVertex(C);
    if (VA->Outcode & VB->Outcode & VC->Outcode)
        return;

    INT Num[2];
    DWORD Planes[6];
    INT Poly[2][16];
    Poly[0][0] = A;
    Poly[0][1] = B;
    Poly[0][2] = C;
    Num[0] = 3;
    Planes[0] = 1;
    Planes[1] = 2;
    Planes[2] = 4;
    Planes[3] = 8;
    Planes[4] = 16;
    Planes[5] = 32;

    for (INT P = 0; P < 6; P++)
    {
        INT Prev = Poly[Cur][Num[Cur] - 1];
        Cur = 1 - Cur;
        Num[Cur] = 0;
        for (INT i = 0; i < Num[1 - Cur]; i++)
        {
            INT V = Poly[1 - Cur][i];
            FClipVertex *VP = GetVertex(V);
            FClipVertex *PP = GetVertex(Prev);
            if (VP->Outcode & Planes[P])
            {
                if (!(PP->Outcode & Planes[P]))
                    Poly[Cur][Num[Cur]++] = ClipEdge(this, Prev, V, (BYTE)Planes[P]);
            }
            else if (PP->Outcode & Planes[P])
            {
                Poly[Cur][Num[Cur]++] = ClipEdge(this, Prev, V, (BYTE)Planes[P]);
                Poly[Cur][Num[Cur]++] = Poly[1 - Cur][i];
            }
            else
                Poly[Cur][Num[Cur]++] = V;
            Prev = Poly[1 - Cur][i];
        }
        if (Num[Cur] == 0)
            break;
    }

    if (Num[Cur])
    {
        _WORD First = (_WORD)Indices.AddUniqueItem(Poly[Cur][0]);
        _WORD Last = (_WORD)Indices.AddUniqueItem(Poly[Cur][1]);
        for (INT i = 2; i < Num[Cur]; i++)
        {
            Out->AddItem(First);
            Out->AddItem(Last);
            Last = (_WORD)Indices.AddUniqueItem(Poly[Cur][i]);
            Out->AddItem(Last);
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_c82f0(FStaticMeshProjectorClipper *Clipper, TArray<_WORD> *Out, INT A, INT B, INT C)
{
    Escape(&GMalloc);
    Clipper->ClipTriangle(Out, A, B, C);
}
