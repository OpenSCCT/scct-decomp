// versus_convex_volume_archive.cpp -- the archive of a convex volume
#include "versus_skeletal_archive_types.h"

// One side of the volume: its plane and its corners. Name invented.
struct FConvexVolumeFace {
    FConvexVolumeFace();                                    // RVA 0x10c150
    ~FConvexVolumeFace();                                   // RVA 0x10c140

    FQuat Plane;
    TArray<FVector> Points;
};

template <> FArchive &operator<<(FArchive &Ar, TArray<FVector> &Array);     // RVA 0x86bb0

inline FArchive &operator<<(FArchive &Ar, FQuat &Quat)
{
    return Ar << Quat.X << Quat.Y << Quat.Z << Quat.W;
}

inline FArchive &operator<<(FArchive &Ar, FConvexVolumeFace &Face)
{
    return Ar << Face.Plane << Face.Points;
}

class UConvexVolume : public UPrimitive {
public:
    virtual void Serialize(FArchive &Ar);

    TArray<FConvexVolumeFace> Faces;
    TArray<FQuat> Planes;
    FBox VolumeBox;
};

// UConvexVolume::Serialize
void UConvexVolume::Serialize(FArchive &Ar)
{
    UPrimitive::Serialize(Ar);
    Ar << Faces << Planes << VolumeBox;
}


// The serializer of the array of faces.
#include "versus_element_array_archive.inl"

template FArchive &operator<<(FArchive &Ar, TArray<FConvexVolumeFace> &Array);

// Scaffolding for the link, not part of the unit.
// FAKEMATCH: the original is the constructor at 0x10c150, which clears the three array words
__declspec(noinline) FConvexVolumeFace::FConvexVolumeFace()
{
    Points.Data = 0;
    Points.ArrayNum = 0;
    Points.ArrayMax = 0;
}
void (UConvexVolume::*GDriverSerialize)(FArchive &) = &UConvexVolume::Serialize;
UConvexVolume *Driver_Volume() { return new UConvexVolume; }
