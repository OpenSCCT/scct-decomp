#ifndef VERSUS_MESH_STRIPER_CONSTRUCTED_H
#define VERSUS_MESH_STRIPER_CONSTRUCTED_H

#include "versus_mesh_striper.h"

// FAKEMATCH: the original declares this constructor and destructor in MeshStriper itself. They are
// out of line there; versus_mesh_striper.h leaves both to the compiler, which writes them inline.
class ConstructedMeshStriper : public MeshStriper {
public:
    ConstructedMeshStriper();
    ~ConstructedMeshStriper();
};

#endif
