// versus_mgm_child.cpp -- the elements of a Magma area and their timelines

#include "versus_mgm_heap.h"
#include "versus_mgm_elements.h"

// MgmChild::ReduceKeys
void MgmChild::ReduceKeys()
{
    if (Keys.size() == 1 && Keys[0]->Actions.size() == 0 && Keys[0]->Frame == 0) {
        Content->Keyframe->CopyFrom(Keys[0]->Value);
        MgmTimedKey *Key = Keys[0];
        Keys.clear();
        delete Key;
        CurrentKey = -2;
    }
}

// MgmChild::~MgmChild
MgmChild::~MgmChild()
{
    delete Content;
    std::vector<MgmTimedKey *, MagmaAllocator<MgmTimedKey *> >::iterator It;
    for (It = Keys.begin(); It != Keys.end(); ++It)
        delete *It;
    Keys.clear();
}

// MgmChild::AddKey
void MgmChild::AddKey(MgmTimedKey *Key)
{
    if (Keys.size() == 0) {
        Keys.push_back(Key);
        return;
    }
    std::vector<MgmTimedKey *, MagmaAllocator<MgmTimedKey *> >::iterator It = Keys.begin();
    while (It != Keys.end() && (*It)->Frame <= Key->Frame)
        ++It;
    Keys.insert(It, 1, Key);
}

// MgmChild::MgmChild
MgmChild::MgmChild(MgmContent *InContent)
    : Visible(true), Suspended(false), CurrentKey(0), Content(InContent), unk_50(0)
{
}
