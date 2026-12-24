// reference_counted.cpp -- the base of the Quazal Net-Z objects that count their users
#include "reference_counted.h"

namespace Quazal {

// ReferenceCounted::ReferenceCounted -- the maker is the first user. The name is invented.
ReferenceCounted::ReferenceCounted() : m_references(1)
{
}

// ReferenceCounted::~ReferenceCounted -- leaves no user. The name is invented.
ReferenceCounted::~ReferenceCounted()
{
    m_references = 0;
}

// ReferenceCounted::AddReference -- counts one more user. The name is invented.
ReferenceCounted *ReferenceCounted::AddReference()
{
    ScopedLock lock(s_lock);
    m_references++;
    return this;
}

// ReferenceCounted::ReleaseReference -- counts one user less and deletes the object after the last. Invented name.
void ReferenceCounted::ReleaseReference()
{
    bool isLast = false;
    {
        ScopedLock lock(s_lock);
        if (m_references == 1) {
            isLast = true;
        } else {
            m_references--;
        }
    }
    if (isLast) {
        delete this;
    }
}

} // namespace Quazal
