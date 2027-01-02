// line_counting_reader.cpp -- hkLineCountingReader, which counts the lines that are read through it

#include "line_counting_reader.h"

// hkLineCountingReader::read
int hkLineCountingReader::read(void* buffer, int numBytes)
{
    int numRead = m_reader->read(buffer, numBytes);
    for (int i = 0; i < numRead; ++i) {
        m_numLines += static_cast<const char*>(buffer)[i] == '\n';
    }
    return numRead;
}

// hkLineCountingReader::isGood
hkBool hkLineCountingReader::isGood()
{
    return m_reader->isGood();
}

// hkLineCountingReader::canMark
hkBool hkLineCountingReader::canMark()
{
    return m_reader->canMark();
}

// hkLineCountingReader::setMark
int hkLineCountingReader::setMark(int numBytes)
{
    int result = m_reader->setMark(numBytes);
    if (result == HK_STREAM_OK) {
        m_numLinesAtMark = m_numLines;
    }
    return result;
}

// hkLineCountingReader::returnToMark
int hkLineCountingReader::returnToMark()
{
    int result = m_reader->returnToMark();
    if (result == HK_STREAM_OK) {
        m_numLines = m_numLinesAtMark;
    }
    return result;
}

// hkLineCountingReader::~hkLineCountingReader
hkLineCountingReader::~hkLineCountingReader()
{
    m_reader->removeReference();
}

// hkLineCountingReader::hkLineCountingReader
hkLineCountingReader::hkLineCountingReader(hkStreamReader* reader)
    : m_reader(reader), m_numLines(0), m_numLinesAtMark(0)
{
    m_reader->addReference();
}
