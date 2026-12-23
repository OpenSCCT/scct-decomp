// versus_projector_actor_methods.cpp -- AProjector overrides that attach and detach the projector
#include "versus_build.h"
#include "versus_unreal_object.h"

// The actor's virtual functions after the object's; only the ones used here are named.
class AActor : public UObject {
public:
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
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void Attach();                                  // slot 78, vtable offset +0x138
    virtual void Detach(UBOOL Force);                       // slot 79, vtable offset +0x13c
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void Destroy();                                 // RVA 0x8fe00

    BYTE unk_28[0x2d8 - 0x28];
    BYTE unk_2d8;
};

class AProjector : public AActor {
public:
    virtual void Destroy();
    void UnkFunc_109a78f0(FLOAT DeltaSeconds);
};

// AProjector::Destroy
void AProjector::Destroy()
{
    Detach(1);
    AActor::Destroy();
}

// AProjector::UnkFunc_109a78f0 -- guess: a per-frame update that applies to one kind of actor
void AProjector::UnkFunc_109a78f0(FLOAT DeltaSeconds)
{
    if (unk_2d8 == 3)
        VirtualSlot81();
}
