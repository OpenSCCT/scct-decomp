// soft_body_pass.cpp -- one draw call for the triangles of a soft body
#include "../render/render_interface.h"

// Draws a run of indexed triangles whose vertices start at the first one of the stream. All names are invented.
struct FSoftBodyPass : public FMaterialPass {
    INT FirstIndex;         // 0x1c
    INT NumTriangles;       // 0x20
    INT NumVertices;        // 0x24

    FSoftBodyPass(const void *InConstants, INT InFirst, INT InTriangles, INT InVertices)
        : FMaterialPass(1, InConstants, false, false), FirstIndex(InFirst), NumTriangles(InTriangles),
          NumVertices(InVertices) {}
    virtual void Draw(FRenderInterface *RI)
    {
        RI->DrawIndexedPrimitive(0, FirstIndex, NumTriangles, 0, NumVertices - 1);
    }
};

// Makes a pass in place, which puts the functions of the class into this object.
void MakeSoftBodyPass(FSoftBodyPass *&Pass, const void *Constants, INT First, INT Triangles, INT Vertices)
{
    Pass = new FSoftBodyPass(Constants, First, Triangles, Vertices);
}
