// soft_body_vertex.cpp -- how the vertices of ropes and soft bodies are stored
#include "../core/array_archive.h"
#include "../core/compiled_out_check.h"
#include "../level/primitive.h"

struct FSoftBodyVertex;
template<> FArchive &operator<<(FArchive &Ar, TArray<FSoftBodyVertex> &Array);

#include "soft_body_stream.h"

// A texture coordinate in units of 1/2048, kept inside of a short. The name is invented.
static inline INT PackCoordinate(FLOAT Coordinate)
{
    INT Packed = (INT)(Coordinate * 2048.f);
    return Packed < -32768 ? -32768 : Packed > 32767 ? 32767 : Packed;
}

// operator<< of FSoftBodyVertex: older packages hold the normal and the texture coordinates as floats, and the normal
// is dropped (the element operator of the array at 0x156210; the name of the structure is invented).
FArchive &operator<<(FArchive &Ar, FSoftBodyVertex &Vertex)
{
    if (Ar.GetPackageVer() < 0x3a) {
        FVector Normal;
        FLOAT U, V;
        Ar << Vertex.Position << Normal << U << V;
        Vertex.U = PackCoordinate(U);
        Vertex.V = PackCoordinate(V);
    } else
        Ar << Vertex.Position << Vertex.U << Vertex.V;
    return Ar;
}

// operator<< of TArray<FSoftBodyVertex>: the number of vertices and then the vertices. The body is that of
// core/array_archive.h with assertions, which here decide that the helpers of the loading branch stay calls.
template<> FArchive &operator<<(FArchive &Ar, TArray<FSoftBodyVertex> &Array)
{
    check(Array.ArrayNum >= 0);
    check(Array.ArrayMax >= Array.ArrayNum);
    check(Array.ArrayMax >= 0);
    Array.CountBytes(Ar);
    if (Ar.IsLoading()) {
        INT NewNum;
        check(!Ar.IsSaving());
        Ar << *(FCompactIndex *)&NewNum;
        Array.Empty(NewNum);
        for (INT i = 0; i < NewNum; i++)
            Ar << *new (Array) FSoftBodyVertex;
    } else {
        Ar << *(FCompactIndex *)&Array.ArrayNum;
        for (INT i = 0; i < Array.ArrayNum; i++)
            Ar << Array(i);
    }
    return Ar;
}

// Makes streams in place. Only here the constructor of the stream stands on its own.
void MakeSoftBodyStreams(FSoftBodyVertexStream *&Streams, INT Count)
{
    Streams = ::new FSoftBodyVertexStream[Count];
}
