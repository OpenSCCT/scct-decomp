// out_stream.cpp -- hkOutStream, which writes values as text
//
// All names in this file are invented.
#include <stdarg.h>
#include "../hk_streams.h"

// Writes a text, or "(null)" for none.
static inline void writeText(hkStreamWriter* writer, const char* text)
{
    if (text != 0) {
        writer->write(text, hkString::getLength(text));
    } else {
        writer->write("(null)", 6);
    }
}

hkOutStream& hkOutStream::operator<<(const void* value)
{
    char text[1024];
    hkString::snprintf(text, sizeof(text), "%p", value);
    writeText(m_writer, text);
    return *this;
}

hkOutStream& hkOutStream::operator<<(hkBool value)
{
    writeText(m_writer, value ? "true" : "false");
    return *this;
}

hkOutStream& hkOutStream::operator<<(char value)
{
    m_writer->write(&value, 1);
    return *this;
}

hkOutStream& hkOutStream::operator<<(const char* value)
{
    writeText(m_writer, value);
    return *this;
}

hkOutStream& hkOutStream::operator<<(short value)
{
    char text[1024];
    hkString::snprintf(text, sizeof(text), "%i", value);
    writeText(m_writer, text);
    return *this;
}

hkOutStream& hkOutStream::operator<<(unsigned short value)
{
    char text[1024];
    hkString::snprintf(text, sizeof(text), "%u", value);
    writeText(m_writer, text);
    return *this;
}

hkOutStream& hkOutStream::operator<<(int value)
{
    char text[1024];
    hkString::snprintf(text, sizeof(text), "%i", value);
    writeText(m_writer, text);
    return *this;
}

hkOutStream& hkOutStream::operator<<(unsigned int value)
{
    char text[1024];
    hkString::snprintf(text, sizeof(text), "%u", value);
    writeText(m_writer, text);
    return *this;
}

hkOutStream& hkOutStream::operator<<(float value)
{
    char text[1024];
    hkString::snprintf(text, sizeof(text), "%f", value);
    writeText(m_writer, text);
    return *this;
}

hkOutStream& hkOutStream::operator<<(__int64 value)
{
    char text[1024];
    hkString::snprintf(text, sizeof(text), "%I64i", value);
    writeText(m_writer, text);
    return *this;
}

hkOutStream& hkOutStream::operator<<(unsigned __int64 value)
{
    char text[1024];
    hkString::snprintf(text, sizeof(text), "%I64u", value);
    writeText(m_writer, text);
    return *this;
}

void __cdecl hkOutStream::printf(const char* format, ...)
{
    char text[1024];
    va_list arguments;
    va_start(arguments, format);
    hkString::vsnprintf(text, sizeof(text), format, arguments);
    writeText(m_writer, text);
}

void hkOutStream::flush()
{
    m_writer->flush();
}

int hkOutStream::write(const void* data, int numBytes)
{
    return m_writer->write(data, numBytes);
}

void hkOutStream::setWriter(hkStreamWriter* writer)
{
    writer->addReference();
    m_writer->removeReference();
    m_writer = writer;
}

// Ends a line.
hkOutStream& hkEndLine(hkOutStream& stream)
{
    stream << '\n';
    stream.flush();
    return stream;
}

hkOutStream::hkOutStream(hkStreamWriter* writer) : m_writer(writer)
{
    writer->addReference();
}

hkOutStream::hkOutStream(const char* fileName)
{
    m_writer = hkFileSystem::getInstance()->openWriter(fileName);
}

hkOutStream::hkOutStream(char* buffer, int size, hkBool isText)
{
    m_writer = new hkBufferedWriter(buffer, size, isText);
}

hkOutStream::~hkOutStream()
{
    if (m_writer != 0) {
        m_writer->removeReference();
    }
}

hkOutStream& hkOutStream::operator<<(const hkString& value)
{
    m_writer->write(value.getText(), value.getLength());
    return *this;
}

hkOutStream::hkOutStream(hkArray<char>* array)
{
    m_writer = new hkArrayWriter(array, hkArrayWriter::BORROW);
}
