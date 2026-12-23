// versus_small_render_methods.cpp -- forwarding methods of modifiers and mesh instances, and the
// serializer of the vertex stream base class
#include "versus_build.h"
#include "unreal_object.h"

class FArchive {
public:
    virtual ~FArchive();
    virtual void Serialize(void *V, INT Length);

    INT Ver() const { return ArVer; }
    INT ArVer;
};

inline FArchive &operator<<(FArchive &Ar, INT &I)
{
    Ar.Serialize(&I, 4);
    return Ar;
}

// The root's Serialize, which every class calls first (RVA 0x15f50).
class USerializedObject : public UObject {
public:
    void SerializeObject(FArchive &Ar);
};

class UMaterial : public UObject {
public:
    virtual void CheckCircularReferences();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void MaterialUSize();
    virtual void MaterialVSize();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual INT VirtualSlot32();                            // vtable offset +0x80
};

class UModifier : public UMaterial {
public:
    INT UnkFunc_109a92f0();

    BYTE unk_28[0x4c - 0x28];
    UMaterial *Material;
};

struct FBox { FLOAT unk_0[7]; };

class AActor;

class UPrimitive : public UObject {
public:
    virtual void PointCheck();
    virtual void LineCheck();
    virtual void VirtualSlot24();
    virtual void GetRenderBoundingSphere();
    virtual FBox GetRenderBoundingBox(const AActor *Owner); // slot 26, vtable offset +0x68
};

class UMeshInstance : public UObject {
public:
    virtual void PointCheck();
    virtual void LineCheck();
    virtual void VirtualSlot24();
    virtual void GetRenderBoundingSphere();
    virtual void GetCollisionBoundingBox();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual UPrimitive *GetMesh();                          // slot 32, vtable offset +0x80

    FBox GetRenderBoundingBox(const AActor *Owner);
};

class UVertexStreamBase : public USerializedObject {
public:
    void Serialize(FArchive &Ar);

    INT unk_28;
    INT unk_2c;
    INT unk_30;
    INT unk_34;
};

// UMeshInstance::GetRenderBoundingBox
FBox UMeshInstance::GetRenderBoundingBox(const AActor *Owner)
{
    return GetMesh()->GetRenderBoundingBox(Owner);
}

// UVertexStreamBase::Serialize
void UVertexStreamBase::Serialize(FArchive &Ar)
{
    SerializeObject(Ar);
    Ar << unk_28;
    if (Ar.Ver() >= 75)
        Ar << unk_2c << unk_30 << unk_34;
}

// UModifier::UnkFunc_109a92f0 -- asks the material this one modifies
INT UModifier::UnkFunc_109a92f0()
{
    return Material ? Material->VirtualSlot32() : 0;
}
