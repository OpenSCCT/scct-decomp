// versus_mesh_face_tree.cpp -- the set of faces the mesh striper has started strips from

#include "versus_mesh_striper.h"

typedef std::set<MeshFace *> MeshFaceSet;

// The object that owns the set defines the tree's shared empty node.
extern template class std::_Tree<MeshFace *, MeshFace *, MeshFaceSet::_Kfn,
                                 std::less<MeshFace *>, std::allocator<MeshFace *> >;

template class std::set<MeshFace *>;

// CountDistinctFaces -- uses each member of the set the way the striper does (invented: the
// driver; MeshStriper::FindAllStrips is the retail user)
int CountDistinctFaces(MeshFace **Faces, int FaceCount) {
    MeshFaceSet First;
    MeshFaceSet Second;
    MeshFaceSet Third;
    MeshFaceSet Fourth;
    for (int i = 0; i < FaceCount; i++) {
        if (First.find(Faces[i]) == First.end())
            First.insert(Faces[i]);
        else if (Second.find(Faces[i]) == Second.end())
            Second.insert(Faces[i]);
        else if (Third.find(Faces[i]) == Third.end())
            Third.insert(Faces[i]);
        else
            Fourth.insert(Faces[i]);
    }
    Second.erase(Second.begin(), Second.end());
    Third.erase(Third.begin(), Third.end());
    return First.size();
}
