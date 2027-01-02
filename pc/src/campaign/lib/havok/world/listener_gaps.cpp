// listener_gaps.cpp -- closes the places in a list of listeners that became free
//
// Retail has the function twice, once next to the lists of a body and once next to those of the world. The names are
// invented.
#include "../hk_array.h"

// Takes the empty places out of a list.
static void removeEmptyPlaces(hkArray<void*>& places)
{
    for (int i = places.getSize() - 1; i >= 0; --i) {
        if (places[i] == 0) {
            places.removeAtInOrder(i);
        }
    }
}

// FAKEMATCH: the functions that tell the listeners use it; they are in entity_listeners.cpp and world_listeners.cpp.
void hkCloseListenerGaps(hkArray<void*>& places)
{
    removeEmptyPlaces(places);
}
