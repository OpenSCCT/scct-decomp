// writers.cpp -- what bytes can be written to: hkArrayWriter and hkBufferedWriter
//
// All names in this file are invented.
#include "../hk_streams.h"

// A plain writer cannot move.
int hkStreamWriter::seek(int offset, int origin)
{
    return HK_STREAM_FAILED;
}

int hkStreamWriter::tell()
{
    return -1;
}

hkBool hkStreamWriter::canSeek()
{
    return false;
}

// Puts a 0 behind the last byte without counting it.
void hkArrayWriter::terminate()
{
    m_array->reserveDoubling(m_array->getSize() + 1);
    (*m_array)[m_array->getSize()] = 0;
}

hkArrayWriter::hkArrayWriter(hkArray<char>* array, Ownership ownership)
    : m_array(array), m_position(array->getSize()), m_ownership(ownership)
{
    array->reserveDoubling(array->getSize() + 1);
    (*m_array)[m_array->getSize()] = 0;
}

hkBool hkArrayWriter::isGood()
{
    return true;
}

hkBool hkArrayWriter::canSeek()
{
    return true;
}

int hkArrayWriter::tell()
{
    return m_position;
}

// Throws away what was written.
void hkArrayWriter::clear()
{
    m_array->clear();
    m_position = 0;
    m_array->reserveDoubling(m_array->getSize() + 1);
    (*m_array)[m_array->getSize()] = 0;
}

// The array grows when the place lies behind its end.
int hkArrayWriter::seek(int offset, int origin)
{
    int position = m_position;
    switch (origin) {
    case HK_SEEK_START:
        position = offset;
        break;
    case HK_SEEK_CURRENT:
        position = m_position + offset;
        break;
    case HK_SEEK_END:
        position = m_array->getSize() - offset;
        break;
    }
    if (position >= 0) {
        if (position > m_array->getSize()) {
            m_array->setSize(position + 1, 0);
            m_array->m_size = position;
        }
        m_position = position;
        return HK_STREAM_OK;
    }
    return HK_STREAM_FAILED;
}

hkArrayWriter::~hkArrayWriter()
{
    if (m_ownership == TAKE) {
        delete m_array;
    }
}

// Returns how many bytes the other writer took.
int hkBufferedWriter::flushBuffer()
{
    if (m_writer != 0) {
        int size = m_position;
        int done = 0;
        while (done < size) {
            int numWritten = m_writer->write(m_buffer + done, size - done);
            done += numWritten;
            if (numWritten == 0) {
                return done;
            }
        }
        m_position = 0;
        return done;
    }
    return 0;
}

void hkBufferedWriter::flush()
{
    flushBuffer();
}

hkBool hkBufferedWriter::isGood()
{
    return m_writer != 0 ? m_writer->isGood() : hkBool(m_position != m_size);
}

hkBufferedWriter::~hkBufferedWriter()
{
    flushBuffer();
    if (m_writer != 0) {
        m_writer->removeReference();
    }
    if (m_ownsBuffer) {
        hkMemoryInstance->deallocateAligned(m_buffer);
    }
}

hkBufferedWriter::hkBufferedWriter(hkStreamWriter* writer, int size) : m_writer(writer), m_ownsBuffer(true)
{
    if (m_writer != 0) {
        m_writer->addReference();
    }
    m_buffer = static_cast<char*>(hkMemoryInstance->allocateAligned(64, size, HK_USE_STREAM));
    m_size = size;
    m_position = 0;
}
