// file_reader.cpp -- hkFileReader, which reads from a file of the C library
//
// All names in this file are invented.
#include "files.h"

hkBool hkFileReader::canMark()
{
    return true;
}

int hkFileReader::setMark(int numBytes)
{
    m_mark = tell();
    return m_mark == -1;
}

int hkFileReader::returnToMark()
{
    return seek(m_mark, HK_SEEK_START);
}

int hkFileReader::read(void* buffer, int numBytes)
{
    int numRead = fread(buffer, 1, numBytes, m_file);
    if (numRead <= 0) {
        m_isGood = false;
    }
    return numRead;
}

hkBool hkFileReader::isGood()
{
    return m_isGood;
}

hkBool hkFileReader::canSeek()
{
    return true;
}

int hkFileReader::seek(int offset, int origin)
{
    return fseek(m_file, offset, origin) != 0;
}

int hkFileReader::tell()
{
    return ftell(m_file);
}

hkFileReader::~hkFileReader()
{
    if (m_file != 0) {
        fclose(m_file);
    }
}
