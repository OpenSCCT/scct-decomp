// mesh_archives_get_abs_max.cpp -- vector and coordinate system helpers, the end of an owner chain
// and the destructor of a mesh section

#include "../math/global_math.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"

template <class T> inline T Abs(const T A) { return (A >= (T)0) ? A : -A; }
template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

FLOAT FSheerSnap(FLOAT Sheer);

FLOAT FVector::GetAbsMax() const
{
    return Max(Max(Abs(X), Abs(Y)), Abs(Z));
}

FCoords FCoords::operator*(const FVector &Point) const
{
    return FCoords(*this) *= Point;
}

FCoords &FCoords::operator*=(const FScale &Scale)
{
    // Apply sheering.
    FLOAT Sheer = FSheerSnap(Scale.SheerRate);
    FCoords TempCoords = GMath.UnitCoords;
    switch (Scale.SheerAxis) {
    case SHEER_XY: TempCoords.XAxis.Y = Sheer; break;
    case SHEER_XZ: TempCoords.XAxis.Z = Sheer; break;
    case SHEER_YX: TempCoords.YAxis.X = Sheer; break;
    case SHEER_YZ: TempCoords.YAxis.Z = Sheer; break;
    case SHEER_ZX: TempCoords.ZAxis.X = Sheer; break;
    case SHEER_ZY: TempCoords.ZAxis.Y = Sheer; break;
    default: break;
    }
    *this *= TempCoords;

    // Apply scaling.
    XAxis *= Scale.Scale;
    YAxis *= Scale.Scale;
    ZAxis *= Scale.Scale;
    Origin.X /= Scale.Scale.X;
    Origin.Y /= Scale.Scale.Y;
    Origin.Z /= Scale.Scale.Z;

    return *this;
}

FCoords FCoords::operator*(const FScale &Scale) const
{
    return FCoords(*this) *= Scale;
}

// The last owner of a chain of attached actors. The base class has the same function under another
// name, which the program shares with this one, so the call is not a loop.
struct UnnamedBase_86200 {
    UnnamedBase_86200 *GetTopOwner();
};
struct UnnamedClass_86200 {
    BYTE unk_0[0x108];
    UnnamedBase_86200 *Owner;       // +0x108
    BYTE unk_10c[0x2ec - 0x10c];
    DWORD BitsLow : 28;             // +0x2ec
    DWORD bAttachedToOwner : 1;     // +0x2ec bit 28
    UnnamedBase_86200 *GetTopOwner();
};

UnnamedBase_86200 *UnnamedClass_86200::GetTopOwner()
{
    if (bAttachedToOwner && Owner)
        return Owner->GetTopOwner();
    return (UnnamedBase_86200 *)this;
}

// A mesh section holds the vertices of its stream and the indices of its buffer.

struct UnnamedElement_861a0 {
    BYTE unk_0[0x20];
};
struct UnnamedWordArray_861a0 {     // TArray<WORD>-like; destructor lives elsewhere
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
    ~UnnamedWordArray_861a0();
};
struct UnnamedClass_861a0 {
    BYTE unk_0[0x1c];
    TArray<UnnamedElement_861a0> A; // +0x1c
    BYTE unk_28[0x44 - 0x28];
    UnnamedWordArray_861a0 B;       // +0x44
    ~UnnamedClass_861a0();
};

UnnamedClass_861a0::~UnnamedClass_861a0()
{
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_862a0(FCoords *R, const FCoords *C, const FVector *V) { *R = *C * *V; }
void Driver_86360(FCoords *R, const FCoords *C, const FScale *S) { Escape(&GMath); *R = *C * *S; }
void Driver_86410(FCoords *C, const FScale *S) { Escape(&GMath); *C *= *S; }
void Driver_861a0(UnnamedClass_861a0 *P) { P->~UnnamedClass_861a0(); }
FLOAT Driver_86230(const FVector *V) { return V->GetAbsMax(); }
UnnamedBase_86200 *Driver_86200(UnnamedClass_86200 *P) { return P->GetTopOwner(); }
