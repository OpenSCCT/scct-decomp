// readers.cpp -- the sources of bytes: hkStreamReader, hkBufferedReader and hkMemoryReader
//
// All names in this file are invented.
#include "../hk_streams.h"

// Reads and throws away.
int hkStreamReader::skip(int numBytes)
{
    char buffer[512];
    int left = numBytes;
    while (left != 0) {
        int numRead = read(buffer, left > (int)sizeof(buffer) ? sizeof(buffer) : left);
        if (numRead == 0) {
            break;
        }
        left -= numRead;
    }
    return numBytes - left;
}

// The next byte, or -1 behind the last one.
int hkStreamReader::readByte()
{
    char c;
    if (read(&c, 1) != 0) {
        return c;
    }
    return -1;
}

// A plain reader knows no marks.
int hkStreamReader::setMark(int numBytes)
{
    return HK_STREAM_FAILED;
}

int hkStreamReader::returnToMark()
{
    return HK_STREAM_FAILED;
}

// Nor can it move.
hkBool hkStreamReader::canSeek()
{
    return false;
}

int hkStreamReader::seek(int offset, int origin)
{
    return HK_STREAM_FAILED;
}

int hkStreamReader::tell()
{
    return -1;
}

hkBool hkStreamReader::canMark()
{
    return false;
}

// Gets the next bytes and keeps those behind the mark.
int hkBufferedReader::fill()
{
    if (!m_reader->isGood()) {
        return HK_STREAM_FAILED;
    }
    if (m_mark < 0) {
        m_position = 0;
        m_end = 0;
    } else {
        if (m_position - m_mark > m_markLimit) {
            m_position = 0;
            m_end = 0;
            m_mark = -1;
            m_markLimit = -1;
        } else if (m_mark > 0) {
            // The kept bytes end on a border of 512 bytes.
            int numKept = m_position - m_mark;
            int rest = numKept % 512;
            int start = rest ? 512 - rest : 0;
            hkString::moveMemory(m_buffer + start, m_buffer + m_mark, numKept);
            m_mark = start;
            m_position = (numKept / 512 + (rest != 0)) * 512;
            m_end = m_position;
        }
    }
    int numWanted = m_size - m_end;
    int total = 0;
    while (total < numWanted) {
        int numRead = m_reader->read(m_buffer + m_position, numWanted);
        total += numRead;
        m_end += numRead;
        if (numRead != numWanted) {
            return total == 0;
        }
    }
    return 0;
}

int hkBufferedReader::skip(int numBytes)
{
    int left = numBytes;
    int numThere = m_end - m_position;
    while (left > numThere) {
        left -= numThere;
        if (fill() != HK_STREAM_OK) {
            return numBytes - left;
        }
        numThere = m_end - m_position;
    }
    m_position += left;
    return numBytes;
}

hkBool hkBufferedReader::isGood()
{
    return m_position != m_end || m_reader->isGood();
}

hkBool hkBufferedReader::canMark()
{
    return m_size != 0;
}

int hkBufferedReader::setMark(int numBytes)
{
    m_mark = m_position;
    m_markLimit = numBytes;
    return numBytes > m_size;
}

int hkBufferedReader::returnToMark()
{
    if (m_mark >= 0) {
        m_position = m_mark;
        return HK_STREAM_OK;
    }
    return HK_STREAM_FAILED;
}

hkBool hkBufferedReader::canSeek()
{
    return m_reader != 0 && m_reader->canSeek();
}

int hkBufferedReader::seek(int offset, int origin)
{
    m_mark = -1;
    m_markLimit = -1;
    m_position = 0;
    m_end = 0;
    return m_reader->seek(offset, origin);
}

int hkBufferedReader::tell()
{
    int numLeft = m_end - m_position;
    int position = m_reader->tell();
    if (position >= 0) {
        return position - numLeft;
    }
    return -1;
}

hkBufferedReader::~hkBufferedReader()
{
    if (m_reader != 0) {
        m_reader->removeReference();
    }
    hkMemoryInstance->deallocateAligned(m_buffer);
}

hkBufferedReader::hkBufferedReader(hkStreamReader* reader, int size)
    : m_reader(reader), m_position(0), m_end(0), m_size(size), m_mark(-1), m_markLimit(-1)
{
    reader->addReference();
    m_buffer = static_cast<char*>(hkMemoryInstance->allocateAligned(64, size, HK_USE_STREAM));
}

int hkMemoryReader::read(void* buffer, int numBytes)
{
    if (isGood()) {
        int left = m_size - m_position;
        int numRead = numBytes < left ? numBytes : left;
        hkString::copyMemory(buffer, m_data + m_position, numRead);
        m_position += numRead;
        if (numRead == 0 && numBytes != 0) {
            m_position = m_size + 1;
        }
        return numRead;
    }
    return 0;
}

int hkMemoryReader::skip(int numBytes)
{
    if (isGood()) {
        int left = m_size - m_position;
        int numSkipped = numBytes < left ? numBytes : left;
        m_position += numSkipped;
        if (numSkipped == 0 && numBytes != 0) {
            m_position = m_size + 1;
        }
        return numSkipped;
    }
    return 0;
}

hkBool hkMemoryReader::isGood()
{
    return m_position != m_size + 1;
}

hkBool hkMemoryReader::canMark()
{
    return m_size != 0;
}

int hkMemoryReader::setMark(int numBytes)
{
    m_mark = m_position;
    return HK_STREAM_OK;
}

int hkMemoryReader::returnToMark()
{
    if (m_mark >= 0) {
        m_position = m_mark;
        return HK_STREAM_OK;
    }
    return HK_STREAM_FAILED;
}

hkBool hkMemoryReader::canSeek()
{
    return true;
}

// Stops at the first or last byte when the place lies outside.
int hkMemoryReader::seek(int offset, int origin)
{
    int position = -1;
    switch (origin) {
    case HK_SEEK_START:
        position = offset;
        break;
    case HK_SEEK_CURRENT:
        position = m_position + offset;
        break;
    case HK_SEEK_END:
        position = m_size - offset;
        break;
    }
    int result = HK_STREAM_OK;
    if (position < 0) {
        position = 0;
        result = HK_STREAM_FAILED;
    } else if (position > m_size) {
        position = m_size;
        result = HK_STREAM_FAILED;
    }
    m_position = position;
    return result;
}

int hkMemoryReader::tell()
{
    return m_position;
}

hkMemoryReader::~hkMemoryReader()
{
    if (m_ownership == COPY || m_ownership == TAKE) {
        hkMemoryInstance->deallocate(m_data);
    }
}

hkMemoryReader::hkMemoryReader(void* data, int size, Ownership ownership)
    : m_position(0), m_size(size), m_mark(-1), m_ownership(ownership)
{
    if (m_ownership == COPY) {
        m_data = static_cast<char*>(hkMemoryInstance->allocate(size, HK_USE_STREAM));
        hkString::copyMemory(m_data, data, size);
    } else {
        m_data = static_cast<char*>(data);
    }
}
