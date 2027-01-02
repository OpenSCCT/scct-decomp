// real_reading.cpp -- how a number with a fraction is read from text
//
// The names are invented. skipSpaces and the two tests are those of in_stream.cpp.
#include <stdlib.h>
#include "../hk_streams.h"

static __forceinline bool isSpace(char c)
{
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

static __forceinline bool isDigit(char c)
{
    return c >= '0' && c <= '9';
}

// Goes on to the next thing that is no space.
static void skipSpaces(hkStreamReader* reader)
{
    char text[64];
    reader->setMark(sizeof(text));
    int numRead = reader->read(text, sizeof(text));
    while (numRead != 0) {
        for (int i = 0; i < numRead; ++i) {
            if (!isSpace(text[i])) {
                reader->returnToMark();
                reader->skip(i);
                return;
            }
        }
        reader->setMark(sizeof(text));
        numRead = reader->read(text, sizeof(text));
    }
}

// Reads a number with a fraction.
static hkReal readReal(hkStreamReader* reader)
{
    char text[256];
    skipSpaces(reader);
    int length = 0;
    reader->setMark(sizeof(text) - 1);
    int numRead = reader->read(text, sizeof(text) - 1);
    if (numRead != 0
        && (isDigit(text[0]) || text[0] == '+' || text[0] == '-' || text[0] == '.' || text[0] == ',')) {
        length = 1;
        while (length < numRead
               && (isDigit(text[length]) || text[length] == '+' || text[length] == '-' || text[length] == 'E'
                   || text[length] == 'e' || text[length] == '.' || text[length] == ',')) {
            ++length;
        }
    }
    reader->returnToMark();
    reader->skip(length);
    text[length] = 0;
    if (length > 0) {
        return (hkReal)atof(text);
    }
    return -1.0f;
}

// Scaffolding: the callers are the operators of hkInStream in in_stream.cpp. Without callers here the compiler drops the
// function.
void hkReadReals(hkStreamReader* reader, hkReal& value, double& longValue)
{
    value = readReal(reader);
    longValue = readReal(reader);
}
