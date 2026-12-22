#ifndef VERSUS_MESH_STRIP_CHECKS_H
#define VERSUS_MESH_STRIP_CHECKS_H

#include "versus_mesh_striper.h"

// FAKEMATCH: the original declares this method in MeshStrip itself; versus_mesh_striper.h
// does not have it.
class MeshStripChecks : public MeshStrip {
public:
    bool HasNewVertex(MeshFaceList &Faces, MeshFace *Face);
};

#endif
