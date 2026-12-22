// versus_mesh_strip_new_vertex.cpp -- the test that ends a strip of the mesh striper

#include "versus_mesh_strip_checks.h"

// MeshStrip::HasNewVertex: whether Face has a vertex that no face in Faces has.
bool MeshStripChecks::HasNewVertex(MeshFaceList &Faces, MeshFace *Face)
{
    bool bV2 = false;
    bool bV1 = false;
    bool bV0 = false;
    for (unsigned int i = 0; i < Faces.size(); i++) {
        if (!bV0) {
            if (Faces[i]->V0 == Face->V0 || Faces[i]->V1 == Face->V0 || Faces[i]->V2 == Face->V0)
                bV0 = true;
        }
        if (!bV1) {
            if (Faces[i]->V0 == Face->V1 || Faces[i]->V1 == Face->V1 || Faces[i]->V2 == Face->V1)
                bV1 = true;
        }
        if (!bV2) {
            if (Faces[i]->V0 == Face->V2 || Faces[i]->V1 == Face->V2 || Faces[i]->V2 == Face->V2)
                bV2 = true;
        }
        if (bV0 && bV1 && bV2)
            return false;
    }
    return true;
}
