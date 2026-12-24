// import_stream_base.cpp -- what the readers and writers of Havok 1 .hke files have in common
//
// The names of the functions are invented.
#include "import_stream.h"

// Puts blanks back where hideBlanks wrote another sign.
void hkImportStreamBase::restoreBlanks(char* text)
{
    while (*text) {
        if (*text == '\x80') {
            *text = ' ';
        }
        text++;
    }
}

// Writes another sign in place of blanks, in a copy.
char* hkImportStreamBase::hideBlanks(const char* text)
{
    char* copy = hkString::duplicate(text);
    for (unsigned char* c = (unsigned char*)copy; *c; c++) {
        if (*c < '!') {
            *c = 0x80;
        }
    }
    return copy;
}

// Constructor.
hkImportStreamBase::hkImportStreamBase(char format)
{
    m_format = format;
    m_version = 2000;
}
