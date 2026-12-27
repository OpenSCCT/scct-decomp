// vertex_mesh_get_verts.cpp -- the world positions of a vertex mesh's current frame

#include "vertex_mesh_render.h"

#include "../math/asm_transform_point.h"
#include "../core/array_remove.h"
#include "../math/core_math.h"

__forceinline FVector FVector::TransformPointBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformPoint(Coords, *this, Temp);
    return Temp;
}

// UVertMeshInstance::GetMeshVerts
void UVertMeshInstance::GetMeshVerts(AActor *Owner, FVector *Out, INT Stride, INT &Count)
{
    TArray<FVector> Verts;
    UVertMesh *Mesh = (UVertMesh *)GetMesh();
    Verts.AddZeroed(Mesh->VertexCount);
    GetFrame(Owner, 0, &Verts(0), sizeof(FVector), Count, 1);

    FCoords Coords;
    if (unk_74) {
        Coords = GMath.UnitCoords * Owner->Location * Owner->Rotation
            * FScale(Mesh->Scale * Owner->DrawScale3D * Owner->DrawScale, 0, SHEER_None);
    } else {
        Coords = GMath.UnitCoords * (Owner->Location + Owner->PrePivot) * Owner->Rotation
            * Mesh->RotOrigin * FScale(Mesh->Scale * Owner->DrawScale3D * Owner->DrawScale, 0, SHEER_None);
        Coords.Origin += Mesh->Origin;
    }
    FVector *Dest = Out;
    for (INT i = 0; i < Count; i++) {
        *Dest = Verts(i).TransformPointBy(Coords);
        Dest = (FVector *)((BYTE *)Dest + Stride);
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_GetMeshVerts(UVertMeshInstance *Instance, AActor *Owner, FVector *Out, INT Stride,
                         INT &Count)
{
    Escape(&GMalloc);
    Escape(&GMath);
    Instance->UVertMeshInstance::GetMeshVerts(Owner, Out, Stride, Count);
}

// Never a unit of its own. Each body is the one recorded at the address its comment gives.

// The link reads the functions below as context. Other sources record them.

FLOAT UnnamedDeadZone_86560(FLOAT Sheer);

// The assembly blocks at 0x40a30 and 0x40ab0.
void TransformPoint_40a30(const FCoords &Coords, const FVector &Point, FVector &Result);
void TransformVector_40ab0(const FCoords &Coords, const FVector &V, FVector &Result);

inline FVector PointBy(const FVector &V, const FCoords &Coords)
{
    FVector Result;
    TransformPoint_40a30(Coords, V, Result);
    return Result;
}

inline FVector VectorBy(const FVector &V, const FCoords &Coords)
{
    FVector Result;
    TransformVector_40ab0(Coords, V, Result);
    return Result;
}

// FCoords::operator*= (0x40ca0). Its address is taken so that it keeps the member convention.
FCoords &FCoords::operator*=(const FCoords &Coords)
{
    Origin = PointBy(Origin, Coords);
    XAxis = VectorBy(XAxis, Coords);
    YAxis = VectorBy(YAxis, Coords);
    ZAxis = VectorBy(ZAxis, Coords);
    return *this;
}
FCoords &(FCoords::*GLinkCoordsProduct)(const FCoords &) = &FCoords::operator*=;

// FCoords::operator*= (0x40d90)
FCoords &FCoords::operator*=(const FRotator &Rot)
{
    FLOAT S, C;
    GMath.SinCos(Rot.Yaw, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(+C, +S, 0.f), FVector(-S, +C, 0.f), GMath_UnitZ);
    GMath.SinCos(Rot.Pitch, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(+C, 0.f, +S), GMath_UnitY, FVector(-S, 0.f, +C));
    GMath.SinCos(Rot.Roll, &S, &C);
    *this *= FCoords(GMath_Zero, GMath_UnitX, FVector(0.f, +C, -S), FVector(0.f, +S, +C));
    return *this;
}

// FCoords::operator* (0x862a0)
FCoords FCoords::operator*(const FVector &Point) const
{
    return FCoords(*this) *= Point;
}

// FCoords::operator*= (0x86410)
FCoords &FCoords::operator*=(const FScale &Scale)
{
    FLOAT Sheer = UnnamedDeadZone_86560(Scale.SheerRate);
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
    XAxis *= Scale.Scale;
    YAxis *= Scale.Scale;
    ZAxis *= Scale.Scale;
    Origin.X /= Scale.Scale.X;
    Origin.Y /= Scale.Scale.Y;
    Origin.Z /= Scale.Scale.Z;
    return *this;
}

// FCoords::operator* (0x86360)
FCoords FCoords::operator*(const FScale &Scale) const
{
    return FCoords(*this) *= Scale;
}

// FCoords::operator* (0x40f40)
FCoords FCoords::operator*(const FRotator &Rot) const
{
    return FCoords(*this) *= Rot;
}
