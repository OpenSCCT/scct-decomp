// import_token.h -- the words that structure a Havok 1 .hke file
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_TOKEN_H
#define CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_TOKEN_H

#include "../text_string.h"

// A word of a file with its hash value. A binary file holds the hash value only, so two words are
// equal when their hash values are. A marker (such as BEGIN_WORLD) follows a fixed number in a
// binary file.
class hkImportToken {
public:
    enum Kind { PLAIN, MARKER };

    hkImportToken();
    hkImportToken(const char* text, Kind kind);
    hkImportToken(unsigned int hash, Kind kind);
    ~hkImportToken();

    const char* getText() const;
    unsigned int getHash() const;
    void setMarker(hkBool isMarker);
    hkBool isMarker() const;

    hkBool operator==(const hkImportToken& other) const;
    hkBool operator!=(const hkImportToken& other) const;
    hkBool hasTextOf(const hkImportToken& other) const;
    hkBool hasText(const char* text) const;
    void set(const char* text);
    void set(unsigned int hash);
    hkImportToken& operator=(const hkImportToken& other);
    hkBool operator==(const char* text) const;
    hkBool operator!=(const char* text) const;

    unsigned int getHash(const char* text) const;

    static unsigned int s_hashRange; // 0x111cf4d4

private:
    char* m_text;
    unsigned int m_hash;
    hkBool m_isMarker;
};

#endif // CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_TOKEN_H
