// import_stream.h -- reads the values of a Havok 1 .hke file, which is text or binary
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_STREAM_H
#define CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_STREAM_H

#include "../hk_math.h"
#include "../hk_streams.h"
#include "import_token.h"

// What the readers and writers of .hke files have in common.
class hkImportStreamBase : public hkBaseObject {
public:
    enum { TEXT = 0, BINARY = 1 };

    hkImportStreamBase(char format);
    virtual ~hkImportStreamBase() {}

    void restoreBlanks(char* text);
    char* hideBlanks(const char* text);

    int getVersion() const { return m_version; }
    void setVersion(int version) { m_version = version; }

    int m_version;
    char m_format;
};

// Reads the values of a file.
class hkImportStream : public hkImportStreamBase {
public:
    HK_COUNTED_ALLOCATION(HK_USE_IMPORT)

    hkImportStream(hkInStream* stream);
    hkImportStream(const char* fileName);
    virtual ~hkImportStream();

    hkImportStream& operator>>(char& value);
    hkImportStream& operator>>(unsigned char& value);
    hkImportStream& operator>>(int& value);
    hkImportStream& operator>>(float& value);
    hkImportStream& operator>>(unsigned int& value);
    hkImportStream& operator>>(short& value);
    hkImportStream& operator>>(unsigned short& value);
    hkImportStream& operator>>(long& value);
    hkImportStream& operator>>(unsigned long& value);
    hkImportStream& operator>>(double& value);
    hkImportStream& operator>>(char* text);
    hkImportStream& operator>>(hkVector4& value);
    hkImportStream& operator>>(hkQuaternion& value);
    hkImportStream& operator>>(hkImportToken& value);
    hkImportStream& operator>>(hkBool& value);

    void expect(const hkImportToken& token);
    __forceinline void expect(const char* text)
    {
        hkImportToken token(text, hkImportToken::PLAIN);
        expect(token);
    }
    int skipPast(const hkImportToken& token);
    int skipPastPlain(const hkImportToken& token);
    int skipPast(const char* text);
    int skipPastPlain(const char* text);

private:
    enum { MARKER_NUMBER = 0x12abcdef };

    char m_word[100];
    hkBool m_ownsStream;
    hkInStream* m_stream;
};

// Reports a mistake in the file.
void hkImportError(const char* text);

#endif // CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_STREAM_H
