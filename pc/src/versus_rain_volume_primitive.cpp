// versus_rain_volume_primitive.cpp -- a rain volume's box and the primitive that draws it
//
// AERainVolume and UERainPrimitive are the names of the reflected classes. The method and member
// names are invented, except those of the box and the resources that other units share.
#include "versus_object_construction.h"

typedef unsigned __int64 QWORD;

#pragma pack(push, 4)

__declspec(dllimport) extern const FVector GMath_UnitX;
__declspec(dllimport) extern const FVector GMath_Zero;

// An empty box has the unit vector X for its lower corner and zero for its upper one.
struct FBox {
    FVector Min, Max;

    FBox(const FVector &InMin, const FVector &InMax);       // RVA 0x81ad0
};

class FOutputDevice;
extern FOutputDevice *GError;

UObject *StaticAllocateObject(UClass *ObjectClass, UObject *InOuter, FName InName, DWORD SetFlags,
                              UObject *Template, FOutputDevice *Error, UObject *Ptr,
                              UObject *SubobjectRoot);      // RVA 0x1d380

// One corner of a primitive's bounds, copied component by component.
struct FBoundsCorner {
    FLOAT X, Y, Z;

    FBoundsCorner(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
};

// A primitive's bounding sphere: center and radius.
struct FBoundsSphere {
    FLOAT X, Y, Z, W;

    FBoundsSphere() : X(0.f), Y(0.f), Z(0.f), W(0.f) {}
};

class UPrimitive : public UObject {
public:
    UPrimitive() : BoundsMin(GMath_UnitX), BoundsMax(GMath_Zero) {}
    virtual ~UPrimitive();

    FBoundsCorner BoundsMin;
    FBoundsCorner BoundsMax;
    FBoundsSphere BoundsSphere;
};

// The vertices of the rain, 24 bytes each.
class FRainVertexStream {
public:
    FRainVertexStream();
    virtual void VirtualSlot0();

    FArray Vertices;
    QWORD CacheId;
    INT Revision;
};

class FRawIndexBuffer {
public:
    FRawIndexBuffer();
    virtual void VirtualSlot0();

    FArray Indices;
    QWORD CacheId;
    INT Revision;
};

class AERainVolume;

class UERainPrimitive : public UPrimitive {
public:
    UERainPrimitive(AERainVolume *InVolume) : Volume(InVolume) {}
    virtual ~UERainPrimitive();

    static UClass PrivateStaticClass;
    void *operator new(size_t Size, UObject *Outer, FName Name,
                       DWORD SetFlags = 0)
    {
        return StaticAllocateObject(&PrivateStaticClass, Outer, Name, SetFlags, 0, GError, 0, 0);
    }

    AERainVolume *Volume;
    FRainVertexStream VertexStream;
    FRawIndexBuffer IndexBuffer;
    INT unk_8c;
};

class AERainVolume : public UObject {
public:
    UERainPrimitive *GetPrimitive();
    void UpdateRain();

    BYTE unk_28[0x2f8 - 0x28];
    FVector Extent;
    BYTE unk_304[0x324 - 0x304];
    UERainPrimitive *Primitive;
    FBox Bounds;
};

// AERainVolume::GetPrimitive
UERainPrimitive *AERainVolume::GetPrimitive()
{
    if (Primitive)
        return Primitive;
    Primitive = new(this, NAME_None) UERainPrimitive(this);
    return Primitive;
}

// AERainVolume::UpdateRain
void AERainVolume::UpdateRain()
{
    Bounds = FBox(FVector(-Extent.X, -Extent.Y, 0.f), Extent);
    UERainPrimitive *Rain = Primitive;
    FArray &Vertices = Rain->VertexStream.Vertices;
    FArray &Indices = Rain->IndexBuffer.Indices;
    Vertices.ArrayNum = 0;
    Indices.ArrayNum = 0;
    Rain->unk_8c = 0;
}

#pragma pack(pop)

// Scaffolding for the link, not part of the unit.
void Driver_Rain(AERainVolume *First, AERainVolume *Second)
{
    First->UpdateRain();
    Second->UpdateRain();
}
UERainPrimitive *(AERainVolume::*GDriverPrimitive)() = &AERainVolume::GetPrimitive;
