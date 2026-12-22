#ifndef VERSUS_MESH_STRIP_CHECKS_H
#define VERSUS_MESH_STRIP_CHECKS_H

#include "versus_mesh_striper.h"

// FAKEMATCH: the original declares these two methods in MeshStrip itself; versus_mesh_striper.h
// does not have them.
class MeshStripChecks : public MeshStrip {
public:
    bool IsMarked(const MeshFace *Face)
    {
        return Face->StripId >= 0 || (TrialId >= 0 && Face->TrialId == TrialId);
    }

    bool HasNewVertex(MeshFaceList &Faces, MeshFace *Face);
};

#endif
