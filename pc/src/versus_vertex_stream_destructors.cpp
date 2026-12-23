// versus_vertex_stream_destructors.cpp -- destructor of a vertex stream class with one array
//
// The destructor runs UObject::ConditionalDestroy before the array and the parent class are
// destroyed.
#include "versus_build.h"
#include "versus_engine_classes.h"
#include "versus_memory_operators.h"

// A vertex stream class that is not identified: its vtable is at 0x10c09840 and it owns one
// array at 0x38. The array is spelled with the TArrayLtcg stand-in of versus_ltcg.h, which
// carries the FAKEMATCH marker: its destructor has a link-time calling convention. The
// element type is not known.
class UVertexStream_c09840 : public UVertexStreamBase {
public:
    virtual ~UVertexStream_c09840();

    TArrayLtcg<UnkType_4> unk_38;
};

// UVertexStream_c09840::~UVertexStream_c09840
UVertexStream_c09840::~UVertexStream_c09840()
{
    ConditionalDestroy();
}
