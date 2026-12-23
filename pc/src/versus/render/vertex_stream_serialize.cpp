// vertex_stream_serialize.cpp -- saving and loading a stream of untransformed vertices
//
// The class is not named by the executable: its vtable is at 0x10c09840. The array holds the
// 0x2c-byte vertices that the serializer at 0xa6f50 writes.
#include "../build.h"
#include "../object/object_unmerged.h"
#include "../core/archive.h"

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
void Escape(void *);
void Driver_VertexStreamSerialize()
{
    UVertexStream_c09840 Stream;    // its virtual table refers to Serialize
    Escape(&Stream);
}
