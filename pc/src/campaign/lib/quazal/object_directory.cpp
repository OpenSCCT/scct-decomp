// object_directory.cpp -- the duplicated objects that a station knows
#include "call_register.h"
#include "object_directory.h"

namespace Quazal {

// ObjectDirectory::ObjectDirectory -- makes a directory without objects. The name is invented.
ObjectDirectory::ObjectDirectory()
    : m_control(InstanceControl::INDEX_OBJECT_DIRECTORY), m_objects(0), m_masters(0), m_copies(0)
{
    SetLocalStation(DOHandle(0));
    m_control.SetInstance(this);
    m_bStarted = false;
    m_bShutDown = false;
}

// ObjectDirectory::Start -- starts the job that looks for calls without an answer. The name is invented.
void ObjectDirectory::Start()
{
    CallRegister::GetInstance()->StartJob();
}

// ObjectDirectory::Stop -- stops the job that looks for calls without an answer. The name is invented.
void ObjectDirectory::Stop()
{
    CallRegister::GetInstance()->StopJob();
}

// ObjectDirectory::FindContext -- the context of the directory. The name is invented.
unsigned int ObjectDirectory::FindContext()
{
    return InstanceControlRoot::FindContext(&m_control, InstanceControl::INDEX_OBJECT_DIRECTORY);
}

// ObjectDirectory::Add -- notes an object. The name is invented.
bool ObjectDirectory::Add(DuplicatedObject *object)
{
    if (m_objects.Add(object)) {
        if (object->IsADuplicationMaster()) {
            m_masters.Add(object);
        } else {
            m_copies.Add(object);
        }
        return true;
    }
    return false;
}

// ObjectDirectory::Remove -- forgets an object. The name is invented.
void ObjectDirectory::Remove(DuplicatedObject *object)
{
    m_objects.Remove(object->GetHandle());
    m_masters.Remove(object->GetHandle());
    m_copies.Remove(object->GetHandle());
}

// ObjectDirectory::MoveToMasters -- notes that this station decides about the object. The name is invented.
void ObjectDirectory::MoveToMasters(DuplicatedObject *object)
{
    m_masters.Add(object);
    m_copies.Remove(object->GetHandle());
}

// ObjectDirectory::MoveToDuplicas -- notes that another station decides about the object. The name is invented.
void ObjectDirectory::MoveToDuplicas(DuplicatedObject *object)
{
    m_copies.Add(object);
    m_masters.Remove(object->GetHandle());
}

// ObjectDirectory::GetSet -- one half of the objects. The name is invented.
ObjectSet *ObjectDirectory::GetSet(int set)
{
    switch (set) {
    case SET_MASTERS:
        return &m_masters;
    case SET_COPIES:
        return &m_copies;
    default:
        return 0;
    }
}

} // namespace Quazal
