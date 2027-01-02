// xml_packet_writer.cpp -- hkXmlPacketWriter, which writes packets as XML text
//
// The names in this file are invented.
#include "xml_packet_writer.h"

// The names of the member types as the file has them. The array is at 0x111dfe38.
extern const char* hkXmlTypeNames[];

// The white space in front of a line.
enum { MAX_INDENT = 32 };

static void writeMember(char* indent, const hkClassMember* member, const void* cinfo, hkOutStream& stream,
    int version);

// Ends the writer's use of its stream and its texts. An invented name.
hkXmlPacketWriter::~hkXmlPacketWriter()
{
    m_writer->removeReference();
    m_texts->removeReference();
}

// Moves the next lines to the right. An invented name.
static void addTab(char* indent)
{
    if (*indent) {
        int i = 0;
        do {
            if (i >= MAX_INDENT - 2) {
                break;
            }
            ++indent;
            ++i;
        } while (*indent);
    }
    indent[0] = '\t';
    indent[1] = 0;
}

// Moves the next lines back to the left. An invented name.
static void removeTab(char* indent)
{
    char* end = indent;
    if (*end) {
        int i = 0;
        do {
            if (i >= MAX_INDENT) {
                break;
            }
            ++end;
            ++i;
        } while (*end);
    }
    if (end != indent) {
        end[-1] = 0;
    }
}

// The number of values of a member. An invented name.
static int getNumValues(const hkClassMember* member)
{
    int numValues = member->getArraySize();
    return numValues ? numValues : 1;
}

// Writes the members of a structure. An invented name.
static int writeStruct(char* indent, const hkClass* type, const void* data, hkOutStream& stream, int version)
{
    stream.printf("\n%s<struct>", indent);
    addTab(indent);
    for (int i = 0; i < type->getNumMembers(); ++i) {
        writeMember(indent, type->getMember(i), data, stream, version);
    }
    removeTab(indent);
    stream.printf("\n%s</struct>", indent);
    return 0;
}

// The pool of the texts. An invented name.
hkTextPool* hkXmlPacketWriter::getTexts() const
{
    return m_texts;
}

// Writes bytes as text with four characters for three bytes. An invented name.
void hkWriteEncoded(const void* data, int numBytes, hkStreamWriter* writer)
{
    enum { GROUPS_PER_LINE = 19 };
    const char digits[64] = {
        'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P',
        'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z', 'a', 'b', 'c', 'd', 'e', 'f',
        'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v',
        'w', 'x', 'y', 'z', '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '+', '/'
    };
    const char* next = (const char*)data;
    hkOutArchive archive(writer, false);
    int groupsLeft = GROUPS_PER_LINE;
    while (numBytes > 0) {
        unsigned char bytes[3] = { 0 };
        char text[4];
        int count = numBytes >= 3 ? 3 : numBytes;
        hkString::copyMemory(bytes, next, count);
        text[0] = digits[bytes[0] >> 2];
        text[1] = digits[((bytes[0] & 3) << 4) | (bytes[1] >> 4)];
        text[2] = digits[((bytes[1] & 15) << 2) | (bytes[2] >> 6)];
        text[3] = digits[bytes[2] & 63];
        next += count;
        numBytes -= count;
        if (count < 3) {
            switch (count) {
            case 1:
                text[3] = '=';
                text[2] = '=';
                archive.writeRaw(text, sizeof(text));
                break;
            case 2:
                text[3] = '=';
                archive.writeRaw(text, sizeof(text));
                break;
            }
            break;
        }
        archive.writeRaw(text, sizeof(text));
        if (--groupsLeft == 0) {
            archive.writeRaw("\n", 1);
            groupsLeft = GROUPS_PER_LINE;
        }
    }
}

// Writes the first element with the versions of the file and the library. An invented name.
void hkXmlPacketWriter::writeStart()
{
    enum { LIBRARY_VERSION = 20300, LIBRARY_DATE = 20040519 };
    hkString text;
    hkString::format(text, "\n<hke xmlversion=\"%d.%d\" sdkversion=\"%d\" buildnumber=\"%d\">", m_version / 100,
        m_version % 100, LIBRARY_VERSION, LIBRARY_DATE);
    m_writer->write(text.getText(), text.getLength());
}

