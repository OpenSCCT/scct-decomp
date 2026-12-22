// versus_anim_notify_destroy_effect.cpp -- the animation notify that removes effect actors
#include "versus_anim_notify_effect.h"

// The particle emitter actor. Slot 80 (+0x140) is not identified; the script flag that leads here
// is bExpireParticles.
class AEmitter : public AActor {
public:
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
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();

    static UClass PrivateStaticClass;
};

// UAnimNotify_DestroyEffect::Notify (0xc0a50): removes the actors of the level that this actor
// owns and that carry the tag. An emitter may expire on its own instead.
void UAnimNotify_DestroyEffect::Notify(UMeshInstance *Instance, AActor *Owner)
{
    if (DestroyTag != NAME_None) {
        for (INT i = Owner->XLevel->Actors.Num() - 1; i >= 0; i--) {
            AActor *Actor = Owner->XLevel->Actors(i);
            if (Actor && Actor->Owner == Owner && Actor->Tag == DestroyTag) {
                AEmitter *Emitter = bExpireParticles ? Cast<AEmitter>(Actor) : 0;
                if (Emitter)
                    Emitter->VirtualSlot80();
                else
                    Owner->XLevel->DestroyActor(Actor, 0);
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
typedef void (UAnimNotify_DestroyEffect::*NotifyMethod)(UMeshInstance *, AActor *);
void Driver_DestroyEffect(NotifyMethod *Methods)
{
    Methods[0] = &UAnimNotify_DestroyEffect::Notify;
}
