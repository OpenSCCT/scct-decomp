// buffer.cpp -- a block of bytes of the Quazal Net-Z library that grows as it is filled
#include <stdio.h>
#include <string.h>

#include "buffer.h"
#include "last_error.h"

namespace Quazal {

// Buffer::Read -- copies bytes out, or notes an error when they are not there. The name is invented.
bool Buffer::Read(void *data, unsigned int size, unsigned int position) const
{
    if (position + size > m_size) {
        SignalError(0, 0, 0xe0000019, 0);
        return false;
    }
    memcpy(data, m_data + position, size);
    return true;
}

// Buffer::Clear -- forgets the content. The name is invented.
void Buffer::Clear()
{
    m_size = 0;
}

// Buffer::GetDataAt -- the byte at a position. The name is invented.
unsigned char *Buffer::GetDataAt(unsigned int position) const
{
    return m_data + position;
}

// Buffer::operator== -- compares the content. The name of the class is invented.
bool Buffer::operator==(const Buffer &other) const
{
    if (m_size == other.m_size) {
        return memcmp(other.m_data, m_data, m_size) == 0;
    }
    return false;
}

// Buffer::GetData -- the first byte. The name is invented.
unsigned char *Buffer::GetData() const
{
    return m_data;
}

// Buffer::GetSize -- the number of bytes in use. The name is invented.
unsigned int Buffer::GetSize() const
{
    return m_size;
}

// Buffer::SetSize -- sets the number of bytes in use. The name is invented.
void Buffer::SetSize(unsigned int size)
{
    m_size = size;
}

// Buffer::GetCapacity -- the number of bytes that fit. The name is invented.
unsigned int Buffer::GetCapacity() const
{
    return m_capacity;
}

// Buffer::ComputeChecksum -- adds up all words, then the bytes that are left. The name is invented.
unsigned char Buffer::ComputeChecksum(unsigned int size, unsigned char seed) const
{
    unsigned int wordSum = 0;
    const unsigned int *words = (const unsigned int *)m_data;
    for (unsigned int i = 0; i < size / 4; i++) {
        wordSum += *words++;
    }
    const unsigned char *rest = (const unsigned char *)words;
    for (unsigned int j = 0; j < (size & 3); j++) {
        seed += rest[j];
    }
    unsigned char wordBytes[4];
    *(unsigned int *)wordBytes = wordSum;
    return seed + (unsigned char)(wordBytes[0] + wordBytes[1] + wordBytes[2] + wordBytes[3]);
}

// Buffer::GetLastByte -- the last byte, or 0 when there is none. The name is invented.
unsigned char Buffer::GetLastByte() const
{
    if (m_size == 0) {
        return 0;
    }
    unsigned char last;
    Read(&last, sizeof(last), m_size - 1);
    return last;
}

// Buffer::DropLastByte -- makes the content one byte shorter. The name is invented.
void Buffer::DropLastByte()
{
    m_size--;
}

// Buffer::IsChecksumValid -- compares the last byte with the checksum of the bytes before it. The name is invented.
bool Buffer::IsChecksumValid(unsigned char seed) const
{
    if (m_size == 0) {
        return false;
    }
    unsigned char last;
    Read(&last, sizeof(last), m_size - 1);
    return last == ComputeChecksum(m_size - 1, seed);
}

// Buffer::Trace -- does nothing in this build. The name is invented.
void Buffer::Trace(unsigned int) const
{
}

// Buffer::GetHexText -- the content as pairs of hexadecimal digits. The name is invented.
String Buffer::GetHexText() const
{
    wchar_t *text = (wchar_t *)AllocateData((m_size * 3 + 1) * sizeof(wchar_t));
    wchar_t *end = text;
    for (unsigned int i = 0; i < m_size; i++) {
        if (i > 0) {
            *end++ = L' ';
        }
        swprintf(end, L"%02X", m_data[i]);
        end += 2;
    }
    String result(text);
    MemoryManager::Release(MemoryManager::GetDefault(), text, ALLOC_BUFFER);
    return result;
}

// Buffer::AllocateData -- takes the memory for the content. The name is invented.
void *Buffer::AllocateData(unsigned int size) const
{
    return MemoryManager::Allocate(MemoryManager::GetDefault(), size, L"Unknown", 0, ALLOC_BUFFER);
}

// Buffer::Buffer -- makes an empty buffer. The name is invented.
Buffer::Buffer(unsigned int capacity) : m_size(0), m_capacity(capacity)
{
    m_data = (unsigned char *)AllocateData(m_capacity);
}

// Buffer::~Buffer -- gives the memory back. The name is invented.
Buffer::~Buffer()
{
    MemoryManager::Release(MemoryManager::GetDefault(), m_data, ALLOC_BUFFER);
}

// Buffer::Resize -- moves the content to a block of another size. The name is invented.
void Buffer::Resize(unsigned int capacity)
{
    if (capacity != m_capacity) {
        unsigned char *data = (unsigned char *)AllocateData(capacity);
        if (capacity > m_capacity) {
            memcpy(data, m_data, m_capacity);
        } else {
            memcpy(data, m_data, capacity);
        }
        MemoryManager::Release(MemoryManager::GetDefault(), m_data, ALLOC_BUFFER);
        m_data = data;
        m_capacity = capacity;
    }
}

// Buffer::Append -- copies bytes in, at the end or at a position. The name is invented.
bool Buffer::Append(const void *data, unsigned int size, unsigned int position)
{
    unsigned int newSize = m_size;
    if (position == AT_END) {
        position = newSize;
    }
    if (position > newSize) {
        newSize = position + size;
    } else if (position + size > newSize) {
        newSize = position + size;
    }
    while (m_capacity < newSize) {
        Resize(m_capacity * 2);
    }
    memcpy(m_data + position, data, size);
    m_size = newSize;
    return true;
}

// Buffer::operator[] -- the byte at a position, which becomes part of the content. The name of the class is invented.
unsigned char &Buffer::operator[](unsigned int position)
{
    if (position >= m_capacity) {
        Resize(position * 15 / 10);
    }
    if (position >= m_size) {
        m_size = position + 1;
    }
    return m_data[position];
}

// Buffer::operator= -- copies the content. The name of the class is invented.
Buffer &Buffer::operator=(const Buffer &other)
{
    unsigned int size = other.m_size;
    m_size = 0;
    Reserve(other.m_size);
    Append(other.m_data, size, AT_END);
    return *this;
}

// Buffer::operator+= -- adds the content of another buffer. The name of the class is invented.
Buffer &Buffer::operator+=(const Buffer &other)
{
    Append(other.m_data, other.m_size, AT_END);
    return *this;
}

// Buffer::operator<< -- adds the content of another buffer. The name of the class is invented.
Buffer &Buffer::operator<<(const Buffer &other)
{
    Append(other.m_data, other.m_size, AT_END);
    return *this;
}

// Buffer::AppendChecksum -- adds the checksum of the content. The name is invented.
void Buffer::AppendChecksum(unsigned char seed)
{
    unsigned char checksum = ComputeChecksum(m_size, seed);
    Append(&checksum, sizeof(checksum), AT_END);
}

// Buffer::Buffer -- copies a buffer. The name is invented.
Buffer::Buffer(const Buffer &other) : m_capacity(other.m_capacity)
{
    m_data = (unsigned char *)AllocateData(m_capacity);
    *this = other;
}

} // namespace Quazal
