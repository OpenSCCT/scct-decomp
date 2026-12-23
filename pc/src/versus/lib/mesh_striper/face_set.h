// face_set.h -- the sets of faces the mesh striper searches with
#ifndef VERSUS_LIB_MESH_STRIPER_FACE_SET_H
#define VERSUS_LIB_MESH_STRIPER_FACE_SET_H

#include "striper.h"

typedef std::set<MeshFace *> MeshFaceSet;

// The object that owns the set defines the tree's shared empty node.
extern template class std::_Tree<MeshFace *, MeshFace *, MeshFaceSet::_Kfn,
                                 std::less<MeshFace *>, std::allocator<MeshFace *> >;

#endif
