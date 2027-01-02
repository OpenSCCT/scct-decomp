// bone_recording_start.cpp -- USkeletalMesh: a recorded movement from a file
#include "skeletal_views.h"

// USkeletalMesh::LoadRecording: reads the movement that the mesh plays. The name is invented.
void USkeletalMesh::LoadRecording(FString FileName)
{
    Recording.Load(*FileName);
}
