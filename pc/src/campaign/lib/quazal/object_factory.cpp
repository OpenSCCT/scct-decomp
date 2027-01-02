// object_factory.cpp -- makes and deletes duplicated objects
#include "do_class_list.h"
#include "do_class.h"
#include "object_factory.h"
#include "station_definition.h"

namespace Quazal {

// ObjectFactory::CreateObject -- makes an object that has no number yet. The name is invented.
DuplicatedObject *ObjectFactory::CreateObject(unsigned int classId)
{
    DuplicatedObject *object = DOClassesTable::GetInstance()->Get(classId)->Create();
    object->SetFlag(DuplicatedObject::FLAG_CREATED);
    return object;
}

// ObjectFactory::Delete -- deletes an object through its class. The name is invented.
void ObjectFactory::Delete(DuplicatedObject *object)
{
    object->SetFlag(DuplicatedObject::FLAG_DELETED);
    DOClassesTable::GetInstance()->Get(object->GetClassId())->Delete(object);
}

// ObjectFactory::Create -- makes an object with the number of the request. The name is invented.
DuplicatedObject *ObjectFactory::Create(DORequest request)
{
    DuplicatedObject *object = CreateObject(request.GetHandle().GetClassId());
    object->SetHandle(request.GetHandle());
    object->SetMasterStation(GetStationHandle(1), Generation(2));
    return object;
}

} // namespace Quazal
