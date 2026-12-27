// import_stream.cpp -- reads the values of a Havok 1 .hke file, which is text or binary
//
// The names of the functions are invented.
#include "import_stream.h"

// Reads a character.
hkImportStream& hkImportStream::operator>>(char& value)
{
    switch (m_format) {
    case TEXT:
        *m_stream >> value;
        break;
    case BINARY:
        m_stream->read(&value, sizeof(value));
        break;
    }
    return *this;
}

// Reads a byte.
hkImportStream& hkImportStream::operator>>(unsigned char& value)
{
    switch (m_format) {
    case TEXT:
        *m_stream >> (char&)value;
        break;
    case BINARY:
        m_stream->read(&value, sizeof(value));
        break;
    }
    return *this;
}

// Reads an integer.
hkImportStream& hkImportStream::operator>>(int& value)
{
    switch (m_format) {
    case TEXT:
        *m_stream >> value;
        break;
    case BINARY:
        m_stream->read(&value, sizeof(value));
        break;
    }
    return *this;
}

// Reads a number.
hkImportStream& hkImportStream::operator>>(float& value)
{
    switch (m_format) {
    case TEXT:
        *m_stream >> value;
        break;
    case BINARY:
        m_stream->read(&value, sizeof(value));
        break;
    }
    return *this;
}

// Reads an unsigned integer; the file holds an integer.
hkImportStream& hkImportStream::operator>>(unsigned int& value)
{
    int fileValue;
    *this >> fileValue;
    value = fileValue;
    return *this;
}

// Reads a short integer; the file holds an integer.
hkImportStream& hkImportStream::operator>>(short& value)
{
    int fileValue;
    *this >> fileValue;
    value = (short)fileValue;
    return *this;
}

// Reads an unsigned short integer; the file holds an integer.
hkImportStream& hkImportStream::operator>>(unsigned short& value)
{
    int fileValue;
    *this >> fileValue;
    value = (unsigned short)fileValue;
    return *this;
}

// Reads a long integer; the file holds an integer.
hkImportStream& hkImportStream::operator>>(long& value)
{
    int fileValue;
    *this >> fileValue;
    value = fileValue;
    return *this;
}

// Reads an unsigned long integer; the file holds an integer.
hkImportStream& hkImportStream::operator>>(unsigned long& value)
{
    int fileValue;
    *this >> fileValue;
    value = fileValue;
    return *this;
}

// Reads a number of double precision; the file holds single precision.
hkImportStream& hkImportStream::operator>>(double& value)
{
    float fileValue;
    *this >> fileValue;
    value = fileValue;
    return *this;
}

// Constructor over an open stream. The first byte of the file says how the file is written.
hkImportStream::hkImportStream(hkInStream* stream) : hkImportStreamBase(TEXT)
{
    m_ownsStream = false;
    m_stream = stream;
    char format;
    m_stream->read(&format, 1);
    switch (format) {
    case 'A':
        m_format = TEXT;
        break;
    case 'B':
        m_format = BINARY;
        break;
    default:
        hkImportError("Unknown stream/file type (neither Ascii nor Bin?)");
        break;
    }
}

// Destructor.
hkImportStream::~hkImportStream()
{
    if (m_stream && m_ownsStream) {
        delete m_stream;
    }
}

// Reads a word into a character array. A text file has another sign in place of blanks.
hkImportStream& hkImportStream::operator>>(char* text)
{
    switch (m_format) {
    case TEXT: {
        hkString word;
        *m_stream >> word;
        hkString::copy(text, word.getText(), word.getLength() + 1);
        restoreBlanks(text);
        break;
    }
    case BINARY:
        m_stream->getLine(text, 0xffff, 0);
        break;
    }
    return *this;
}

// Reads three coordinates.
hkImportStream& hkImportStream::operator>>(hkVector4& value)
{
    *this >> value.x >> value.y >> value.z;
    value.w = 0.0f;
    return *this;
}

// Reads a rotation: the file holds an angle and an axis.
hkImportStream& hkImportStream::operator>>(hkQuaternion& value)
{
    hkReal angle;
    hkVector4 axis;
    *this >> angle >> axis.x >> axis.y >> axis.z;
    if (fabs(angle) < 1e-5f || (hkReal)sqrt(axis.x * axis.x + axis.z * axis.z
        + axis.y * axis.y) < 0.01f) {
        angle = 0.0f;
        axis.set(1.0f, 0.0f, 0.0f);
    }
    value = hkQuaternion(axis, angle);
    return *this;
}

