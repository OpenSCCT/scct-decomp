// in_stream.cpp -- hkInStream, which reads values from text
//
// All names in this file are invented.
#include <stdlib.h>
#include "../hk_streams.h"

static __forceinline bool isSpace(char c)
{
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

static __forceinline bool isDigit(char c)
{
    return c >= '0' && c <= '9';
}

hkBool hkInStream::isGood()
{
    if (m_reader != 0) {
        return m_reader->isGood();
    }
    return false;
}

// Goes on to the next thing that is no space.
static void skipSpaces(hkStreamReader* reader)
{
    char text[64];
    reader->setMark(sizeof(text));
    int numRead = reader->read(text, sizeof(text));
    while (numRead != 0) {
        for (int i = 0; i < numRead; ++i) {
            if (!isSpace(text[i])) {
                reader->returnToMark();
                reader->skip(i);
                return;
            }
        }
        reader->setMark(sizeof(text));
        numRead = reader->read(text, sizeof(text));
    }
}

// Reads a whole number.
static __int64 readInteger(hkStreamReader* reader)
{
    char text[256];
    skipSpaces(reader);
    int length = 0;
    reader->setMark(sizeof(text) - 1);
    int numRead = reader->read(text, sizeof(text) - 1);
    if (numRead != 0 && (isDigit(text[0]) || text[0] == '+' || text[0] == '-')) {
        length = 1;
        while (length < numRead && isDigit(text[length])) {
            ++length;
        }
    }
    reader->returnToMark();
    reader->skip(length);
    __int64 value = -1;
    text[length] = 0;
    if (length > 0) {
        value = _atoi64(text);
    }
    return value;
}

// Reads a number with a fraction.
static double readReal(hkStreamReader* reader)
{
    char text[256];
    skipSpaces(reader);
    int length = 0;
    reader->setMark(sizeof(text) - 1);
    int numRead = reader->read(text, sizeof(text) - 1);
    if (numRead != 0
        && (isDigit(text[0]) || text[0] == '+' || text[0] == '-' || text[0] == '.' || text[0] == ',')) {
        length = 1;
        while (length < numRead
               && (isDigit(text[length]) || text[length] == '+' || text[length] == '-' || text[length] == 'E'
                   || text[length] == 'e' || text[length] == '.' || text[length] == ',')) {
            ++length;
        }
    }
    reader->returnToMark();
    reader->skip(length);
    text[length] = 0;
    if (length > 0) {
        return atof(text);
    }
    return -1.0f;
}

// Reads "true" or "false".
hkInStream& hkInStream::operator>>(hkBool& value)
{
    skipSpaces(m_reader);
    char text[6];
    m_reader->setMark(sizeof(text));
    int numRead = m_reader->read(text, sizeof(text));
    if (numRead >= 4 && hkString::compare(text, "true", 4) == 0 && (numRead == 4 || isSpace(text[4]))) {
        value = true;
        m_reader->returnToMark();
        m_reader->skip(4);
        return *this;
    }
    // Only the first four letters are compared, but the fifth one has to be there.
    if (numRead >= 5 && hkString::compare(text, "false", 4) == 0 && (numRead == 5 || isSpace(text[5]))) {
        value = false;
        m_reader->returnToMark();
        m_reader->skip(5);
        return *this;
    }
    m_reader->returnToMark();
    return *this;
}

hkInStream& hkInStream::operator>>(char& value)
{
    m_reader->read(&value, 1);
    return *this;
}

hkInStream& hkInStream::operator>>(short& value)
{
    value = (short)readInteger(m_reader);
    return *this;
}

hkInStream& hkInStream::operator>>(unsigned short& value)
{
    value = (unsigned short)readInteger(m_reader);
    return *this;
}

hkInStream& hkInStream::operator>>(int& value)
{
    value = (int)readInteger(m_reader);
    return *this;
}

hkInStream& hkInStream::operator>>(unsigned int& value)
{
    value = (unsigned int)readInteger(m_reader);
    return *this;
}

hkInStream& hkInStream::operator>>(float& value)
{
    value = (float)readReal(m_reader);
    return *this;
}

hkInStream& hkInStream::operator>>(double& value)
{
    value = readReal(m_reader);
    return *this;
}

hkInStream& hkInStream::operator>>(__int64& value)
{
    value = readInteger(m_reader);
    return *this;
}

hkInStream& hkInStream::operator>>(unsigned __int64& value)
{
    value = readInteger(m_reader);
    return *this;
}

// Reads up to a certain letter and returns the length, or -1 if there was no room or no such letter.
int hkInStream::getLine(char* text, int size, char end)
{
    skipSpaces(m_reader);
    for (int i = 0; i < size; ++i) {
        int c = m_reader->readByte();
        if (c == -1 || c == end) {
            text[i] = 0;
            return i;
        }
        text[i] = (char)c;
    }
    return -1;
}

int hkInStream::read(void* buffer, int numBytes)
{
    return m_reader->read(buffer, numBytes);
}

hkInStream::hkInStream(hkStreamReader* reader) : m_reader(reader)
{
    reader->addReference();
}

hkInStream::hkInStream(const char* fileName)
{
    m_reader = hkFileSystem::getInstance()->openReader(fileName);
}

hkInStream::hkInStream(void* data, int size)
{
    m_reader = new hkMemoryReader(data, size, hkMemoryReader::BORROW);
}

hkInStream::~hkInStream()
{
    if (m_reader != 0) {
        m_reader->removeReference();
    }
}

hkInStream& hkInStream::operator>>(hkString& value)
{
    hkArray<char> text;
    text.reserve(64);
    skipSpaces(m_reader);
    m_reader->setMark(1);
    int c = m_reader->readByte();
    while (c != -1 && c != ' ' && c != '\t' && c != '\r' && c != '\n') {
        text.pushBack((char)c);
        m_reader->setMark(1);
        c = m_reader->readByte();
    }
    m_reader->returnToMark();
    text.pushBack(0);
    value.assign(text.begin());
    return *this;
}
