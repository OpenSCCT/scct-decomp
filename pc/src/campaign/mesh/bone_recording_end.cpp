// bone_recording_end.cpp -- freeing the movement recorded with a mesh
#include "skeletal_views.h"

// FBoneRecording::~FBoneRecording
FBoneRecording::~FBoneRecording()
{
    if (Frames) {
        for (INT i = 0; i < NumFrames; i++)
            GMalloc->Free(Frames[i]);
        GMalloc->Free(Frames);
        Frames = 0;
        NumFrames = 0;
        NumBones = 0;
    }
}
