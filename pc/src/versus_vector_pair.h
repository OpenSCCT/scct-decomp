// versus_vector_pair.h -- the pair of vectors that the archive saves with a flag (Versus)
#ifndef VERSUS_VECTOR_PAIR_H
#define VERSUS_VECTOR_PAIR_H

#include "versus_core_math.h"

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

// Four numbers; the archives up to version 61 lack the last one. The name is a placeholder.
struct FUnnamedVec4_86060 {
    FLOAT X, Y, Z, W;
};

FArchive &operator<<(FArchive &Ar, FUnnamedVec4_86060 &V);      // 0x86060

#endif
