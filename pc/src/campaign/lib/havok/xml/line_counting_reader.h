// line_counting_reader.h -- hkLineCountingReader, which counts the lines that are read through it
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_XML_LINE_COUNTING_READER_H
#define CAMPAIGN_LIB_HAVOK_XML_LINE_COUNTING_READER_H

#include "../hk_streams.h"

// Reads from another reader and counts the ends of lines.
class hkLineCountingReader : public hkStreamReader {
public:
    hkLineCountingReader(hkStreamReader* reader);
    virtual ~hkLineCountingReader();
    virtual hkBool isGood();
    virtual int read(void* buffer, int numBytes);
    virtual hkBool canMark();
    virtual int setMark(int numBytes);
    virtual int returnToMark();

    hkStreamReader* m_reader;
    int m_numLines;
    int m_numLinesAtMark;
};

#endif // CAMPAIGN_LIB_HAVOK_XML_LINE_COUNTING_READER_H