// Writes one value. An invented name.
static void writeValue(int type, const void* data, hkOutStream& stream)
{
    switch (type) {
    case hkClassMember::TYPE_BOOL:
        stream << (*(const hkBool*)data ? "true" : "false");
        break;
    case hkClassMember::TYPE_INT8:
        stream.printf("%i", *(const signed char*)data);
        break;
    case hkClassMember::TYPE_UINT8:
        stream.printf("%u", *(const unsigned char*)data);
        break;
    case hkClassMember::TYPE_INT16:
        stream.printf("%i", *(const short*)data);
        break;
    case hkClassMember::TYPE_UINT16:
        stream.printf("%u", *(const unsigned short*)data);
        break;
    case hkClassMember::TYPE_INT32:
        stream.printf("%i", *(const int*)data);
        break;
    case hkClassMember::TYPE_UINT32:
        stream.printf("%u", *(const unsigned int*)data);
        break;
    case hkClassMember::TYPE_INT64:
        stream.printf("%I64i", *(const __int64*)data);
        break;
    case hkClassMember::TYPE_UINT64:
        stream.printf("%I64u", *(const unsigned __int64*)data);
        break;
    case hkClassMember::TYPE_REAL:
        stream.printf("%f", *(const float*)data);
        break;
    case hkClassMember::TYPE_VECTOR4:
    case hkClassMember::TYPE_QUATERNION: {
        const float* values = (const float*)data;
        stream.printf("(%f %f %f %f)", values[0], values[1], values[2], values[3]);
        break;
    }
    case hkClassMember::TYPE_MATRIX3:
    case hkClassMember::TYPE_ROTATION: {
        const float* values = (const float*)data;
        stream.printf("(%f %f %f)", values[0], values[1], values[2]);
        stream.printf("(%f %f %f)", values[4], values[5], values[6]);
        stream.printf("(%f %f %f)", values[8], values[9], values[10]);
        break;
    }
    case hkClassMember::TYPE_TRANSFORM: {
        const float* values = (const float*)data;
        stream.printf("(%f %f %f)", values[0], values[1], values[2]);
        stream.printf("(%f %f %f)", values[4], values[5], values[6]);
        stream.printf("(%f %f %f)", values[8], values[9], values[10]);
        stream.printf("(%f %f %f)", values[12], values[13], values[14]);
        break;
    }
    case hkClassMember::TYPE_POINTER: {
        // Each entry has the character and, behind its 0, what stands for it.
        const char* replacements[] = { "&\0&amp;", "<\0&lt;", ">\0&gt;", "\"\0&quot;", "'\0&apos;", 0 };
        hkString text = *(const hkString*)data;
        for (const char** next = replacements; *next; ++next) {
            text = text.replace(*next, *next + 2, hkString::REPLACE_ALL);
        }
        stream.printf(text.getText());
        break;
    }
    case hkClassMember::TYPE_OBJECT:
        stream << *(const char* const*)data;
        break;
    }
}

// Writes the elements of an array. An invented name.
static void writeArray(char* indent, const hkClassMember* member, const void* data, hkOutStream& stream, int version)
{
    const hkArray<char>& array = *(const hkArray<char>*)data;
    const char* element = array.begin();
    int elementSize = member->getElementSize();
    int subtype = member->getSubtype();
    if (array.getSize()) {
        addTab(indent);
        if (subtype != hkClassMember::TYPE_STRUCT) {
            int perLine = subtype >= hkClassMember::TYPE_VECTOR4 && subtype <= hkClassMember::TYPE_TRANSFORM ? 1 : 16;
            for (int i = 0; i < array.getSize(); ++i) {
                if (i % perLine == 0) {
                    stream.printf("\n%s", indent);
                } else {
                    stream << ' ';
                }
                writeValue(subtype, element, stream);
                element += elementSize;
            }
        } else {
            for (int i = 0; i < array.getSize(); ++i) {
                writeStruct(indent, ((const hkLinkedClassMember*)member)->getClass(), element, stream, version);
                element += elementSize;
            }
        }
        removeTab(indent);
        stream.printf("\n%s", indent);
    } else {
        stream.printf("()");
    }
}

