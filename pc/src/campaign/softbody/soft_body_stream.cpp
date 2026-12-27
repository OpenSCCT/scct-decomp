// soft_body_stream.cpp -- the vertices with which ropes and soft bodies are drawn
#include "../math/app_math.h"
#include "../core/array_archive.h"
#include "../level/primitive.h"
#include "soft_body_stream.h"

// FSoftBodyVertex: older packages hold the normal and the texture coordinates as floats. The normal is dropped.
FArchive &operator<<(FArchive &Ar, FSoftBodyVertex &Vertex)
{
    if (Ar.GetPackageVer() < 0x3a) {
        FVector Normal;
        FLOAT U, V;
        Ar << Vertex.Position << Normal << U << V;
        Vertex.U = Clamp((INT)(U * 2048.f), -32768, 32767);
        Vertex.V = Clamp((INT)(V * 2048.f), -32768, 32767);
    } else
        Ar << Vertex.Position << Vertex.U << Vertex.V;
    return Ar;
}

// 0x156210
template FArchive &operator<<(FArchive &Ar, TArray<FSoftBodyVertex> &Array);
FArchive &(*GSerializeSoftBodyStream)(FArchive &, FSoftBodyVertexStream &) = operator<<;
