// import_log.h -- the messages that the reader of Havok 1 .hke files collects
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_LOG_H
#define CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_LOG_H

#include "../hk_array.h"
#include "../text_string.h"

// Collects messages, each below the headings of the sections of the file in which it arose.
class hkImportLog {
public:
    enum { MAX_DEPTH = 12, INDENT = 3 };

    hkImportLog();
    ~hkImportLog();

    void enterSection(const char* type, const char* name);
    hkBool leaveSection();
    void addMessage(const char* text);

private:
    char* makeLine(const char* text);

    int m_depth;
    hkArray<char*> m_lines;
    hkBool m_isWritten[MAX_DEPTH];
    char* m_headings[MAX_DEPTH];
};

#endif // CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_LOG_H
