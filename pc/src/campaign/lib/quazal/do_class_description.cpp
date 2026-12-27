// do_class_description.cpp -- what all classes of duplicated objects have in common, from DOClass.cpp
#include "do_class_list.h"
#include "id_generator.h"

namespace Quazal {

// DOClass::unk_10d9f030 -- asks a class for a number.
int DOClass::unk_10d9f030(unsigned int classId)
{
    DOClass *description = DOClassesTable::GetInstance()->Get(classId);
    if (description != 0) {
        return description->unk_slot_1();
    }
    return 2;
}

// DOClass::Register -- adds the entries for the data sets. The name is invented.
void DOClass::Register()
{
    AddDataSets(0);
}

// DOClass::unk_slot_8 -- the class has none.
int DOClass::unk_slot_8(int, int)
{
    return 0;
}

// DOClass::unk_slot_9 -- does nothing.
void DOClass::unk_slot_9(int, int, int)
{
}

// DOClass::RemoveDataSets -- takes the entries for the data sets away. The name is invented.
void DOClass::RemoveDataSets()
{
    AddDataSets(1);
}

// DOClass::AddDataSets -- the class has none. The name is invented.
void DOClass::AddDataSets(int)
{
}

// DOClass::unk_slot_22 -- does nothing.
void DOClass::unk_slot_22(int, int, int)
{
}

// DOClass::Find -- the description of a class, or 0. The name is invented.
DOClass *DOClass::Find(unsigned int classId)
{
    return DOClassesTable::GetInstance()->Get(classId);
}

// DOClass::GetNewHandle -- the number for a new object. The name is invented.
DOHandle DOClass::GetNewHandle()
{
    return IDGenerator::GetHandleFor(m_id);
}

// DOClass::CreateIDGenerator -- makes the object that hands out the numbers of the class. The name is invented.
bool DOClass::CreateIDGenerator()
{
    IDGenerator *generator = (IDGenerator *)IDGeneratorData::Create(DOHandle(m_id));
    if (generator == 0) {
        return false;
    }
    if (!generator->Publish(0xffffffff)) {
        return false;
    }
    unsigned int first = m_nextInstance;
    if (first == NO_INSTANCE) {
        first = 1;
    }
    generator->SetRange(first, LAST_INSTANCE);
    ((DuplicatedObject *)generator)->Update();
    return true;
}

// DOClass::GetNewInstance -- the number of a new object within the class. The name is invented.
bool DOClass::GetNewInstance(unsigned int *instance, unsigned int milliseconds)
{
    if (m_nextInstance != NO_INSTANCE) {
        IDGeneratorRef generator(IDGenerator::GetHandleFor(m_id));
        if (!generator.IsValid()) {
            *instance = m_nextInstance;
            m_nextInstance++;
            return true;
        }
        m_nextInstance = NO_INSTANCE;
    }
    IDGeneratorRef generator(IDGenerator::GetHandleFor(m_id));
    if (!generator.GetObject()->GetID(instance, milliseconds)) {
        return false;
    }
    return true;
}

// DOClass::ReserveInstances -- lets the generator start at a number. The name is invented.
bool DOClass::ReserveInstances(unsigned int first)
{
    IDGeneratorRef generator(IDGenerator::GetHandleFor(m_id));
    if (!generator.IsValid()) {
        return false;
    }
    generator.GetObject()->SetRange(first, LAST_INSTANCE);
    return true;
}

// DOClass::AddDataSet -- makes the entry for a data set unless there is one. The name is invented.
void DOClass::AddDataSet(unsigned char id)
{
    if (m_dataSets.find(id) == m_dataSets.end()) {
        m_dataSets[id] = new (L"DOClass.cpp", 0xab) DataSetEntry;
    }
}

// DOClass::~DOClass -- deletes the entries.
DOClass::~DOClass()
{
    while (m_dataSets.size() != 0) {
        delete (*m_dataSets.begin()).second;
        m_dataSets.erase(m_dataSets.begin());
    }
}

// DOClass::HasId -- a class without a number. The name is invented.
bool DOClass::HasId(unsigned int)
{
    return false;
}

// DOClass::DOClass -- notes the class in the table.
DOClass::DOClass(unsigned int id)
{
    m_id = id;
    DOClassesTable::GetInstance()->Set(m_id, this);
    m_nextInstance = 1;
}

} // namespace Quazal
