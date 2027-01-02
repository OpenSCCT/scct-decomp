// sync_sim_journal.cpp -- the file in which a synchronised simulation keeps what has happened
#include <string.h>
#include "sync_sim_journal.h"
#include "library_version.h"

namespace Quazal {

// Compares a text with narrow characters. The operator of the class takes wide ones only.
inline bool operator!=(const String &text, const char *other)
{
    String otherText(other);
    return (text == otherText) == false;
}

// Whether the header belongs to this journal: an empty name fits every file. The name is invented.
bool SyncSimJournal::IsHeaderValid() const
{
    if (m_name != L"") {
        if (m_name != m_header.m_name) {
            return false;
        }
    }
    return m_version == m_header.m_version ? true : false;
}

// Writes the header to a message. The name is invented.
void SyncSimJournal::WriteHeaderTo(Message &message)
{
    WriteHeader(message, m_header);
}

// Reads the header from a message. The name is invented.
void SyncSimJournal::ReadHeaderFrom(Message &message)
{
    ReadHeader(message, m_header);
}

// Writes what a derived journal keeps behind the header: nothing here. The name is invented.
void SyncSimJournal::WriteUserHeader(Message &message)
{
}

// Reads what a derived journal keeps behind the header: nothing here. The name is invented.
void SyncSimJournal::ReadUserHeader(Message &message)
{
}

// Reads the header from the file. Returns whether it belongs to this journal. The name is invented.
bool SyncSimJournal::LoadHeader()
{
    if (m_file && m_file->GetSize() >= m_headerSize) {
        Message message;
        message.GetBuffer()->Resize(m_headerSize);
        m_file->Read(0, m_headerSize, message.GetBuffer()->GetData());
        message.GetBuffer()->SetSize(m_headerSize);
        ReadHeader(message, m_header);
        if (!IsHeaderValid()) {
            return false;
        }
        ReadUserHeader(message);
        return true;
    }
    return false;
}

// Makes the texts a trace would print; the trace itself is not in this build. The name is invented.
void SyncSimJournal::Trace(unsigned int level)
{
    String libraryName(m_header.m_libraryName);
    String name(m_header.m_name);
    String description(m_header.m_description);
}

// Copies a text into an array of narrow characters. The name is invented.
void CopyText(const String &text, char *buffer, unsigned int capacity)
{
    char *copy = 0;
    text.CopyTo(&copy);
    strncpy(buffer, copy, capacity);
    text.ReleaseCopy(copy);
}

// Saves the header when it is that of this journal and closes the file. The name is invented.
bool SyncSimJournal::Close()
{
    if (!m_file) {
        return false;
    }
    if (IsHeaderValid()) {
        SaveHeader();
    }
    bool isClosed = m_storage->Close(m_file);
    m_file = 0;
    return isClosed;
}

// Sets the description in the header. The name is invented.
void SyncSimJournal::SetDescription(const String &description)
{
    CopyText(description, m_header.m_description, sizeof(m_header.m_description));
}

// Makes a journal without a file. The name is invented.
SyncSimJournal::SyncSimJournal(const String &name, JournalStorage *storage)
{
    m_storage = storage;
    m_file = 0;
    m_name = name;
    CopyText(m_name, m_header.m_name, sizeof(m_header.m_name));
    m_version = 1;
    m_header.m_version = 1;
    SetDescription(L"");
    LibraryVersion version;
    String libraryName(version.GetName());
    CopyText(libraryName, m_header.m_libraryName, sizeof(m_header.m_libraryName));
    m_header.m_libraryVersion = version.GetVersion();
    m_header.m_libraryBuild = version.GetBuild();
    m_header.unk_210 = 0;
    m_position = 0;
    m_contentSize = 0;
    UpdateHeaderSize();
    Message message;
    JournalEntryHeader entryHeader;
    WriteEntryHeader(message, entryHeader);
    m_entryHeaderSize = message.GetBuffer()->GetSize();
}

// Closes the file. The name is invented.
SyncSimJournal::~SyncSimJournal()
{
    Close();
}

// Opens a file that exists. Returns whether there is one. The name is invented.
bool SyncSimJournal::OpenExisting(const String &name)
{
    Close();
    m_file = m_storage->Open(name);
    if (!m_file) {
        return false;
    }
    if (m_file->GetSize() < m_headerSize) {
        m_contentSize = 0;
    } else {
        m_contentSize = m_file->GetSize() - m_headerSize;
    }
    m_position = 0;
    return true;
}

// Takes over the numbers of another entry header. The class is invented.
JournalEntryHeader &JournalEntryHeader::operator=(const JournalEntryHeader &other)
{
    unk_04 = other.unk_04;
    unk_08 = other.unk_08;
    unk_0c = other.unk_0c;
    return *this;
}

// Whether two entry headers are the same. The class is invented.
bool JournalEntryHeader::operator==(const JournalEntryHeader &other) const
{
    if (unk_04 != other.unk_04) {
        return false;
    }
    if (unk_08 != other.unk_08) {
        return false;
    } else {
        return unk_0c == other.unk_0c ? true : false;
    }
}

// Takes over the texts and numbers of another header. The class is invented.
JournalHeader &JournalHeader::operator=(const JournalHeader &other)
{
    int i;
    for (i = 0; i < 0x80; i++) {
        m_name[i] = other.m_name[i];
    }
    for (i = 0; i < 0x80; i++) {
        m_description[i] = other.m_description[i];
    }
    m_version = other.m_version;
    for (i = 0; i < 0x100; i++) {
        m_libraryName[i] = other.m_libraryName[i];
    }
    m_libraryVersion = other.m_libraryVersion;
    m_libraryBuild = other.m_libraryBuild;
    unk_210 = other.unk_210;
    return *this;
}

// Whether two headers are the same. The class is invented.
bool JournalHeader::operator==(const JournalHeader &other) const
{
    int i;
    for (i = 0; i < 0x80; i++) {
        if (m_name[i] != other.m_name[i]) {
            return false;
        }
    }
    for (i = 0; i < 0x80; i++) {
        if (m_description[i] != other.m_description[i]) {
            return false;
        }
    }
    if (m_version != other.m_version) {
        return false;
    }
    for (i = 0; i < 0x100; i++) {
        if (m_libraryName[i] != other.m_libraryName[i]) {
            return false;
        }
    }
    if (m_libraryVersion == other.m_libraryVersion && m_libraryBuild == other.m_libraryBuild) {
        return unk_210 == other.unk_210 ? true : false;
    }
    return false;
}

// Writes one byte of a text. The name is invented.
void WriteCharacter(Message &message, const unsigned char &value)
{
    message << value;
}

// Reads the header of a journal from a message. The name is invented.
void ReadHeader(Message &message, JournalHeader &header)
{
    unsigned int i;
    for (i = 0; i < sizeof(header.m_name); i++) {
        message >> header.m_name[i];
    }
    for (i = 0; i < sizeof(header.m_description); i++) {
        message >> header.m_description[i];
    }
    message >> header.m_version;
    for (i = 0; i < sizeof(header.m_libraryName); i++) {
        message >> header.m_libraryName[i];
    }
    message >> header.m_libraryVersion;
    message >> header.m_libraryBuild;
    message >> header.unk_210;
}

} // namespace Quazal
