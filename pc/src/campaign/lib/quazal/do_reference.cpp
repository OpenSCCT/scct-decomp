// do_reference.cpp -- counted references to duplicated objects, from DORef.cpp
#include "duplicated_object.h"
#include "job_scheduler.h"
#include "object_directory.h"
#include "timeout.h"

namespace Quazal {

// DuplicatedObject::AddStrongReference -- counts a reference that keeps the object. The name is invented.
void DuplicatedObject::AddStrongReference()
{
    ScopedLock lock(s_referenceLock);
    m_strongReferenceCount++;
}

// DuplicatedObject::RemoveStrongReference -- takes such a reference back. The name is invented.
void DuplicatedObject::RemoveStrongReference()
{
    ScopedLock lock(s_referenceLock);
    m_strongReferenceCount--;
}

// DuplicatedObject::AddReferences -- counts a reference of both kinds. The name is invented.
void DuplicatedObject::AddReferences()
{
    ScopedLock lock(s_referenceLock);
    m_referenceCount++;
    m_strongReferenceCount++;
}

// DORef::Initialize -- makes a strong reference to nothing. The name is invented.
void DORef::Initialize()
{
    m_bStrong = true;
    m_handle = DOHandle(0);
    m_pObject = 0;
}

// DORef::DORef -- makes a strong reference to nothing.
DORef::DORef()
{
    Initialize();
}

// DORef::Detach -- gives the object back. The name is invented.
void DORef::Detach()
{
    if (m_pObject != 0) {
        if (m_bStrong) {
            m_pObject->ReleaseReferences();
        } else {
            m_pObject->ReleaseReference();
        }
        m_pObject = 0;
    }
}

// DORef::Attach -- refers to another object. The name is invented.
void DORef::Attach(DuplicatedObject *object)
{
    Detach();
    if (object != 0) {
        m_pObject = object;
        if (m_bStrong) {
            m_pObject->AddReferences();
        } else {
            m_pObject->AddReference();
        }
    }
}

// DORef::DORef -- refers to an object.
DORef::DORef(DuplicatedObject *object)
{
    Initialize();
    if (object != 0) {
        m_handle = object->GetHandle();
        Attach(object);
    }
}

// DORef::MakeWeak -- no longer keeps the object. The name is invented.
void DORef::MakeWeak()
{
    if (m_bStrong) {
        m_bStrong = false;
        if (m_pObject != 0) {
            m_pObject->RemoveStrongReference();
        }
    }
}

// DORef::MakeStrong -- keeps the object from now on. The name is invented.
void DORef::MakeStrong()
{
    if (!m_bStrong) {
        m_bStrong = true;
        if (m_pObject != 0) {
            m_pObject->AddStrongReference();
        }
    }
}

// DORef::Release -- gives the object back. The name is invented.
void DORef::Release()
{
    Detach();
}

// DORef::~DORef -- gives the object back.
DORef::~DORef()
{
    Detach();
}

// DORef::operator= -- refers to another object.
DORef &DORef::operator=(DuplicatedObject *object)
{
    Detach();
    if (object != 0) {
        m_handle = object->GetHandle();
        Attach(object);
    }
    return *this;
}

// DORef::Resolve -- looks for the object with the number of the reference. The name is invented.
void DORef::Resolve()
{
    DOHandle none;
    ObjectDirectory *directory = ObjectDirectory::GetInstance();
    if (m_handle != none && directory != 0) {
        ScopedLock lock(Scheduler::GetDispatchLock());
        Attach(directory->GetObjects()->Find(m_handle));
    }
}

// DORef::operator= -- refers to the object with a number.
DORef &DORef::operator=(const DOHandle &handle)
{
    Detach();
    m_handle = handle;
    if (m_handle != DOHandle(0)) {
        Resolve();
    }
    return *this;
}

// DORef::operator= -- refers to the object of another reference.
DORef &DORef::operator=(const DORef &other)
{
    Detach();
    m_handle = other.m_handle;
    if (other.m_pObject != 0) {
        Attach(other.m_pObject);
    } else {
        Resolve();
    }
    return *this;
}

// DORef::DORef -- refers to the object with a number.
DORef::DORef(DOHandle handle)
{
    Initialize();
    m_handle = handle;
    Resolve();
}

// DORef::DORef -- refers to the object of another reference.
DORef::DORef(const DORef &other)
{
    Initialize();
    m_handle = other.m_handle;
    if (other.m_pObject != 0) {
        Attach(other.m_pObject);
    } else {
        Resolve();
    }
}

// DORef::Wait -- waits until the object is here and dispatches jobs meanwhile. The text of the limit names it.
bool DORef::Wait(unsigned int milliseconds)
{
    if (milliseconds > 0 && !Scheduler::IsWorkedByOthers()) {
        if (Scheduler::GetInstance()->IsDispatching()) {
            SignalError(0, 0, 0xe000001a, 0);
            return false;
        }
        Timeout timeout(10, milliseconds);
        timeout.FailWhenExceeded();
        bool vResult;
        while ((vResult = Wait(0)) == false) {
            Scheduler::DispatchAll(timeout.GetRemaining());
            if (!timeout.Wait(L"DORef.cpp", 0x112, L"(vResult=Wait(0))==false")) {
                break;
            }
        }
        if (!vResult) {
            SignalError(0, 0, 0xe000000c, 0);
        }
        return vResult;
    }
    Timeout timeout(10, milliseconds);
    timeout.FailWhenExceeded();
    while (!Poll() && timeout.Wait(L"DORef.cpp", 0x116, L"!Poll()")) {
    }
    return m_pObject != 0;
}

} // namespace Quazal
