// class_member_sizes.cpp -- how many bytes a described member takes and where it may start
//
// The names are invented.
#include "hk_serializable.h"
#include "hk_array.h"

extern const int hkClassMemberSizes[];      // 0x11149e78, one for each type
extern const int hkClassMemberAlignments[]; // 0x11149ed8, one for each type

// The member has to start at a multiple of this.
int hkClassMember::getAlignment() const
{
    if (m_type == TYPE_ENUM) {
        return m_flags >> ENUM_SIZE_SHIFT;
    }
    return hkClassMemberAlignments[m_type];
}

// The size of the whole member.
int hkClassMember::getSize() const
{
    int size = hkClassMemberSizes[m_type];
    if (m_type == TYPE_ENUM) {
        return m_flags >> ENUM_SIZE_SHIFT;
    }
    if (m_type == TYPE_STRUCT) {
        return m_class->getSizeCinfo();
    }
    if (m_type == TYPE_ARRAY) {
        return sizeof(hkArray<char>);
    }
    if (m_subtype != 0) {
        size *= (short)m_subtype;
    }
    return size;
}

// The size of one element of an array.
int hkClassMember::getElementSize() const
{
    if (m_subtype != TYPE_STRUCT) {
        return hkClassMemberSizes[m_subtype];
    }
    return m_class->getSizeCinfo();
}
