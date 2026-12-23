// vertex_stream_archives.cpp -- destructors of the vertex stream classes with one array
//
// Each destructor runs UObject::ConditionalDestroy before the array and the parent class are
// destroyed. The class names are those of the deleting destructors that call them. The array sizes
// are those of the FArray::Remove call in each array destructor; the member name is invented.
#include "../core/member_array_types.h"
#include "../core/untransformed_vertex.h"

#include "../core/pos_norm_tex_vertex.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"
struct FCoordinatePair { FLOAT U, V; };

// Engine.VertexStreamBase. It lists its size, not its members.
class UVertexStreamBase : public UObject {
public:
    virtual ~UVertexStreamBase();
    BYTE unk_28[0x38 - 0x28];
};

class UVertexBuffer : public UVertexStreamBase {
public:
    virtual ~UVertexBuffer();
    TArray<FUntransformedVertex> Vertices;
};

class UVertexStreamPosNormTex : public UVertexStreamBase {
public:
    virtual ~UVertexStreamPosNormTex();
    TArray<FPosNormTexVertex> Vertices;
};

class UVertexStreamUV : public UVertexStreamBase {
public:
    virtual ~UVertexStreamUV();
    TArray<FCoordinatePair> Vertices;
};

// UVertexBuffer::~UVertexBuffer
UVertexBuffer::~UVertexBuffer()
{
    ConditionalDestroy();
}

// UVertexStreamPosNormTex::~UVertexStreamPosNormTex
UVertexStreamPosNormTex::~UVertexStreamPosNormTex()
{
    ConditionalDestroy();
}

// UVertexStreamUV::~UVertexStreamUV
UVertexStreamUV::~UVertexStreamUV()
{
    ConditionalDestroy();
}
