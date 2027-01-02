// single_vertex_stream.cpp -- drawing from one stream of vertices
#include "../render/render_interface.h"

// VIEW: part of FRenderInterface, to be joined with render/render_interface.h. The names are invented.
class FSingleStreamInterface : public FRenderInterface {
public:
    void SetVertexStream(FVertexStream *Stream, FIndexBuffer *IndexBuffer, INT BaseVertexIndex);
};

// FRenderInterface::SetVertexStream: the vertices and the order in which the next calls draw them
void FSingleStreamInterface::SetVertexStream(FVertexStream *Stream, FIndexBuffer *IndexBuffer, INT BaseVertexIndex)
{
    FVertexStream *Streams[1] = { Stream };
    SetVertexStreams(Streams, 1, IndexBuffer, BaseVertexIndex);
}
