// import_object.cpp -- the base of everything that a Havok 1 .hke file holds, and what the reader
// does after mistakes
//
// The names of the functions are invented.
#include "../hk_error.h"
#include "import_object.h"

// Makes a name from the type and a number.
void hkImportObject::makeName()
{
    char name[200];
    hkString::sprintf(name, "%s_%d", getTypeName(), getCount());
    m_name = hkString::duplicate(name);
}

// Reads on until a marker with this text is behind the reading position.
int hkImportStream::skipPast(const char* text)
{
    return skipPast(hkImportToken(text, hkImportToken::MARKER));
}

// Reads on until this word is behind the reading position.
int hkImportStream::skipPastPlain(const char* text)
{
    return skipPastPlain(hkImportToken(text, hkImportToken::PLAIN));
}

// Constructor.
hkImportObject::hkImportObject()
{
}

// Destructor.
hkImportObject::~hkImportObject()
{
    if (m_name) {
        hkMemoryInstance->deallocate(m_name);
    }
}

// Takes a copy of a name.
void hkImportObject::setName(const char* name)
{
    if (m_name) {
        hkMemoryInstance->deallocate(m_name);
    }
    m_name = hkString::duplicate(name);
}

// Reports a mistake in the file.
void hkImportError(const char* text)
{
    hkErrorHandlerInstance->getStream()->printf("%s\n", text);
}

// Leaves out the rest of a section that the reader does not understand.
void hkImportObject::skipSection(
    const char* reason, hkImportStream& stream, const char* endToken, hkImportLog& log,
        hkBool isMarker)
{
    char message[200];
    log.addMessage(reason);
    int numSkipped = isMarker ? stream.skipPast(endToken) : stream.skipPastPlain(endToken);
    if (numSkipped == -1) {
        hkString::sprintf(message, "Couldn't recover from error: %s was not found", endToken);
        log.addMessage(message);
        hkImportError(hkString::duplicate(message));
    } else {
        hkString::sprintf(message, "%d lines/bytes jumped", numSkipped);
        log.addMessage(message);
    }
}

// The name with another sign in place of blanks.
hkString hkImportObject::getName() const
{
    hkString name(getNameText());
    hkString result = name.replace(' ', '_', hkString::REPLACE_ALL);
    return result;
}
