// bounds_archive.cpp -- bounding boxes and spheres in a package
#include "core_math.h"
#include "../core/array_count.h"
#include "../core/containers.h"
#include "../core/lazy_archive.h"
#include "../core/memory_allocator.h"
#include "../core/block_array_archive.inl"

inline void *operator new(unsigned int, void *Mem) { return Mem; }

inline FArchive &operator<<(FArchive &Ar, FVector &V)
{
    return Ar << V.X << V.Y << V.Z;
}

FArchive &operator<<(FArchive &Ar, TArray<FSphere> &Array)
{
    return SerializeBlock(Ar, Array);
}

// Packages up to version 61 have no radius.
FArchive &operator<<(FArchive &Ar, FSphere &Sphere)
{
    if (Ar.Ver() <= 61)
        return Ar << Sphere.X << Sphere.Y << Sphere.Z;
    else
        return Ar << Sphere.X << Sphere.Y << Sphere.Z << Sphere.W;
}

// A box without a point is saved as invalid. In memory its lowest X lies one above its highest.
FArchive &operator<<(FArchive &Ar, FBox &Box)
{
    BYTE bIsValid = (Box.Min.X - Box.Max.X != 1.f);
    Ar << Box.Min << Box.Max << bIsValid;
    if (Ar.IsLoading() && !bIsValid) {
        Box.Max.X = 0.f;
        Box.Min.X = 1.f;
    }
    return Ar;
}

// A box as a list makes it: without a point.
struct FEmptyBox : public FBox {
    FEmptyBox()
    {
        Min.X = 1.f;
        Max.X = 0.f;
    }
};

FArchive &operator<<(FArchive &Ar, TArray<FBox> &Array)
{
    Array.CountBytes(Ar);
    if (Ar.IsLoading()) {
        INT Count;
        Ar << AR_INDEX(Count);
        Array.FArray::Empty(sizeof(FBox), Count);
        for (INT i = 0; i < Count; i++)
            Ar << *new (&Array(Array.FArray::Add(1, sizeof(FBox)))) FEmptyBox;
    } else {
        Ar << AR_INDEX(Array.ArrayNum);
        for (INT i = 0; i < Array.ArrayNum; i++)
            Ar << Array(i);
    }
    return Ar;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);

void Driver_BoundsArchive(FArchive &Ar, FBox *Boxes, FSphere *Spheres, TArray<FSphere> *Lists,
                          TArray<FBox> *BoxLists)
{
    Escape(&GMalloc);
    Ar << Boxes[0] << Spheres[0] << Lists[0] << BoxLists[0];
    Ar << Boxes[1] << Spheres[1] << Lists[1] << BoxLists[1];
}
