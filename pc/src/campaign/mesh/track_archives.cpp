// track_archives.cpp -- how a package stores the keys of the animations
#include "analog_views.h"
#include "../core/array_archive.h"

// A turn in four words, as older packages have it: 8 bytes. The name is invented.
struct FWordQuat {
    short X, Y, Z, W;

    FWordQuat() {}
};
FArchive &operator<<(FArchive &Ar, FWordQuat &Quat);                                        // 0xc8250

// Retail calls this in the code of this file.
template<> void TSArray<FWordQuat>::Empty(INT);                                             // 0xd7910

// operator<<: the turns of a bone in an older package. The elements are added one by one.
FArchive &operator<<(FArchive &Ar, TSArray<FWordQuat> &Array)
{
    Ar.CountBytes(Array.ArrayNum * sizeof(FWordQuat), Array.ArrayNum * sizeof(FWordQuat));
    if (Ar.IsLoading()) {
        INT NewNum;
        Ar << *(FCompactIndex *)&NewNum;
        Array.Empty(0);
        for (INT i = 0; i < NewNum; i++)
            Ar << *new(Array) FWordQuat;
    } else {
        Ar << *(FCompactIndex *)&Array.ArrayNum;
        for (INT i = 0; i < Array.ArrayNum; i++)
            Ar << Array(i);
    }
    return Ar;
}

// operator<<: the keys of a bone
FArchive &operator<<(FArchive &Ar, FPackedAnalogTrack &Track)
{
    return Ar << Track.KeyQuats << Track.KeyPositions << Track.KeyTimes;
}
