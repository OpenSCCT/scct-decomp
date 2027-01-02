// xml_packet_reader.cpp -- hkXmlPacketReader, which reads packets from XML text
//
// The names in this file are invented.
#include "xml_packet_reader.h"

// The values of the characters that stand for six bits each, or -1. The array is at 0x1116fff8.
extern const signed char hkXmlDigitValues[128] = {
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 62, -1, -1, -1, 63,
    52, 53, 54, 55, 56, 57, 58, 59, 60, 61, -1, -1, -1, -1, -1, -1,
    -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14,
    15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, -1, -1, -1, -1, -1,
    -1, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40,
    41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, -1, -1, -1, -1, -1
};

// An array with elements that are there already.
class hkFilledArray : public hkArray<char> {
public:
    hkFilledArray(char* data, int size, int capacity) : hkArray<char>(data, size, capacity) {}
    __forceinline ~hkFilledArray() {}
};

// Ends the reader with its parser. An invented name.
hkXmlPacketReader::~hkXmlPacketReader()
{
    delete m_parser;
}

// Whether a character is white space. An invented name.
static hkBool isSpace(int c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

// Leaves one space where the text has white space or brackets. An invented name.
char* hkCollapseSpace(char* text)
{
    char* to = text;
    const char* from = text;
    bool isBehindSpace = true;
    while (*from) {
        char c = *from++;
        if (c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '(' || c == ')') {
            if (!isBehindSpace) {
                *to++ = ' ';
                isBehindSpace = true;
            }
        } else {
            isBehindSpace = false;
            *to++ = c;
        }
    }
    *to = 0;
    return text;
}

// Reads one value. Returns 0 for success. An invented name.
static int readValue(int type, void* data, hkInStream& stream, hkTextPool* texts)
{
    switch (type) {
    case hkClassMember::TYPE_BOOL:
        stream >> *(hkBool*)data;
        break;
    case hkClassMember::TYPE_INT8: {
        int value;
        stream >> value;
        *(signed char*)data = (signed char)value;
        break;
    }
    case hkClassMember::TYPE_UINT8: {
        int value;
        stream >> value;
        *(unsigned char*)data = (unsigned char)value;
        break;
    }
    case hkClassMember::TYPE_INT16:
        stream >> *(short*)data;
        break;
    case hkClassMember::TYPE_UINT16:
        stream >> *(unsigned short*)data;
        break;
    case hkClassMember::TYPE_INT32:
        stream >> *(int*)data;
        break;
    case hkClassMember::TYPE_UINT32:
        stream >> *(unsigned int*)data;
        break;
    case hkClassMember::TYPE_INT64:
        stream >> *(__int64*)data;
        break;
    case hkClassMember::TYPE_UINT64:
        stream >> *(unsigned __int64*)data;
        break;
    case hkClassMember::TYPE_REAL:
        stream >> *(float*)data;
        break;
    case hkClassMember::TYPE_VECTOR4:
    case hkClassMember::TYPE_QUATERNION: {
        float* values = (float*)data;
        stream >> values[0] >> values[1] >> values[2] >> values[3];
        break;
    }
    case hkClassMember::TYPE_MATRIX3:
    case hkClassMember::TYPE_ROTATION: {
        float* values = (float*)data;
        hkString::setMemory(values, 0, 12 * sizeof(float));
        stream >> values[0] >> values[1] >> values[2];
        stream >> values[4] >> values[5] >> values[6];
        stream >> values[8] >> values[9] >> values[10];
        break;
    }
    case hkClassMember::TYPE_TRANSFORM: {
        float* values = (float*)data;
        stream >> values[0] >> values[1] >> values[2];
        stream >> values[4] >> values[5] >> values[6];
        stream >> values[8] >> values[9] >> values[10];
        stream >> values[12] >> values[13] >> values[14];
        values[3] = values[7] = values[11] = 0.0f;
        values[15] = 1.0f;
        break;
    }
    case hkClassMember::TYPE_OBJECT: {
        hkString text;
        stream >> text;
        *(const char**)data = texts->add(text.getText());
        break;
    }
    default:
        break;
    }
    return stream.isGood() ? 0 : 1;
}

// Reads over white space and a text that has to come behind it. An invented name.
static void skipText(const char* text, hkStreamReader* reader)
{
    while (isSpace(reader->readByte())) {
    }
    for (const char* next = text + 1; *next; ++next) {
        reader->readByte();
    }
}

// Turns text with four characters for three bytes back into the bytes. An invented name.
void hkReadEncoded(void* data, int numBytes, hkStreamReader* reader)
{
    unsigned char* next = (unsigned char*)data;
    const int numExtraCharacters[3] = { 0, 2, 3 };
    const int numExtraBytes[4] = { 0, 0, 1, 2 };
    // From here on the number of characters that are still to come.
    numBytes = numBytes / 3 * 4 + numExtraCharacters[numBytes % 3];
    unsigned char values[4] = { 0 };
    int numValues = 0;
    unsigned char bytes[3];
    while (numBytes > 0) {
        if (reader->read(bytes, 1) != 1) {
            break;
        }
        if (hkXmlDigitValues[bytes[0] & 127] != -1) {
            --numBytes;
            values[numValues++] = hkXmlDigitValues[bytes[0]];
            if (numValues == 4) {
                next[0] = (values[0] << 2) | (values[1] >> 4);
                next[1] = (values[1] << 4) | (values[2] >> 2);
                next[2] = (values[2] << 6) | values[3];
                numValues = 0;
                next += 3;
                values[0] = values[1] = values[2] = values[3] = 0;
            }
        }
    }
    while (reader->isGood()) {
        reader->setMark(1);
        reader->read(bytes, 1);
        if (bytes[0] != '=') {
            reader->returnToMark();
            break;
        }
    }
    if (numValues) {
        bytes[0] = (values[0] << 2) | (values[1] >> 4);
        bytes[1] = (values[1] << 4) | (values[2] >> 2);
        bytes[2] = (values[2] << 6) | values[3];
        for (int i = 0; i < numExtraBytes[numValues]; ++i) {
            next[i] = bytes[i];
        }
    }
}

// Reads the members of an object or a structure up to its end. It is at 0x6f0500. An invented name.
bool hkReadXmlMembers(const hkClass* type, void* cinfo, hkXmlStart* start, hkXmlParser* parser, hkTextPool* texts);

// Reads the next object or the next bytes. An invented name.
hkPacket* hkXmlPacketReader::read(const hkClassNames* classes)
{
    hkXmlTypedToken* token;
    while (m_parser->nextToken((hkXmlToken**)&token) == 0) {
        if (hkXmlStart* start = token->asStart()) {
            if (hkString::compare(start->m_name.getText(), "hke") == 0) {
                delete start;
            } else if (hkString::compare(start->m_name.getText(), "hkobject") == 0) {
                hkString name(start->getAttribute("name", 0));
                hkString className(start->getAttribute("class", 0));
                if (className.getLength() == 0) {
                    className.assign(start->getAttribute("type", 0));
                }
                const hkClass* type = classes->findClass(className.getText());
                int sizeCinfo = type->getSizeCinfo();
                char* cinfo = hkAllocateChunk<char>(sizeCinfo, HK_USE_ARRAY);
                type->initCinfo(cinfo);
                hkReadXmlMembers(type, cinfo, start, m_parser, m_texts);
                hkObjectPacket* packet = new hkObjectPacket(name, type);
                const char* ownerName = start->getAttribute("owner", 0);
                if (ownerName) {
                    packet->setOwnerName(hkString(ownerName));
                }
                hkFilledArray bytes(cinfo, sizeCinfo, sizeCinfo);
                packet->swapCinfo(bytes);
                delete start;
                return packet;
            } else if (hkString::compare(start->m_name.getText(), "hkrawdata") == 0) {
                hkString name(start->getAttribute("name", 0));
                hkString typeName;
                hkString size;
                if (name.getLength() > 0) {
                    size.assign(start->getAttribute("size", 0));
                    typeName.assign(start->getAttribute("info", 0));
                } else {
                    hkXmlTypedToken* part;
                    while (m_parser->nextToken((hkXmlToken**)&part) == 0) {
                        hkXmlTypedToken* text = 0;
                        if (hkXmlStart* partStart = part->asStart()) {
                            if (hkString::compare(partStart->m_name.getText(), "name") == 0) {
                                m_parser->nextToken((hkXmlToken**)&text);
                                name.assign(text->asCharacters()->m_text.getText());
                            } else if (hkString::compare(partStart->m_name.getText(), "info") == 0) {
                                m_parser->nextToken((hkXmlToken**)&text);
                                typeName.assign(text->asCharacters()->m_text.getText());
                            } else if (hkString::compare(partStart->m_name.getText(), "size") == 0) {
                                m_parser->nextToken((hkXmlToken**)&text);
                                size.assign(text->asCharacters()->m_text.getText());
                                delete text;
                                delete part;
                                m_parser->nextToken((hkXmlToken**)&part);
                                delete part;
                                break;
                            }
                            delete text;
                        }
                        delete part;
                    }
                }
                int numBytes = hkString::toInteger(size.getText());
                hkStreamReader* reader = m_parser->getReader();
                skipText("<![CDATA[", reader);
                char* data = (char*)hkMemoryInstance->allocate(numBytes, HK_USE_IMPORT);
                hkReadEncoded(data, numBytes, reader);
                skipText("]]>", reader);
                hkDataPacket* packet = new hkDataPacket(name);
                packet->setData(data, numBytes);
                packet->setTypeNameInline(typeName);
                delete start;
                return packet;
            }
        } else {
            delete token;
        }
    }
    return 0;
}