// Reads a word that structures the file.
hkImportStream& hkImportStream::operator>>(hkImportToken& value)
{
    unsigned int number;
    switch (m_format) {
    case TEXT: {
        hkString word;
        *m_stream >> word;
        hkString::copy(m_word, word.getText(), sizeof(m_word));
        m_word[sizeof(m_word) - 1] = 0;
        value.set(m_word);
        break;
    }
    case BINARY: {
        m_stream->read(&number, sizeof(number));
        if (number == MARKER_NUMBER) {
            unsigned int hash;
            *this >> (int&)hash;
            value.set(hash);
            value.setMarker(true);
        } else {
            value.set(number);
            value.setMarker(false);
        }
        break;
    }
    }
    return *this;
}

// Reads a word and reports a mistake when it is not the expected one.
void hkImportStream::expect(const hkImportToken& token)
{
    hkImportToken found;
    *this >> found;
    if (found != token) {
        char message[500];
        if (token.getText() && found.getText()) {
            hkString::sprintf(message, "UNEXPECTED TOKEN. Token \"%s\" was expected, "
                                       "but \"%s\" was found",
                token.getText(), found.getText());
        } else {
            hkString::sprintf(message, "UNEXPECTED TOKEN");
        }
        hkImportError(hkString::duplicate(message));
    }
}

// Reads a truth value; a text file holds the word TRUE for true.
hkImportStream& hkImportStream::operator>>(hkBool& value)
{
    switch (m_format) {
    case TEXT: {
        hkString word;
        *m_stream >> word;
        value = hkString::compare(word.getText(), "TRUE") == 0;
        break;
    }
    case BINARY: {
        char fileValue;
        *m_stream >> fileValue;
        value = fileValue != 0;
        break;
    }
    }
    return *this;
}

// Reads on until a marker is behind the reading position. Returns how much was passed over, or -1
// at the end.
int hkImportStream::skipPast(const hkImportToken& token)
{
    int count = 0;
    switch (m_format) {
    case TEXT: {
        hkImportToken found;
        while (m_stream->isGood()) {
            *this >> found;
            if (found == token) {
                return count;
            }
            count++;
        }
        break;
    }
    case BINARY: {
        unsigned int number = MARKER_NUMBER;
        unsigned int hash = token.getHash();
        char wanted[8];
        hkString::copyMemory(wanted, &number, sizeof(number));
        hkString::copyMemory(wanted + 4, &hash, sizeof(hash));
        int numSkipped = 0;
        do {
            char c;
            *m_stream >> c;
            if (c == wanted[count]) {
                count++;
                if (count == 8) {
                    return numSkipped;
                }
            } else {
                numSkipped += count;
                count = 0;
                numSkipped++;
            }
        } while (m_stream->isGood());
        break;
    }
    }
    return -1;
}

// Reads on until a word that is not a marker is behind the reading position. Returns how much was
// passed over, or -1 at the end.
int hkImportStream::skipPastPlain(const hkImportToken& token)
{
    int count = 0;
    switch (m_format) {
    case TEXT: {
        hkImportToken found;
        while (m_stream->isGood()) {
            *this >> found;
            if (found == token) {
                return count;
            }
            count++;
        }
        break;
    }
    case BINARY: {
        unsigned int hash = token.getHash();
        char wanted[8];
        hkString::copyMemory(wanted, &hash, sizeof(hash));
        int numSkipped = 0;
        do {
            char c;
            *m_stream >> c;
            if (c == wanted[count]) {
                count++;
                if (count == 4) {
                    return numSkipped;
                }
            } else {
                numSkipped += count;
                count = 0;
                numSkipped++;
            }
        } while (m_stream->isGood());
        break;
    }
    }
    return -1;
}

// Constructor over a file, which the new object closes.
hkImportStream::hkImportStream(const char* fileName) : hkImportStreamBase(TEXT), m_ownsStream(true)
{
    m_stream = new hkInStream(fileName);
    if (!m_stream->isGood()) {
        char message[1024];
        hkString::sprintf(message, "Unable to open file : %s", fileName);
        hkImportError(message);
        delete m_stream;
        m_stream = 0;
        return;
    }
    char format;
    m_stream->read(&format, 1);
    switch (format) {
    case 'A':
        m_format = TEXT;
        break;
    case 'B':
        m_format = BINARY;
        break;
    default:
        hkImportError("Unknown stream/file type (neither Ascii nor Bin?)");
        break;
    }
}
