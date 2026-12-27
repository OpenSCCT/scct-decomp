// d3d_quad_streams.cpp -- the vertices of single quads
#include "d3d_render_device.h"

// UD3DRenderDevice::SetQuadStreams: the next draw call takes the four corners of a quad. The name is invented.
void UD3DRenderDevice::SetQuadStreams()
{
    FD3DStreamSource Source;
    Source.Buffer = QuadVertices;
    Source.Stride = 4;
    SetStreams(&Source, 1, QuadIndices, 0);
}
