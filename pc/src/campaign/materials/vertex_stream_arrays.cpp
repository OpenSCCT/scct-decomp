// vertex_stream_arrays.cpp -- how an archive stores the elements of the vertex streams that scripts can hold
#include "../core/array_archive.h"
#include "../math/core_math.h"

FArchive &operator<<(FArchive &Ar, FColor &Color);                      // 0x697e0

// VIEW: the elements of the streams of Engine.VertexBuffer, Engine.VertexStreamUV and Engine.VertexStreamPosNormTex,
// to be joined with the header of these classes. The names are invented.
struct FVertexBufferElement {
    FVector Position;
    FVector Normal;
    FLOAT   unk_18[5];

    friend FArchive &operator<<(FArchive &Ar, FVertexBufferElement &Element);           // 0x694e0
};

struct FVertexTexCoord {
    FLOAT U;
    FLOAT V;

    friend FArchive &operator<<(FArchive &Ar, FVertexTexCoord &Coord)
    {
        Ar.ByteOrderSerialize(&Coord.U, sizeof(Coord.U));
        Ar.ByteOrderSerialize(&Coord.V, sizeof(Coord.V));
        return Ar;
    }
};

struct FVertexPosNormTex {
    FVector Position;
    FVector Normal;
    FLOAT   unk_18[4];

    friend FArchive &operator<<(FArchive &Ar, FVertexPosNormTex &Element);              // 0x69c80
};

// These four arrays have the function that makes a new element in line, unlike the arrays of the level.
#define INLINE_NEW_ELEMENT(Type)                                \
    inline void *operator new(unsigned int, TArray<Type> &Array) \
    {                                                           \
        return &Array(Array.Add());                             \
    }

INLINE_NEW_ELEMENT(FVertexBufferElement)
INLINE_NEW_ELEMENT(FColor)
INLINE_NEW_ELEMENT(FVertexTexCoord)
INLINE_NEW_ELEMENT(FVertexPosNormTex)

template FArchive &operator<<(FArchive &Ar, TArray<FVertexBufferElement> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FColor> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FVertexTexCoord> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FVertexPosNormTex> &Array);
