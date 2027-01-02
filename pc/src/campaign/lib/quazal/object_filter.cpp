// object_filter.cpp -- chooses among the duplicated objects
#include "object_filter.h"

#include "do_class.h"
#include "do_class_list.h"

namespace Quazal {

// ClassFilter::Accepts -- whether the object is of the class. The name is invented.
unsigned char ClassFilter::Accepts(DuplicatedObject *object)
{
    return object->GetClassId() == m_class;
}

// ClassFilter::GetLowest -- the lowest number of the class. The name is invented.
DOHandle ClassFilter::GetLowest()
{
    DOHandle handle(0);
    handle.SetClass(m_class);
    handle.SetInstance(0);
    return handle;
}

// ClassFilter::GetHighest -- the highest number of the class. The name is invented.
DOHandle ClassFilter::GetHighest()
{
    DOHandle handle(0);
    handle.SetClass(m_class + 1);
    handle.SetInstance(0);
    return DOHandle(handle.GetValue() - 1);
}

// KindFilter::KindFilter -- accepts a class and the classes below it.
KindFilter::KindFilter(unsigned int classId) : m_kind(classId)
{
    m_lastClass = 0;
}

// KindFilter::Accepts -- whether the object is of the class. The name is invented.
unsigned char KindFilter::Accepts(DuplicatedObject *object)
{
    unsigned int classId = object->GetClassId();
    if (classId == m_lastClass) {
        return m_bLastAnswer;
    }
    m_lastClass = classId;
    m_bLastAnswer = object->IsA(m_kind);
    return m_bLastAnswer;
}

// KindFilter::AcceptsHandle -- whether the object with this number is of the class. The name is invented.
bool KindFilter::AcceptsHandle(DOHandle handle)
{
    unsigned int classId = handle.GetClassId();
    if (classId == m_lastClass) {
        return m_bLastAnswer;
    }
    m_lastClass = classId;
    m_bLastAnswer = handle.IsOfKind(m_kind);
    return m_bLastAnswer;
}

// KindFilter::GetLowest -- the lowest number of all the classes. The name is invented.
DOHandle KindFilter::GetLowest()
{
    unsigned int lowest = 0xffffffff;
    for (unsigned int i = 0; i < DOClassesTable::GetInstance()->GetSize(); i++) {
        DOClass *entry = DOClassesTable::GetInstance()->GetAt(i);
        if (entry != 0 && entry->IsA(m_kind)) {
            DOHandle handle(0);
            handle.SetClass(entry->GetId());
            handle.SetInstance(0);
            if (handle.GetValue() < lowest) {
                lowest = handle.GetValue();
            }
        }
    }
    return DOHandle(lowest);
}

// KindFilter::GetHighest -- the highest number of all the classes. The name is invented.
DOHandle KindFilter::GetHighest()
{
    unsigned int highest = 0;
    for (unsigned int i = 0; i < DOClassesTable::GetInstance()->GetSize(); i++) {
        DOClass *entry = DOClassesTable::GetInstance()->GetAt(i);
        if (entry != 0 && entry->IsA(m_kind)) {
            DOHandle handle(0);
            handle.SetClass(entry->GetId() + 1);
            handle.SetInstance(0);
            if (handle.GetValue() - 1 > highest) {
                highest = handle.GetValue() - 1;
            }
        }
    }
    return DOHandle(highest);
}

// ConstantFilter::GetLowest -- an empty range if nothing is accepted. The name is invented.
DOHandle ConstantFilter::GetLowest()
{
    if (m_bAnswer == true) {
        return DOHandle(0);
    }
    return DOHandle(0xffffffff);
}

// ConstantFilter::GetHighest -- an empty range if nothing is accepted. The name is invented.
DOHandle ConstantFilter::GetHighest()
{
    if (m_bAnswer == true) {
        return DOHandle(0xffffffff);
    }
    return DOHandle(0);
}

// OrFilter::OrFilter -- takes over two filters.
OrFilter::OrFilter(ObjectFilter *first, ObjectFilter *second) : m_pFirst(first), m_pSecond(second)
{
}

// OrFilter::~OrFilter -- deletes the two filters.
OrFilter::~OrFilter()
{
    if (m_pFirst != 0) {
        delete m_pFirst;
        m_pFirst = 0;
    }
    if (m_pSecond != 0) {
        delete m_pSecond;
        m_pSecond = 0;
    }
}

// OrFilter::Accepts -- whether one of the filters accepts the object. The name is invented.
unsigned char OrFilter::Accepts(DuplicatedObject *object)
{
    return m_pFirst->Accepts(object) || m_pSecond->Accepts(object) ? 1 : 0;
}

// OrFilter::AcceptsHandle -- whether one of the filters accepts the number. The name is invented.
bool OrFilter::AcceptsHandle(DOHandle handle)
{
    if (m_pFirst->AcceptsHandle(handle) || m_pSecond->AcceptsHandle(handle)) {
        return true;
    }
    return false;
}

// OrFilter::GetLowest -- the lower one of the two lowest numbers. The name is invented.
DOHandle OrFilter::GetLowest()
{
    DOHandle first = m_pFirst->GetLowest();
    DOHandle second = m_pSecond->GetLowest();
    if (first < second) {
        return first;
    }
    return second;
}

// OrFilter::GetHighest -- the higher one of the two highest numbers. The name is invented.
DOHandle OrFilter::GetHighest()
{
    DOHandle first = m_pFirst->GetHighest();
    DOHandle second = m_pSecond->GetHighest();
    if (first > second) {
        return first;
    }
    return second;
}

// AndFilter::AndFilter -- takes over two filters.
AndFilter::AndFilter(ObjectFilter *first, ObjectFilter *second) : m_pFirst(first), m_pSecond(second)
{
}

// AndFilter::~AndFilter -- deletes the two filters.
AndFilter::~AndFilter()
{
    if (m_pFirst != 0) {
        delete m_pFirst;
        m_pFirst = 0;
    }
    if (m_pSecond != 0) {
        delete m_pSecond;
        m_pSecond = 0;
    }
}

// AndFilter::Accepts -- whether both filters accept the object. The name is invented.
unsigned char AndFilter::Accepts(DuplicatedObject *object)
{
    return m_pFirst->Accepts(object) && m_pSecond->Accepts(object) ? 1 : 0;
}

// AndFilter::AcceptsHandle -- whether both filters accept the number. The name is invented.
bool AndFilter::AcceptsHandle(DOHandle handle)
{
    if (m_pFirst->AcceptsHandle(handle) && m_pSecond->AcceptsHandle(handle)) {
        return true;
    }
    return false;
}

// AndFilter::GetLowest -- the higher one of the two lowest numbers. The name is invented.
DOHandle AndFilter::GetLowest()
{
    DOHandle first = m_pFirst->GetLowest();
    DOHandle second = m_pSecond->GetLowest();
    if (first > second) {
        return first;
    }
    return second;
}

// AndFilter::GetHighest -- the lower one of the two highest numbers. The name is invented.
DOHandle AndFilter::GetHighest()
{
    DOHandle first = m_pFirst->GetHighest();
    DOHandle second = m_pSecond->GetHighest();
    if (first < second) {
        return first;
    }
    return second;
}

// NotFilter::NotFilter -- takes over a filter.
NotFilter::NotFilter(ObjectFilter *filter) : m_pFilter(filter)
{
}

// NotFilter::~NotFilter -- deletes the filter.
NotFilter::~NotFilter()
{
    if (m_pFilter != 0) {
        delete m_pFilter;
        m_pFilter = 0;
    }
}

// NotFilter::Accepts -- whether the filter does not accept the object. The name is invented.
unsigned char NotFilter::Accepts(DuplicatedObject *object)
{
    return m_pFilter->Accepts(object) ? 0 : 1;
}

// NotFilter::AcceptsHandle -- whether the filter does not accept the number. The name is invented.
bool NotFilter::AcceptsHandle(DOHandle handle)
{
    if (!m_pFilter->AcceptsHandle(handle)) {
        return true;
    }
    return false;
}

} // namespace Quazal
