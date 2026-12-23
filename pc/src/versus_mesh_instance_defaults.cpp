// versus_mesh_instance_defaults.cpp -- what a mesh instance answers when a class has nothing better
//
// UMeshInstance and ULodMeshInstance are abstract: the animated meshes override what is here. The
// slot numbers are those of the vtables of UMeshInstance (0x10c0aa70), ULodMeshInstance (0x10c0a950)
// and the meshes that go with them.
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_names.h"

class AActor;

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
    virtual void ProcessEvent();
    virtual void ProcessDelegate();
    virtual void ProcessState();
    virtual void ProcessRemoteFunction();
    virtual void PostLoad();
    virtual void Destroy();
    virtual void Serialize();
    virtual void VirtualSlot11();
    virtual void GotoState();
    virtual void GotoLabel();
    virtual void InitExecution();
    virtual void ShutdownAfterError();
    virtual void PostEditChange();
    virtual void VirtualSlot17();
    virtual void ScriptConsoleExec();
    virtual void Register();
    virtual void LanguageChange();
    virtual void VirtualSlot21();
    virtual INT PointCheck();
    virtual INT LineCheck();
    virtual void GetRenderBoundingBox();
    virtual void GetRenderBoundingSphere();
    virtual void GetCollisionBoundingBox();
    virtual void VirtualSlot27();
    virtual void GetCollisionExtent();
    virtual void VirtualSlot29();
};

class UMesh : public UPrimitive {
public:
    virtual UClass *GetInstanceClass();                                 // slot 30, name invented
};

class UMeshInstance : public UPrimitive {
public:
    virtual INT PointCheck();
    virtual INT LineCheck();
    virtual AActor *GetActor();                                         // slot 30
    virtual void SetActor(AActor *NewActor);
    virtual UMesh *GetMesh();
    virtual void SetMesh(UMesh *NewMesh);
    virtual void SetStatus(INT NewStatus);
    virtual INT GetStatus();                                            // slot 35
    virtual UBOOL UpdateAnimation(FLOAT DeltaSeconds);
    virtual UBOOL PlayAnim(INT Channel, FName Sequence, FLOAT Rate, FLOAT TweenTime, UBOOL bLoop,
                           UBOOL bBackwards, UBOOL bKeepFrame, INT Mirror);
    virtual void VirtualSlot38();
    virtual INT GetAnimCount();
    virtual void *GetAnimIndexed(INT Index);
    virtual void *GetAnimNamed(FName Name);
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual FLOAT AnimGetFrameCount(void *Anim);                        // slot 45
    virtual FLOAT AnimGetRate(void *Anim);
    virtual INT AnimGetNotifyCount(void *Anim);
    virtual FLOAT AnimGetNotifyTime(void *Anim, INT Index);
    virtual const TCHAR *AnimGetNotifyText(void *Anim, INT Index);
};

class ULodMeshInstance : public UMeshInstance {
public:
    static UClass PrivateStaticClass;

    virtual AActor *GetActor();
    virtual void SetActor(AActor *NewActor);
    virtual void SetMesh(UMesh *NewMesh);
    virtual INT GetStatus();

    BYTE unk_4[0x50 - 0x4];
    UMesh *Mesh;                                                        // 0x50
    AActor *Actor;                                                      // 0x54
    INT Status;                                                         // 0x58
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
class ULodMesh : public UMesh {
public:
    virtual UClass *GetInstanceClass();
    virtual void MemFootprint(INT *First, INT *Second, INT unk_3);      // slot 31
};

class UVertMesh : public ULodMesh {
public:
    virtual UClass *GetInstanceClass();
};

class USkeletalMesh : public ULodMesh {
public:
    virtual UClass *GetInstanceClass();
};

// UMeshInstance::PointCheck asks the mesh. The jump leaves the caller's arguments where they are, so
// the code does not show them.
INT UMeshInstance::PointCheck()
{
    return GetMesh()->PointCheck();
}

// UMeshInstance::LineCheck asks the mesh, in the same way.
INT UMeshInstance::LineCheck()
{
    return GetMesh()->LineCheck();
}

// UMeshInstance::PlayAnim
UBOOL UMeshInstance::PlayAnim(INT Channel, FName Sequence, FLOAT Rate, FLOAT TweenTime,
                              UBOOL bLoop, UBOOL bBackwards, UBOOL bKeepFrame, INT Mirror)
{
    return 0;
}

// UMeshInstance::AnimGetFrameCount
FLOAT UMeshInstance::AnimGetFrameCount(void *Anim)
{
    return 0.0f;
}

// UMeshInstance::AnimGetRate
FLOAT UMeshInstance::AnimGetRate(void *Anim)
{
    return 15.0f;
}

// UMeshInstance::AnimGetNotifyTime
FLOAT UMeshInstance::AnimGetNotifyTime(void *Anim, INT Index)
{
    return 0.0f;
}

// UMeshInstance::AnimGetNotifyText
const TCHAR *UMeshInstance::AnimGetNotifyText(void *Anim, INT Index)
{
    return L"";
}

// ULodMeshInstance::GetActor
AActor *ULodMeshInstance::GetActor()
{
    return Actor;
}

// ULodMeshInstance::SetActor
void ULodMeshInstance::SetActor(AActor *NewActor)
{
    Actor = NewActor;
}

// ULodMeshInstance::SetMesh
void ULodMeshInstance::SetMesh(UMesh *NewMesh)
{
    Mesh = NewMesh;
}

// ULodMeshInstance::GetStatus
INT ULodMeshInstance::GetStatus()
{
    return Status;
}

// ULodMesh::GetInstanceClass
UClass *ULodMesh::GetInstanceClass()
{
    return &ULodMeshInstance::PrivateStaticClass;
}

// ULodMesh::MemFootprint
// guess: how much memory the mesh takes, of two kinds. This mesh counts nothing.
void ULodMesh::MemFootprint(INT *First, INT *Second, INT unk_3)
{
    *Second = 0;
    *First = 0;
}

// UVertMesh::GetInstanceClass
UClass *UVertMesh::GetInstanceClass()
{
    return &UVertMeshInstance::PrivateStaticClass;
}

// USkeletalMesh::GetInstanceClass
UClass *USkeletalMesh::GetInstanceClass()
{
    return &USkeletalMeshInstance::PrivateStaticClass;
}
