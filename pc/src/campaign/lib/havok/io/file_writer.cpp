// file_writer.cpp -- hkFileWriter, which writes to a file of the C library
//
// All names in this file are invented.
#include "files.h"

hkFileWriter::hkFileWriter(const char* fileName) : m_ownsFile(true)
{
    m_file = fopen(fileName, "wb");
}

void hkFileWriter::close()
{
    if (m_file > 0 && m_ownsFile) {
        fclose(m_file);
    }
    m_file = 0;
}

void hkFileWriter::flush()
{
    if (m_file != 0) {
        fflush(m_file);
    }
}

hkBool hkFileWriter::isGood()
{
    return m_file != 0;
}

hkBool hkFileWriter::canSeek()
{
    return true;
}

int hkFileWriter::seek(int offset, int origin)
{
    return fseek(m_file, offset, origin) != 0;
}

int hkFileWriter::tell()
{
    return ftell(m_file);
}
