// sync_sim_journal.h -- the file in which a synchronised simulation keeps what has happened
//
// SyncSim.cpp makes the object (0x4f26c0). All names in this file are invented.
#ifndef CAMPAIGN_QUAZAL_SYNC_SIM_JOURNAL_H
#define CAMPAIGN_QUAZAL_SYNC_SIM_JOURNAL_H

#include "message.h"
#include "quazal_string.h"
#include "root_object.h"

namespace Quazal {

// An open file of a journal.
class JournalFile {
public:
    virtual void unk_00();
    virtual unsigned int GetSize();
    virtual void unk_08();
    virtual unsigned int Read(unsigned int position, unsigned int size, void *data);
    virtual unsigned int Write(unsigned int position, unsigned int size, const void *data);
};

// Opens and closes the files.
class JournalStorage {
public:
    virtual void unk_00();
    virtual JournalFile *Create(const String &name);
    virtual JournalFile *Open(const String &name);
    virtual bool Close(JournalFile *file);
};

// The base of what a journal writes (table at 0x111496a0).
class JournalItem {
public:
    virtual ~JournalItem() {}
};

// Stands in front of each entry (table at 0x111496ac).
class JournalEntryHeader : public JournalItem {
public:
    JournalEntryHeader &operator=(const JournalEntryHeader &other);
    bool operator==(const JournalEntryHeader &other) const;

    unsigned int unk_04;
    unsigned int unk_08;
    unsigned int unk_0c;
};

// Stands at the start of the file (table at 0x111496a8).
class JournalHeader : public JournalItem {
public:
    JournalHeader &operator=(const JournalHeader &other);
    bool operator==(const JournalHeader &other) const;

    char m_name[0x80];              // +0x04
    char m_description[0x80];       // +0x84
    unsigned int m_version;         // +0x104
    char m_libraryName[0x100];      // +0x108
    unsigned int m_libraryVersion;  // +0x208
    unsigned int m_libraryBuild;    // +0x20c
    unsigned int unk_210;           // +0x210
};

void WriteEntryHeader(Message &message, const JournalEntryHeader &header);      // 0x4fb400
void WriteHeader(Message &message, const JournalHeader &header);                // 0x4fb5e0
void ReadHeader(Message &message, JournalHeader &header);                       // 0x4fb690

// The journal (table at 0x111496b0).
class SyncSimJournal : public RootObject {
public:
    SyncSimJournal(const String &name, JournalStorage *storage);
    virtual ~SyncSimJournal();
    virtual void Trace(unsigned int level);
    virtual void WriteUserHeader(Message &message);     // 0x4fad30
    virtual void ReadUserHeader(Message &message);      // 0x4fad40

    bool IsHeaderValid() const;
    void WriteHeaderTo(Message &message);
    void ReadHeaderFrom(Message &message);
    void UpdateHeaderSize();                            // 0x4fad50
    bool LoadHeader();
    bool SaveHeader();                                  // 0x4fae70
    bool Close();
    bool OpenExisting(const String &name);
    void SetDescription(const String &description);

private:
    String m_name;                  // +0x04
    unsigned int m_version;         // +0x08
    JournalStorage *m_storage;      // +0x0c
    JournalFile *m_file;            // +0x10
    JournalHeader m_header;         // +0x14
    unsigned int m_headerSize;      // +0x228
    unsigned int m_entryHeaderSize; // +0x22c
    unsigned int m_position;        // +0x230
    unsigned int m_contentSize;     // +0x234
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_SYNC_SIM_JOURNAL_H
