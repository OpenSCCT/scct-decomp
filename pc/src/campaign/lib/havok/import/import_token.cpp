// import_token.cpp -- the words that structure a Havok 1 .hke file
//
// The names of the functions are invented.
#include "import_token.h"

// The text of the word, or null when only the hash value is known.
const char* hkImportToken::getText() const
{
    return m_text;
}

// The hash value of the word.
unsigned int hkImportToken::getHash() const
{
    return m_hash;
}

// Says whether the word is a marker.
void hkImportToken::setMarker(hkBool isMarker)
{
    m_isMarker = isMarker;
}

// Whether the word is a marker.
hkBool hkImportToken::isMarker() const
{
    return m_isMarker;
}

// Whether both are the same word.
hkBool hkImportToken::operator==(const hkImportToken& other) const
{
    return m_hash == other.m_hash;
}

// Whether both are different words.
hkBool hkImportToken::operator!=(const hkImportToken& other) const
{
    return other.m_hash != m_hash;
}

// Whether both have the same text.
hkBool hkImportToken::hasTextOf(const hkImportToken& other) const
{
    return hkString::compare(m_text, other.m_text) == 0;
}

// Whether the word has this text.
hkBool hkImportToken::hasText(const char* text) const
{
    return hkString::compare(m_text, text) == 0;
}

// The number of the word's text in a table of s_hashRange entries.
unsigned int hkImportToken::getHash(const char* text) const
{
    unsigned int hash = 0;
    while (*text) {
        hash = (hash << 4) + *text;
        text++;
        unsigned int high = hash & 0xf0000000;
        if (high) {
            hash ^= high >> 24;
        }
        hash &= ~high;
    }
    return hash % s_hashRange;
}

// Constructor of a word that is not known yet.
hkImportToken::hkImportToken()
{
    m_text = 0;
}

// Constructor from a text.
hkImportToken::hkImportToken(const char* text, Kind kind)
{
    m_text = hkString::duplicate(text);
    m_hash = getHash(text);
    m_isMarker = kind == MARKER;
}

// Constructor from a hash value.
hkImportToken::hkImportToken(unsigned int hash, Kind kind)
{
    m_hash = hash;
    m_text = 0;
    m_isMarker = kind == MARKER;
}

// Destructor.
hkImportToken::~hkImportToken()
{
    if (m_text) {
        hkMemoryInstance->deallocate(m_text);
    }
}

// Takes a new text.
void hkImportToken::set(const char* text)
{
    if (m_text) {
        hkMemoryInstance->deallocate(m_text);
    }
    m_text = hkString::duplicate(text);
    m_hash = getHash(text);
}

// Takes a new hash value; the text is not known then.
void hkImportToken::set(unsigned int hash)
{
    if (m_text) {
        hkMemoryInstance->deallocate(m_text);
        m_text = 0;
    }
    m_hash = hash;
}

// Assignment: the text is copied.
hkImportToken& hkImportToken::operator=(const hkImportToken& other)
{
    m_isMarker = other.m_isMarker;
    if (m_text) {
        hkMemoryInstance->deallocate(m_text);
    }
    m_text = hkString::duplicate(other.m_text);
    m_hash = other.m_hash;
    return *this;
}

// Whether the word is the one with this text.
hkBool hkImportToken::operator==(const char* text) const
{
    return m_hash == getHash(text);
}

// Whether the word is another one than that with this text.
hkBool hkImportToken::operator!=(const char* text) const
{
    return m_hash != getHash(text);
}
