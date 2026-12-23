// actor_transpose.cpp -- a phase name's comparison, two yes-or-no questions about an actor, and
// the transpose of an axis system
#include "../build.h"
#include "../../unreal_types.h"
#include "../math/core_math.h"
#include "../core/containers.h"

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *, const TCHAR *);
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }

// Something that happens once every Prime ticks of a counter.
struct UClass
{
    char unk_0[0x10c];
    DWORD Prime;   // 0x10c
    DWORD PrimeProduct;  // 0x110
};

// The object that knows which one is current.
class UObject
{
public:
    char unk_0[0x24];
    UClass *Class; // 0x24
    UBOOL IsA(UClass *Other);
};

// UObject::IsA
UBOOL UObject::IsA(UClass *Other)
{
    if (Other && Class != Other)
        return Class->PrimeProduct % Other->Prime == 0;
    return 1;
}

// FString::operator!=
UBOOL FString::operator!=(const FString &Other) const
{
    return appStricmp(**this, *Other) != 0;
}

// An actor whose class is not identified.
class AActor
{
public:
    char unk_0[0x100];
    void *StaticMesh;        // 0x100
    char unk_104[0x238 - 0x104];
    void *Brush;        // 0x238
    char unk_23c[0x2f0 - 0x23c];
    DWORD Flags2F0;      // 0x2f0
    DWORD Flags2F4;      // 0x2f4
    UBOOL IsMovingMesh();
    UBOOL HasBrushModel();
};

// AActor::IsMovingMesh
UBOOL AActor::IsMovingMesh()
{
    return (Flags2F0 & 0x1000) && StaticMesh && (Flags2F4 & 0x4000);
}

// AActor::HasBrushModel
UBOOL AActor::HasBrushModel()
{
    return Brush && (Flags2F4 & 0x2000);
}

// The direction V, turned into the axes of Coords.
void TransformVectorByCoords(const FCoords &Coords, const FVector &V, FVector &Out);

// The expansion of FVector::TransformVectorBy. A function of its own here, because the member
// is also called out of line by a unit that this file is linked into.
inline FVector TransformedBy(const FVector &V, const FCoords &Coords)
{
    FVector Result;
    TransformVectorByCoords(Coords, V, Result);
    return Result;
}

// FCoords::Transpose
FCoords FCoords::Transpose() const
{
    return FCoords
    (
        -TransformedBy(Origin, *this),
        FVector(XAxis.X, YAxis.X, ZAxis.X),
        FVector(XAxis.Y, YAxis.Y, ZAxis.Y),
        FVector(XAxis.Z, YAxis.Z, ZAxis.Z)
    );
}

// FCoords::operator*
FCoords FCoords::operator*(const FCoords &Coords) const
{
    return FCoords(*this) *= Coords;
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_AActor_IsMovingMesh(AActor *A) { return A->IsMovingMesh(); }
UBOOL Driver_AActor_HasBrushModel(AActor *A) { return A->HasBrushModel(); }
void Driver_FCoords_Transpose(FCoords *Out, const FCoords *C) { *Out = C->Transpose(); }
void Driver_92d00(FCoords *Out, const FCoords *C, const FCoords *Transform) { *Out = *C * *Transform; }
