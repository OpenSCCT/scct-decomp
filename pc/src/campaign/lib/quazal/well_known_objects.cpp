// well_known_objects.cpp -- the objects whose numbers every station knows
#include "duplicated_object.h"
#include "well_known_handle.h"

namespace Quazal {

// WellKnownHandle::SetClass -- gives the object its number and adds it to the list. The name is invented.
void WellKnownHandle::SetClass(unsigned int classId)
{
    m_pNext = s_pFirst;
    s_pFirst = this;
    m_bSet = true;
    DOHandle::SetClass(classId);
    SetInstance(InstanceNumber(s_nextInstance++));
}

// WellKnownHandle::Reset -- forgets all numbers. The name is invented.
void WellKnownHandle::Reset()
{
    for (WellKnownHandle *handle = s_pFirst; handle != 0; handle = handle->m_pNext) {
        handle->m_bSet = false;
        handle->unk_05 = false;
    }
    s_pFirst = 0;
    s_nextInstance = 1;
}

// WellKnownHandle::IsAnyPresent -- whether one of the objects exists here. The name is invented.
bool WellKnownHandle::IsAnyPresent()
{
    WellKnownHandle *handle = s_pFirst;
    while (handle != 0) {
        DORef object(*handle);
        if (object.Get() != 0) {
            return true;
        }
        handle = handle->m_pNext;
    }
    return false;
}

// WellKnownHandle::AreAllPresent -- whether all of the objects exist here. The name is invented.
bool WellKnownHandle::AreAllPresent()
{
    bool present = true;
    WellKnownHandle *handle = s_pFirst;
    while (handle != 0 && present) {
        DORef object(*handle);
        if (object.Get() == 0) {
            present = false;
        }
        handle = handle->m_pNext;
    }
    return present;
}

// WellKnownHandle::Contains -- whether the number is one of them. The name is invented.
bool WellKnownHandle::Contains(DOHandle object)
{
    bool found = false;
    for (WellKnownHandle *handle = s_pFirst; handle != 0 && !found; handle = handle->m_pNext) {
        if (*handle == object) {
            found = true;
        }
    }
    return found;
}

// WellKnownHandle::Trace -- looks at every object. What it did with them is gone. The name is invented.
void WellKnownHandle::Trace()
{
    WellKnownHandle *handle = s_pFirst;
    while (handle != 0) {
        DORef object(*handle);
        handle = handle->m_pNext;
    }
}

} // namespace Quazal
