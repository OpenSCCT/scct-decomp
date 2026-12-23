// vector_pair.h -- how an archive stores a box and a sphere (Versus)
#ifndef VERSUS_MATH_VECTOR_PAIR_H
#define VERSUS_MATH_VECTOR_PAIR_H

#include "core_math.h"

class FArchive;

// Two vectors; the first component of each has a default, which stands for an empty pair. The name
// is a placeholder after the serializer.
struct FUnnamedPair_860d0 {
    FVector A;
    FVector B;

    FUnnamedPair_860d0()
    {
        A.X = 1.f;
        B.X = 0.f;
    }
};

FArchive &operator<<(FArchive &Ar, FUnnamedPair_860d0 &P);      // 0x860d0

// With a flag that says whether the box is valid.
FArchive &operator<<(FArchive &Ar, FBox &Box);                  // 0x860d0
// The archives up to version 61 lack the radius.
FArchive &operator<<(FArchive &Ar, FSphere &Sphere);            // 0x86060

#endif
