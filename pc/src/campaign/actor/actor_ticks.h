// actor_ticks.h -- the functions of AActor that one tick calls, with the parameters that actor.h does not have yet
//
// The names are those of Versus.
#ifndef CAMPAIGN_ACTOR_ACTOR_TICKS_H
#define CAMPAIGN_ACTOR_ACTOR_TICKS_H

#include "actor.h"
#include "controllers.h"

#define TEN_SLOTS(Name) \
    virtual void Name##0(); \
    virtual void Name##1(); \
    virtual void Name##2(); \
    virtual void Name##3(); \
    virtual void Name##4(); \
    virtual void Name##5(); \
    virtual void Name##6(); \
    virtual void Name##7(); \
    virtual void Name##8(); \
    virtual void Name##9();

// VIEW: part of AActor, to be joined with actor.h. Its table, with the signatures that the callers prove.
class AActorSlots {
public:
    TEN_SLOTS(VirtualSlot0)
    TEN_SLOTS(VirtualSlot1)
    TEN_SLOTS(VirtualSlot2)
    TEN_SLOTS(VirtualSlot3)
    TEN_SLOTS(VirtualSlot4)
    TEN_SLOTS(VirtualSlot5)
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void UpdateAnimation(FLOAT DeltaTime);      // 69
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void TickAuthoritative(FLOAT DeltaTime);    // 74
    virtual void TickSpecial(FLOAT DeltaTime);          // 75
    virtual UBOOL PlayerControlled();                   // 76
};

// VIEW: part of AController, to be joined with controllers.h. Both are empty here.
class AControllerView : public AController {
public:
    void CheckEnemyVisible();                           // 0x1032d0
    void ShowSelf();                                    // 0x1032e0
};

// VIEW: part of AActor, to be joined with actor.h.
class AActorTicks : public AActor {
public:
    void TickAuthoritative(FLOAT DeltaTime);            // 0x178940, slot 74
};

#endif // CAMPAIGN_ACTOR_ACTOR_TICKS_H
