// name_table.cpp -- the lists of register names of a shader fragment
//
// Every name is invented: the library keeps none.
#include <ctype.h>
#include <stddef.h>
#include <string.h>

#include "buffer.h"
#include "name_table.h"

extern "C" __declspec(dllimport) int __stdcall lstrcmpiA(const char *first, const char *second);

// Says in which of the seven lists a name belongs. Invented name.
unsigned int HashEntryName(const char *name)
{
    unsigned int hash = 0;
    if (name && *name) {
        for (; *name; name++) {
            hash = hash * 19 + toupper(*name);
        }
        return hash % 7;
    }
    return 0;
}

// Finds a name; capital and small letters are the same. Invented name.
NameEntry *CNameTable::Find(const char *name)
{
    for (NameEntry *entry = Entries[HashEntryName(name)]; entry; entry = entry->Next) {
        if (!lstrcmpiA(entry->Name, name)) {
            return entry;
        }
    }
    return NULL;
}

// Lists all entries in an array. Invented name.
void CNameTable::GetEntries(NameEntry **entries)
{
    unsigned int count = 0;
    for (unsigned int i = 0; i < 7; i++) {
        for (NameEntry *entry = Entries[i]; entry; entry = entry->Next) {
            entries[count++] = entry;
        }
    }
}

// Deletes the lists. Invented name.
CNameTable::~CNameTable()
{
    for (unsigned int i = 0; i < 7; i++) {
        delete Entries[i];
    }
}

// Adds a copy of a name in front of its list. Invented name.
int CNameTable::Add(const char *name, int reg, int registerCount)
{
    unsigned int hash = HashEntryName(name);
    unsigned int size = strlen(name) + 1;
    char *copy = new char[size];
    if (!copy) {
        return E_OUTOFMEMORY;
    }
    memcpy(copy, name, size);
    NameEntry *entry = new NameEntry(copy, reg, registerCount, Entries[hash]);
    if (!entry) {
        return E_OUTOFMEMORY;
    }
    Entries[hash] = entry;
    return S_OK;
}

// Deletes the name and the entries that follow. Invented name.
NameEntry::~NameEntry()
{
    delete Name;
    delete Next;
}
