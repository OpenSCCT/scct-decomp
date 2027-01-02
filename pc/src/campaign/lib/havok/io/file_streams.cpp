// file_streams.cpp -- the writers that write to a file or to another writer
//
// All names in this file are invented.
#include "files.h"

// Closes the file.
hkFileWriter::~hkFileWriter()
{
    close();
}

// Writes some bytes and closes the file when that fails. Returns how many were written.
int hkFileWriter::write(const void* data, int numBytes)
{
    if (m_file != 0) {
        int numWritten = fwrite(data, 1, numBytes, m_file);
        if (numWritten <= 0) {
            close();
        }
        return numWritten;
    }
    return 0;
}

// The same as hkBufferedWriter::flushBuffer, which stands inside its caller here: it gives the other writer what the
// buffer holds and returns how many bytes that one took.
inline int emptyBuffer(hkBufferedWriter* writer)
{
    if (writer->m_writer != 0) {
        int size = writer->m_position;
        int done = 0;
        while (done < size) {
            int numWritten = writer->m_writer->write(writer->m_buffer + done, size - done);
            done += numWritten;
            if (numWritten == 0) {
                return done;
            }
        }
        writer->m_position = 0;
        return done;
    }
    return 0;
}

// Fills the buffer and empties it whenever it is full. Returns how many bytes were taken.
int hkBufferedWriter::write(const void* data, int numBytes)
{
    const char* from = (const char*)data;
    int left = numBytes;
    int room = m_size - m_position;
    while (left > room) {
        hkString::copyMemory(m_buffer + m_position, from, room);
        from = (const char*)from + room;
        m_position += room;
        left -= room;
        int size = m_position;
        if (emptyBuffer(this) != size) {
            return numBytes - left;
        }
        room = m_size - m_position;
    }
    hkString::copyMemory(m_buffer + m_position, from, left);
    m_position += left;
    return numBytes;
}
