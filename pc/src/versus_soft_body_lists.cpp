// versus_soft_body_lists.cpp -- adding particles, links and attached actors to a soft body
#include "versus_build.h"
#include "versus_unreal_object.h"
#include "versus_core_math.h"

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Add(INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
};

template<class T> class TArray : public FArray {
public:
    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    INT AddItem(const T &Item)
    {
        INT Index = FArray::Add(1, sizeof(T));
        (*this)(Index) = Item;
        return Index;
    }
    INT AddUniqueItem(const T &Item);
    void Remove(INT Index, INT Count = 1) { FArray::Remove(Index, Count, sizeof(T)); }
};

// One mass point of the body.
struct FESBParticle {
    DWORD Flags;
    FVector Location;
    FVector OldLocation;
    FVector Force;
    FVector Velocity;
    FVector Accel;
    FLOAT InvMass;
    FLOAT Damping;

    FESBParticle(DWORD InFlags, const FVector &InLocation, FLOAT InInvMass, FLOAT InDamping);
};

// A link between two particles. Two links are the same when they join the same particles.
struct FESBLinkKey {
    INT A, B, C;
};

// An actor hung on the body: the particle it hangs on and the two it lines up with.
struct FESBKeyedEntry {
    class AActor *Actor;
    INT Hook;
    INT TargetX;
    INT TargetZ;
};

class AActor : public UObject {
public:
    BYTE unk_28[0x108 - 0x28];
    AActor *Base;
};

class UESoftBody : public UObject {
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
    // Slots 54 to 57. The names of the first two are guesses.
    virtual void AddParticle(DWORD Flags, const FVector &Location, FLOAT InvMass, FLOAT Damping);
    virtual void AddLink(INT A, INT B, INT C);
    virtual void Attach(AActor *Actor, INT Hook, INT TargetX, INT TargetZ);
    virtual void RemoveAttach(AActor *Actor);

    BYTE unk_28[0x54 - 0x28];
    AActor *Owner;
    BYTE unk_58[0x70 - 0x58];
    TArray<FESBParticle> Particles;
    TArray<FESBLinkKey> Links;
    TArray<FESBKeyedEntry> Attachments;
};

// UESoftBody::AddParticle
void UESoftBody::AddParticle(DWORD Flags, const FVector &Location, FLOAT InvMass, FLOAT Damping)
{
    Particles.AddItem(FESBParticle(Flags, Location, InvMass, Damping));
}

// UESoftBody::AddLink
void UESoftBody::AddLink(INT A, INT B, INT C)
{
    FESBLinkKey Link;
    Link.A = A;
    Link.B = B;
    Link.C = C;
    Links.AddUniqueItem(Link);
}

// UESoftBody::Attach
void UESoftBody::Attach(AActor *Actor, INT Hook, INT TargetX, INT TargetZ)
{
    FESBKeyedEntry Entry;
    Entry.Actor = Actor;
    Entry.Hook = Hook;
    Entry.TargetX = TargetX;
    Entry.TargetZ = TargetZ;
    Attachments.AddUniqueItem(Entry);
    Actor->Base = Owner;
}

// UESoftBody::RemoveAttach
void UESoftBody::RemoveAttach(AActor *Actor)
{
    for (INT i = 0; i < Attachments.Num(); i++) {
        if (Attachments(i).Actor == Actor) {
            Attachments.Remove(i);
            return;
        }
    }
}
