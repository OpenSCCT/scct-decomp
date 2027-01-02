// ragdoll_list_archives.cpp -- how an archive stores the references of an instance to the objects of the physics library
#include "skeletal_views.h"
#include "../core/array_archive.h"

FArchive &operator<<(FArchive &Ar, hkRigidBody *&Object);                                   // 0x8c110

// Retail calls these in the code of this file.
template<> void TArray<FPoseFrame>::Empty(INT Slack);                                       // 0xe36b0
template<> void TArray<FPoseNumber>::Empty(INT Slack);                                      // 0xe3730
void *operator new(size_t Size, TArray<FPoseFrame> &Array);                                 // 0xdedc0
void *operator new(size_t Size, TArray<FPoseNumber> &Array);                                // 0xdee10

// operator<<: a body with its kind
FArchive &operator<<(FArchive &Ar, FPoseFrame &Frame)
{
    return Ar << Frame.Kind << Frame.Body;
}

// operator<<: a reference to an object
inline FArchive &operator<<(FArchive &Ar, FPoseNumber &Number)
{
    return Ar << Number.Object;
}

// operator<<: lists of bodies and of other objects
template FArchive &operator<<(FArchive &Ar, TArray<FPoseFrame> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FPoseNumber> &Array);
