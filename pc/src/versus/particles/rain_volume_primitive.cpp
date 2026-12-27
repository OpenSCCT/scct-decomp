// rain_volume_primitive.cpp -- a rain volume's box and the primitive that draws it
//
// AERainVolume and UERainPrimitive are the names of the reflected classes. The method and member
// names are invented, except those of the box and the resources that other units share.
#include "../object/object_construction.h"
#include "../core/output_device.h"
#include "../level/primitive.h"
#include "../render/raw_streams.h"
#include "../actor/volume.h"

#pragma pack(push, 4)

class FOutputDevice;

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

// The vertices of the rain, 24 bytes each.
class FRainVertexStream {
public:
    FRainVertexStream();
    virtual void VirtualSlot0();

    FArray Vertices;
    QWORD CacheId;
    INT Revision;
};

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

// AERainVolume::GetPrimitive
UPrimitive *AERainVolume::GetPrimitive()
{
    if (m_pPrimitive)
        return (UPrimitive *)m_pPrimitive;
    m_pPrimitive = (UERainPrimitive *)new(this, NAME_None) UERainPrimitive(this);
    return (UPrimitive *)m_pPrimitive;
}

// AERainVolume::UpdateRain
void AERainVolume::RebuildRainVolume()
{
    m_RainVolume = FBox(FVector(-m_RainSize.X, -m_RainSize.Y, 0.f), m_RainSize);
    UERainPrimitive *Rain = (UERainPrimitive *)m_pPrimitive;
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
    First->RebuildRainVolume();
    Second->RebuildRainVolume();
}
#pragma inline_depth(0)
UPrimitive *Keep_GetPrimitive(AERainVolume *Object)
{
    return Object->AERainVolume::GetPrimitive();
}
#pragma inline_depth()
UPrimitive *(*GDriverPrimitive)(AERainVolume *) = &Keep_GetPrimitive;
