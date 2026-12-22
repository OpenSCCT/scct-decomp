// versus_esb_class_constructors.cpp -- the constructors of the soft bodies of the SoftBody package
#include "versus_esb_classes.h"

// UESBRope::UESBRope, for the actor that shows the rope
UESBRope::UESBRope(AActor *InOwner) : UESoftBody(InOwner)
{
    HitParticles[0] = INDEX_NONE;
    HitParticles[1] = INDEX_NONE;
    NumIterations = 1;
    NumNormalizeIterations = 8;
}

// UESBChain::UESBChain, for the actor that shows the chain
UESBChain::UESBChain(AActor *InOwner) : UESBRope(InOwner) {}

// UESBPatch::UESBPatch, for the actor that shows the patch
UESBPatch::UESBPatch(AActor *InOwner) : UESoftBody(InOwner)
{
    NumIterations = 3;
    NumNormalizeIterations = 2;
    for (INT i = 0; i < 4; i++)
        HitParticles[i] = INDEX_NONE;
}

// UESBStripDoor::InternalConstructor
void UESBStripDoor::InternalConstructor(void *X) { new ((EInternal *)X) UESBStripDoor; }

// UESBRope::InternalConstructor
void UESBRope::InternalConstructor(void *X) { new ((EInternal *)X) UESBRope; }

// UESBPatch::InternalConstructor
void UESBPatch::InternalConstructor(void *X) { new ((EInternal *)X) UESBPatch; }

// UESBChain::InternalConstructor
void UESBChain::InternalConstructor(void *X) { new ((EInternal *)X) UESBChain; }

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_EsbConstructors(EInternal *Memory, AActor *Owner)
{
    void (*Construct[4])(void *) = {
        &UESBStripDoor::InternalConstructor, &UESBRope::InternalConstructor,
        &UESBPatch::InternalConstructor, &UESBChain::InternalConstructor
    };
    Escape(Construct);
    Escape(new (Memory) UESBRope(Owner));
    Escape(new (Memory + 0x100) UESBRope(Owner + 1));
    Escape(new (Memory + 0x200) UESBChain(Owner));
    Escape(new (Memory + 0x300) UESBChain(Owner + 1));
    Escape(new (Memory + 0x400) UESBPatch(Owner));
    Escape(new (Memory + 0x500) UESBPatch(Owner + 1));
}
