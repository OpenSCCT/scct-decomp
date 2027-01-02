// soft_body_unique_items.cpp -- what a soft body keeps only once: particles, links and attached actors
#include "../core/compiled_out_check.h"
#include "soft_body.h"

// VIEW: part of TArray, to be joined with core/containers.h: AddUniqueItem as the soft body has it. It ends in AddItem,
// and an assertion stands in front of it.
template<class T> class TUniqueArray : public TArray<T> {
public:
    INT AddUniqueItem(const T &Item);
};

// TArray::AddUniqueItem: the index of an equal element, or that of the new one behind the last. The name is that of
// core/containers.h.
template<class T> INT TUniqueArray<T>::AddUniqueItem(const T &Item)
{
    check(ArrayNum >= 0);
    for (INT Index = 0; Index < ArrayNum; Index++)
        if ((*this)(Index) == Item)
            return Index;
    return AddItem(Item);
}

template class TUniqueArray<FESBParticle>;
template class TUniqueArray<FESBLink>;
template class TUniqueArray<FSBAttachment>;

// UESoftBody::Attach: hangs an actor on the body, at most once, and makes the actor of the body its base. The name is
// invented.
void UESoftBody::Attach(AActor *Actor, INT Hook, INT TargetX, INT TargetZ)
{
    ((TUniqueArray<FSBAttachment> &)Attachments).AddUniqueItem(FSBAttachment(Actor, Hook, TargetX, TargetZ));
    Actor->Base = Owner;
}
