// render_resource_objects.cpp -- how materials and the buffers that scripts can hold are stored, and how an index
// buffer begins
#include "../core/archive.h"
#include "../core/containers.h"
#include "../object/object.h"

extern DWORD GUglyHackFlags;        // 0x1123278c

// VIEW: the storage of UMaterial, to be joined with material.h
class UMaterial : public UObject {
public:
    virtual void Serialize(FArchive &Ar);
};

// VIEW: URenderResource and UIndexBuffer, to be joined with a header of the classes of Engine.RenderResource
class URenderResource : public UObject {
public:
    virtual void Serialize(FArchive &Ar);

    INT Revision;                   // 0x28, unproved
};

class UIndexBuffer : public URenderResource {
public:
    UIndexBuffer() {}
    void *operator new(unsigned int, void *Place) { return Place; }

    TArray<_WORD> Indices;          // 0x2c
};

// UMaterial::Serialize: stores the object unless the whole class is being left out. Vtable slot 10 of UMaterial.
void UMaterial::Serialize(FArchive &Ar)
{
    if (!(GUglyHackFlags & 8))
        UObject::Serialize(Ar);
}

// URenderResource::Serialize: stores the object and its revision. Vtable slot 10 of URenderResource.
void URenderResource::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    Ar.Serialize(&Revision, sizeof(Revision));
}

// UIndexBuffer::InternalConstructor: constructs an index buffer over a copy of its defaults. The class registration
// passes its address. The name is invented.
void ConstructIndexBuffer(void *Place)
{
    new(Place) UIndexBuffer;
}
