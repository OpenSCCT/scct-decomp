// import_log.cpp -- the messages that the reader of Havok 1 .hke files collects
#include "import_log.h"

// Makes a copy of a text that is moved to the right by the depth of the section. The name is
// invented.
char* hkImportLog::makeLine(const char* text)
{
    int indent = m_depth * INDENT;
    int size = hkString::getLength(text) + indent + 1;
    char* line = (char*)hkMemoryInstance->allocate(size, HK_USE_IMPORT);
    for (int i = 0; i < indent; i++) {
        line[i] = ' ';
    }
    hkString::copy(line + indent, text);
    return line;
}

// Begins a section; the heading is "type : name". The name is invented.
void hkImportLog::enterSection(const char* type, const char* name)
{
    char heading[256];
    if (name && hkString::getLength(type) + hkString::getLength(name) <= 190) {
        hkString::sprintf(heading, "%s : %s", type, name);
    } else {
        hkString::sprintf(heading, "%s", type);
    }
    m_depth++;
    m_headings[m_depth] = makeLine(heading);
    m_isWritten[m_depth] = false;
}

// Ends a section and says whether it had messages. The name is invented.
hkBool hkImportLog::leaveSection()
{
    hkMemoryInstance->deallocate(m_headings[m_depth]);
    if (!m_isWritten[m_depth]) {
        m_depth--;
        return false;
    }
    m_depth--;
    if (m_depth >= 0) {
        m_isWritten[m_depth] = true;
    }
    return true;
}

// Adds a message, after those headings above it that are not written yet. The name is invented.
void hkImportLog::addMessage(const char* text)
{
    for (int i = 0; i <= m_depth; i++) {
        if (!m_isWritten[i]) {
            m_lines.pushBack(hkString::duplicate(m_headings[i]));
            m_isWritten[i] = true;
        }
    }
    m_depth++;
    m_lines.pushBack(makeLine(text));
    m_depth--;
}

// Constructor: no section, no messages. The name is invented.
hkImportLog::hkImportLog()
{
    m_depth = -1;
}

// Destructor: frees the messages. The name is invented.
hkImportLog::~hkImportLog()
{
    for (char** line = m_lines.begin(); line < m_lines.end(); line++) {
        hkMemoryInstance->deallocate(*line);
    }
    m_lines.clear();
}