// Writes a member with its values. An invented name.
static void writeMember(char* indent, const hkClassMember* member, const void* cinfo, hkOutStream& stream,
    int version)
{
    const char* data = (const char*)cinfo + member->m_offset;
    if (version >= hkXmlPacketWriter::SHORT_FORM) {
        stream.printf("\n%s<hkparam name=\"%s\">", indent, member->m_name);
    } else {
        stream.printf("\n%s<hkparam name=\"%s\" type=\"%s\">", indent, member->m_name,
            hkXmlTypeNames[member->m_type]);
    }
    if (member->m_type == hkClassMember::TYPE_ARRAY) {
        writeArray(indent, member, data, stream, version);
    } else if (member->m_type == hkClassMember::TYPE_ENUM) {
        if (version >= hkXmlPacketWriter::SHORT_FORM) {
            const hkClassEnum* values = ((const hkLinkedClassMember*)member)->getEnum();
            const char* name = 0;
            if (values->getNameOfValue(*data, &name) == 0) {
                stream.printf(name);
            }
        } else {
            const char* name = member->m_name;
            int value = *data;
            if (hkString::compare(name, "broadPhaseType") == 0) {
                --value;
            }
            stream.printf("%i", value);
        }
    } else if (member->m_type == hkClassMember::TYPE_STRUCT) {
        addTab(indent);
        const hkClass* type = ((const hkLinkedClassMember*)member)->getClass();
        int numValues = getNumValues(member);
        const char* element = data;
        int size = type->getSizeCinfo();
        for (int i = 0; i < numValues; ++i) {
            writeStruct(indent, type, element, stream, version);
            element += size;
        }
        removeTab(indent);
        stream << '\n' << indent;
    } else {
        int numValues = getNumValues(member);
        int size = member->getSize() / numValues;
        const char* element = data;
        for (int i = 0; i < numValues; ++i) {
            if (i) {
                stream.printf((unsigned int)i % 50 == 0 ? "\n" : " ");
            }
            writeValue(member->m_type, element, stream);
            element += size;
        }
    }
    stream.printf("</hkparam>");
}

// Writes an object with all its members. An invented name.
static int writeWholeObject(hkOutStream& stream, const hkClass* type, const hkString& name, const hkString& ownerName,
    const void* cinfo, int version)
{
    const char* attribute = version >= hkXmlPacketWriter::SHORT_FORM ? "class" : "type";
    stream.printf("\n\t<hkobject name=\"%s\" %s=\"%s\"", name.getText(), attribute, type->getClassName());
    if (ownerName.getLength()) {
        stream.printf(" owner=\"%s\"", ownerName.getText());
    }
    stream.printf(">");
    char indent[MAX_INDENT] = { '\t', '\t', 0 };
    for (int i = 0; i < type->getNumMembers(); ++i) {
        writeMember(indent, type->getMember(i), cinfo, stream, version);
    }
    stream.printf("\n\t</hkobject>");
    return ((hkCheckedOutStream&)stream).isGood() ? 0 : 1;
}

// Writes an object. Returns 0 for success. An invented name.
int hkXmlPacketWriter::writeObject(const hkClass* type, const void* cinfo, const char* name, const char* ownerName)
{
    hkOutStream stream(m_writer);
    return writeWholeObject(stream, type, name, ownerName, cinfo, m_version);
}

// Writes bytes that have a name and a text that says what they are. An invented name.
int hkXmlPacketWriter::writeData(const void* data, int numBytes, const char* name, const char* typeName)
{
    hkOutStream stream(m_writer);
    if (m_version >= SHORT_FORM) {
        stream.printf("\n\t<hkrawdata name=\"%s\" size=\"%i\" info=\"%s\"><![CDATA[\n", name, numBytes,
            typeName ? typeName : "");
    } else {
        stream.printf("\n\t<hkrawdata>\n\t\t<name>%s</name>\n\t\t<info>%s</info>\n\t\t<size>%d</size><![CDATA[\n", name,
            typeName ? typeName : "", numBytes);
    }
    hkWriteEncoded(data, numBytes, m_writer);
    char end[] = "\n]]></hkrawdata>";
    m_writer->write(end, sizeof(end) - 1);
    return 0;
}
