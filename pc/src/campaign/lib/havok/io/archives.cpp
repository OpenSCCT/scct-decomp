// archives.cpp -- hkInArchive and hkOutArchive, which read and write plain values as bytes
//
// The names in this file are invented.
#include "archives.h"

static __forceinline void swapBytes(char& a, char& b)
{
    char old = a;
    a = b;
    b = old;
}

static __forceinline void swapArray(char* bytes, int size, int numValues)
{
    switch (size) {
    case 2:
        for (int i = 0; i < numValues; ++i) {
            swapBytes(bytes[0], bytes[1]);
            bytes += 2;
        }
        break;
    case 4:
        for (int j = 0; j < numValues; ++j) {
            swapBytes(bytes[0], bytes[3]);
            swapBytes(bytes[1], bytes[2]);
            bytes += 4;
        }
        break;
    case 8:
        for (int k = 0; k < numValues; ++k) {
            swapBytes(bytes[0], bytes[7]);
            swapBytes(bytes[1], bytes[6]);
            swapBytes(bytes[2], bytes[5]);
            swapBytes(bytes[3], bytes[4]);
            bytes += 8;
        }
        break;
    }
}

void hkInArchive::readArray(void* values, int size, int numValues)
{
    m_reader->read(values, size * numValues);
    if (m_swapsBytes) {
        swapArray(static_cast<char*>(values), size, numValues);
    }
}

int hkInArchive::readRaw(void* data, int numBytes)
{
    return m_reader->read(data, numBytes);
}

void hkInArchive::setReader(hkStreamReader* reader)
{
    reader->addReference();
    m_reader->removeReference();
    m_reader = reader;
}

hkInArchive::hkInArchive(hkStreamReader* reader, hkBool swapsBytes) : m_reader(reader), m_swapsBytes(swapsBytes)
{
    m_reader->addReference();
}

hkInArchive::hkInArchive(const char* fileName, hkBool swapsBytes) : m_swapsBytes(swapsBytes)
{
    m_reader = hkFileSystem::getInstance()->openReader(fileName);
}

int hkOutArchive::writeRaw(const void* data, int numBytes)
{
    return m_writer->write(data, numBytes);
}

hkOutArchive::hkOutArchive(hkStreamWriter* writer, hkBool swapsBytes) : m_writer(writer), m_swapsBytes(swapsBytes)
{
    m_writer->addReference();
}

hkOutArchive::hkOutArchive(const char* fileName, hkBool swapsBytes) : m_swapsBytes(swapsBytes)
{
    m_writer = hkFileSystem::getInstance()->openWriter(fileName);
}

hkOutArchive::hkOutArchive(char* buffer, int size, hkBool swapsBytes) : m_swapsBytes(swapsBytes)
{
    m_writer = new hkBufferedWriter(buffer, size, false);
}
