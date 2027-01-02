// anim_sequence_archive.cpp -- how a package stores the animations of a set
#include "skeletal_views.h"
#include "../core/array_archive.h"

FArchive &operator<<(FArchive &Ar, FMeshAnimNotify &Notify);                                // 0x16bb80
FArchive &operator<<(FArchive &Ar, TArray<FName> &Array);                                   // 0x7bd20
FArchive &operator<<(FArchive &Ar, TArray<FPlacedNumber> &Array);                           // 0xeb070

// Retail calls these in the code of this file.
template<> void TArray<FMeshAnimNotify>::Empty(INT Slack);                                  // 0xe43c0
void *operator new(size_t Size, TArray<FMeshAnimNotify> &Array);                            // 0xda3b0

// operator<<: what happens during an animation
template FArchive &operator<<(FArchive &Ar, TArray<FMeshAnimNotify> &Array);

// operator<<: an animation. Packages before version 90 have a byte of flags, and before version 96 the flags were others.
FArchive &operator<<(FArchive &Ar, FAnimSequence &Sequence)
{
    BYTE Flags = (BYTE)Sequence.Flags;
    if (Ar.GetPackageVer() < 90) {
        Sequence.unk_2d = 0;
        if (Ar.IsLoading()) {
            if (Ar.GetPackageVer() < 63) {
                Ar << Sequence.Name << Sequence.Groups << Sequence.StartFrame << Sequence.NumFrames << Sequence.Notifies
                   << Sequence.Rate << Flags;
                Sequence.Flags = Flags;
            } else {
                Ar << Sequence.Name << Sequence.Groups << Sequence.StartFrame << Sequence.NumFrames << Sequence.Notifies
                   << Sequence.Rate << Flags << Sequence.BlendMode;
                Sequence.Flags = Flags;
            }
        } else {
            if (Ar.GetPackageVer() < 63)
                Ar << Sequence.Name << Sequence.Groups << Sequence.StartFrame << Sequence.NumFrames << Sequence.Notifies
                   << Sequence.Rate << Flags;
            else
                Ar << Sequence.Name << Sequence.Groups << Sequence.StartFrame << Sequence.NumFrames << Sequence.Notifies
                   << Sequence.Rate << Flags << Sequence.BlendMode;
        }
    } else if (Ar.GetPackageVer() < 95) {
        Sequence.unk_2d = 0;
        Ar << Sequence.Name << Sequence.Groups << Sequence.StartFrame << Sequence.NumFrames << Sequence.Notifies
           << Sequence.Rate << Sequence.Flags << Sequence.BlendMode;
    } else
        Ar << Sequence.Name << Sequence.Groups << Sequence.StartFrame << Sequence.NumFrames << Sequence.Notifies
           << Sequence.Rate << Sequence.Flags << Sequence.BlendMode << Sequence.unk_2d;
    if (Ar.GetPackageVer() < 96)
        Sequence.Flags = ((Sequence.Flags >> 1) & 0xf8) | ((Sequence.Flags & 8) << 5) | (Sequence.Flags & 7);
    if (Ar.GetPackageVer() >= 99)
        Ar << Sequence.unk_30 << Sequence.unk_3c;
    return Ar;
}
