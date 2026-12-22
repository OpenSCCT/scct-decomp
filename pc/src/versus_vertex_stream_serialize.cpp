// versus_vertex_stream_serialize.cpp -- saving and loading a stream of untransformed vertices
//
// The class is not named by the executable: its vtable is at 0x10c09840. The array holds the
// 0x2c-byte vertices that the serializer at 0xa6f50 writes.
#include "versus_build.h"
#include "unreal_object.h"

class FArchive {
public:
    virtual ~FArchive();
    virtual void Serialize(void *V, INT Length);

    INT Ver() const { return ArVer; }
    INT ArVer;
};

inline FArchive &operator<<(FArchive &Ar, INT &I)
{
    Ar.Serialize(&I, 4);
    return Ar;
}

template <class T> class TArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

struct FUntransformedVertex;
FArchive &operator<<(FArchive &Ar, TArray<FUntransformedVertex> &A);

class UVertexStreamBase : public UObject {
public:
    void Serialize(FArchive &Ar);

    INT unk_28;
    INT unk_2c;
    INT unk_30;
    INT unk_34;
};

class UVertexStream_c09840 : public UVertexStreamBase {
public:
    void Serialize(FArchive &Ar);

    TArray<FUntransformedVertex> Vertices;
};

// UVertexStream_c09840::Serialize
void UVertexStream_c09840::Serialize(FArchive &Ar)
{
    UVertexStreamBase::Serialize(Ar);
    Ar << Vertices;
    if (Ar.Ver() >= 73 && Ar.Ver() <= 74)
        Ar << unk_30;
}

// Scaffolding for the link, not part of the unit.
void Escape(void (UVertexStream_c09840::*Method)(FArchive &));
void Driver_VertexStreamSerialize()
{
    Escape(&UVertexStream_c09840::Serialize);
}
