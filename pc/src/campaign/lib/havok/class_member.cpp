// class_member.cpp -- hkClassMember, one member of a construction record
//
// The names in this file are invented.
#include "hk_serializable.h"
#include "text_string.h"

// 0x11149e78 and 0x11149ed8: the size and the alignment of each type, or -1.
static const int s_sizes[hkClassMember::NUM_TYPES + 1] = {
    -1, 1, 1, 1, 1, 2, 2, 4, 4, 8, 8, 4, 16, 16, 48, 48, 64, 4, 4, 12, -1, -1, -1};
static const int s_alignments[hkClassMember::NUM_TYPES + 1] = {
    -1, 1, 1, 1, 1, 2, 2, 4, 4, 8, 8, 4, 16, 16, 16, 16, 16, 4, 4, 4, -1, -1, -1};

// 0x111cf3a0
static const char* s_typeNames[hkClassMember::NUM_TYPES + 1] = {"void", "hkBool", "hkChar", "hkInt8", "hkUint8", "hkInt16",
    "hkUint16", "hkInt32", "hkUint32", "hkInt64", "hkUint64", "hkReal", "hkVector4", "hkQuaternion", "hkMatrix3",
    "hkRotation", "hkTransform", "hkPointer", "hkString", "hkArray", "hkEnum", "hkStruct", "hkTypeMax"};

hkClassMember::hkClassMember(
    const char* name, const hkClass* memberClass, int type, int subtype, int flags, int offset)
    : m_name(name),
      m_class(memberClass),
      m_type((unsigned short)type),
      m_subtype((unsigned short)subtype),
      m_flags((unsigned short)flags),
      m_offset((unsigned short)offset)
{
}

int hkClassMember::getAlignment() const
{
    if (m_type == TYPE_ENUM) {
        return m_flags >> ENUM_SIZE_SHIFT;
    }
    return s_alignments[m_type];
}

int hkClassMember::getSize() const
{
    int size = s_sizes[m_type];
    if (m_type == TYPE_ENUM) {
        return m_flags >> ENUM_SIZE_SHIFT;
    }
    if (m_type == TYPE_STRUCT) {
        return m_class->getSizeCinfo();
    }
    if (m_type == TYPE_ARRAY) {
        return s_sizes[TYPE_ARRAY];
    }
    if (m_subtype != 0) {
        size *= (short)m_subtype;
    }
    return size;
}

// Writes the name of a plain type and its number of elements.
static void writeTypeName(hkString& name, int type, int numElements)
{
    if (numElements == 0) {
        name.assign(s_typeNames[type]);
    } else {
        hkString::format(name, "%s[%i]", s_typeNames[type], numElements);
    }
}

int hkClassMember::getTypeName(char* buffer, int bufferSize) const
{
    int type = m_type;
    hkString name;
    if (type < TYPE_OBJECT) {
        writeTypeName(name, type, (short)m_subtype);
    } else if (type == TYPE_OBJECT) {
        if (m_class) {
            hkString::format(name, "struct %s*", m_class->getClassName());
        } else {
            name.assign("void*");
        }
    } else if (type == TYPE_ARRAY) {
        int subtype = m_subtype;
        if (subtype < TYPE_OBJECT) {
            hkString::format(name, "hkArray&lt;%s&gt;", s_typeNames[subtype]);
        } else if (subtype == TYPE_OBJECT) {
            if (m_class) {
                hkString::format(name, "hkArray&lt;%s*&gt;", m_class->getClassName());
            } else {
                name.assign("hkArray&lt;void*&gt;");
            }
        } else if (subtype == TYPE_STRUCT) {
            hkString::format(name, "hkArray&lt;struct %s&gt;", m_class->getClassName());
        }
    } else if (type == TYPE_ENUM) {
        hkString::format(name, "enum %s", m_enum->m_name);
    } else if (type == TYPE_STRUCT) {
        if (m_subtype == 0) {
            hkString::format(name, "struct %s", m_class->getClassName());
        } else {
            hkString::format(name, "struct %s[%i]", m_class->getClassName(), (short)m_subtype);
        }
    }
    hkString::copy(buffer, name.getText(), bufferSize);
    return name.getLength();
}

int hkClassMember::getElementSize() const
{
    if (m_subtype != TYPE_STRUCT) {
        return s_sizes[m_subtype];
    }
    return m_class->getSizeCinfo();
}

int hkClassMember::getValue(int which, void* value) const
{
    const char* values = m_values;
    if (m_type == TYPE_ENUM) {
        int plain = (short)m_subtype;
        hkString::copyMemory(value, &plain, 8);
        return 0;
    }
    if (values && (*values & which)) {
        int size = getSize();
        int offset = 1;
        for (int bit = 1; bit < which; bit <<= 1) {
            if (*values & bit) {
                offset += size;
            }
        }
        hkString::copyMemory(value, m_values + offset, size);
        return 0;
    }
    return 1;
}

int hkClassMember::findType(const char* name)
{
    if (hkString::compare(name, "enum ", 5) == 0) {
        return TYPE_ENUM;
    }
    if (hkString::compare(name, "hkArray<", 8) == 0) {
        return TYPE_ARRAY;
    }
    const char* star = hkString::findLast(name, '*');
    if (star && star[1] == 0) {
        return TYPE_OBJECT;
    }
    hkString plainName(name);
    const char* bracket = hkString::find(name, '[');
    if (bracket) {
        plainName = plainName.substring(0, bracket - name);
    }
    for (int i = 0; i < NUM_TYPES; ++i) {
        if (plainName.compareTo(s_typeNames[i]) == 0) {
            return i;
        }
    }
    return TYPE_VOID;
}

int hkClassMember::findElementType(const char* name)
{
    if (hkString::compare(name, "hkArray<", 8) == 0) {
        const char* element = name + 8;
        hkString elementName(element, hkString::getLength(element) - 1);
        return findType(elementName.getText());
    }
    const char* bracket = hkString::find(name, '[');
    if (bracket) {
        const char* end = hkString::find(name, ']');
        hkString number(bracket + 1, end - bracket - 1);
        return hkString::toInteger(number.getText());
    }
    return 0;
}
