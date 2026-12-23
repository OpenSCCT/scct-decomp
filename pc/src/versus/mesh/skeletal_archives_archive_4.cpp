// skeletal_archives_archive_4.cpp -- bone scalers and bone controllers of a skeletal mesh instance
// in an archive
// The names of the elements are placeholders.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../core/archive.h"
#include "../math/core_math.h"
#include "../core/containers.h"

class UObject;

FArchive &SerializeIndex(FArchive &Ar, INT &Value);   // 0x1ea40

inline FArchive &operator<<(FArchive &Ar, FVector &V)
{
    return Ar << V.X << V.Y << V.Z;
}

// A coordinate system: four vectors.
FArchive &operator<<(FArchive &Ar, FCoords &F);   // 0xc2d50

struct FElement_c1f20
{
    INT A;
    FName Name;
    INT B;
    FCoords Coords;
    friend FArchive &operator<<(FArchive &Ar, FElement_c1f20 &E)
    {
        return Ar << E.A << E.Name << E.B << E.Coords;
    }
};

// One bone controller: the bone, its turn, its shift, and the weights that fade in and out.
struct FElement_c2040
{
    INT A;
    FName Name;
    FVector V1, V2;
    FLOAT F[9];
};
FArchive &operator<<(FArchive &Ar, FElement_c2040 &E);    // 0xc23e0

template<class T> __declspec(noinline) FArchive &operator<<(FArchive &Ar, TArray<T> &A)
{
    Ar.CountBytes(A.ArrayNum * sizeof(T), A.ArrayMax * sizeof(T));
    if (Ar.ArIsLoading) {
        INT NewNum;
        SerializeIndex(Ar, NewNum);
        A.FArray::Empty(sizeof(T), NewNum);
        for (INT i = 0; i < NewNum; i++)
            Ar << A(A.FArray::Add(1, sizeof(T)));
    } else {
        SerializeIndex(Ar, A.ArrayNum);
        for (INT i = 0; i < A.ArrayNum; i++)
            Ar << A(i);
    }
    return Ar;
}

// ---------------------------------------------------------------------------
// Scaffolding for the link, not part of the unit.
void Escape(void *);
// Stand-ins for the callees, defined so the linker gives them register conventions.
__declspec(noinline) FArchive &SerializeIndex(FArchive &Ar, INT &Value)
{
    if (!Ar.ArIsLoading && !Ar.ArIsSaving) {
        Ar.Serialize(&Value, sizeof(INT));
        return Ar;
    }
    unsigned char B0 = (unsigned char)Value;
    Ar.Serialize(&B0, 1);
    Value = B0;
    return Ar;
}
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FCoords &F)
{
    return Ar << F.Origin << F.XAxis << F.YAxis << F.ZAxis;
}
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FElement_c2040 &E)
{
    return Ar << E.A << E.Name << E.V1 << E.V2 << E.F[0] << E.F[1] << E.F[2]
              << E.F[3] << E.F[4] << E.F[5] << E.F[6] << E.F[7] << E.F[8];
}
struct FDriverOwner
{
    TArray<FElement_c1f20> A;
    TArray<FElement_c2040> B;
    INT X, Y;
};
// Mirrors the retail caller (USkeletalMeshInstance::Serialize at 0xb5660).
void Driver_c1f20(FArchive &Ar, FDriverOwner *O)
{
    Ar << O->A;
    Ar << O->B;
    Ar << O->X;
    Ar << O->Y;
}
