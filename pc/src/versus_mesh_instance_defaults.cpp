// versus_mesh_instance_defaults.cpp -- what a mesh instance answers when a class has nothing better
//
// Slots are counted in the vtables of UMeshInstance (0x10c0aa70), ULodMeshInstance (0x10c0a950)
// and the meshes that go with them. Methods named after an address are not identified.
#include "versus_build.h"
#include "unreal_types.h"

class UClass {
public:
    BYTE unk_0[0x1cc];
};

// What a mesh instance asks its mesh for.
class UPrimitive {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual INT VirtualSlot22();
    virtual INT VirtualSlot23();
};

class UMeshInstance {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual UPrimitive *GetMesh();                                      // slot 32

    INT UnkFunc_109a3810();
    INT UnkFunc_109a3820();
    INT UnkFunc_109a3870(INT, INT, INT, INT, INT, INT, INT, INT);
    FLOAT UnkFunc_109a3880(INT);
    FLOAT UnkFunc_109a3890(INT);
    FLOAT UnkFunc_109a38a0(INT, INT);
    const TCHAR *UnkFunc_109a38b0(INT, INT);
};

class ULodMeshInstance : public UMeshInstance {
public:
    static UClass PrivateStaticClass;

    void UnkFunc_109a39d0(INT Value);

    BYTE unk_4[0x50 - 0x4];
    INT unk_50;
};

class UVertMeshInstance {
public:
    static UClass PrivateStaticClass;
};

class USkeletalMeshInstance {
public:
    static UClass PrivateStaticClass;
};

// The meshes. Each names the class of its instances.
class ULodMesh {
public:
    UClass *UnkFunc_109a3f20();
};

class UVertMesh {
public:
    UClass *UnkFunc_109a4160();
};

class USkeletalMesh {
public:
    UClass *UnkFunc_109a58c0();
};

// UMeshInstance::UnkFunc_109a3810 (slot 22) asks the mesh, where it is slot 22 too.
INT UMeshInstance::UnkFunc_109a3810()
{
    return GetMesh()->VirtualSlot22();
}

// UMeshInstance::UnkFunc_109a3820 (slot 23) asks the mesh, where it is slot 23 too.
INT UMeshInstance::UnkFunc_109a3820()
{
    return GetMesh()->VirtualSlot23();
}

// UMeshInstance::UnkFunc_109a3870 (slot 37)
INT UMeshInstance::UnkFunc_109a3870(INT, INT, INT, INT, INT, INT, INT, INT)
{
    return 0;
}

// UMeshInstance::UnkFunc_109a3880 (slots 45, 60 and 61)
FLOAT UMeshInstance::UnkFunc_109a3880(INT)
{
    return 0.0f;
}

// UMeshInstance::UnkFunc_109a3890 (slot 46)
FLOAT UMeshInstance::UnkFunc_109a3890(INT)
{
    return 15.0f;
}

// UMeshInstance::UnkFunc_109a38a0 (slot 48)
FLOAT UMeshInstance::UnkFunc_109a38a0(INT, INT)
{
    return 0.0f;
}

// UMeshInstance::UnkFunc_109a38b0 (slot 49)
const TCHAR *UMeshInstance::UnkFunc_109a38b0(INT, INT)
{
    return L"";
}

// ULodMeshInstance::UnkFunc_109a39d0 (slot 33)
void ULodMeshInstance::UnkFunc_109a39d0(INT Value)
{
    unk_50 = Value;
}

// ULodMesh::UnkFunc_109a3f20 (slot 30)
UClass *ULodMesh::UnkFunc_109a3f20()
{
    return &ULodMeshInstance::PrivateStaticClass;
}

// UVertMesh::UnkFunc_109a4160 (slot 30)
UClass *UVertMesh::UnkFunc_109a4160()
{
    return &UVertMeshInstance::PrivateStaticClass;
}

// USkeletalMesh::UnkFunc_109a58c0 (slot 30)
UClass *USkeletalMesh::UnkFunc_109a58c0()
{
    return &USkeletalMeshInstance::PrivateStaticClass;
}
