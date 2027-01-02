// morph_target_archives.cpp -- how a package stores the shapes that the face of a mesh can take
#include "skeletal_views.h"
#include "../core/array_archive.h"

// The vertices that one shape moves: 0x18 bytes. All names are invented.
struct FMorphTarget {
    INT                     unk_0;
    INT                     unk_4;
    INT                     unk_8;
    TArray<FNumberedPoint2> Moves;          // 0xc, the number of a vertex and how far it goes
};

// All shapes of a mesh. The name is invented.
struct FMorphTargetSet {
    INT                  unk_0;
    TArray<FMorphTarget> Targets;           // 0x4
};

FArchive &operator<<(FArchive &Ar, TArray<FNumberedPoint2> &Array);                         // 0xe4790
FArchive &operator<<(FArchive &Ar, TArray<FMorphTarget> &Array);                            // 0xfd3d0

// TArray<FMorphTarget>::Empty: retail keeps it as a function of its own.
template void TArray<FMorphTarget>::Empty(INT Slack);

// operator<<: a shape
FArchive &operator<<(FArchive &Ar, FMorphTarget &Target)
{
    return Ar << Target.unk_0 << Target.unk_4 << Target.unk_8 << Target.Moves;
}

// operator<<: the shapes of a mesh
FArchive &operator<<(FArchive &Ar, FMorphTargetSet &Set)
{
    Ar << Set.Targets;
    return Ar;
}
