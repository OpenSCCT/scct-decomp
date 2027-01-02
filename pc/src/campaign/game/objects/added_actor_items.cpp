// added_actor_items.cpp -- adds an entry to a list of actors
// The copies belong to AEDoorOpener and to AEGameplayObjectLight, by their place in the program.

#include "door_opener.h"

// VIEW: part of TArray, to be joined with core/containers.h: an AddItem that clears the new entry first. The name is
// that of menus/friend_lists.cpp.
template<class T> struct TZeroedArray : TArray<T> {
    INT AddItem(const T &Item)
    {
        INT Index = AddZeroed();
        (*this)(Index) = Item;
        return Index;
    }
};

// TZeroedArray<AActor *>::AddItem (0x2f1a00) -- adds one actor and returns his place.
template INT TZeroedArray<AActor *>::AddItem(AActor *const &Item);

// TZeroedArray<AEBaseDoor *>::AddItem (0x2f3ff0) -- adds one door and returns its place.
template INT TZeroedArray<AEBaseDoor *>::AddItem(AEBaseDoor *const &Item);
