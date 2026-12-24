// name_table.h -- seven short lists of names, each with two numbers
//
// Every name is invented: the library keeps none.
#ifndef CAMPAIGN_LIB_D3DX_NAME_TABLE_H
#define CAMPAIGN_LIB_D3DX_NAME_TABLE_H

struct NameEntry {
    NameEntry(char *name, int reg, int registerCount, NameEntry *next)
    {
        Name = name;
        Register = reg;
        RegisterCount = registerCount;
        bSet = 0;
        Next = next;
    }
    ~NameEntry();                                                                   // 0x6889ec

    char *Name;
    int Register;
    int RegisterCount;
    int bSet;
    float Numbers[4];
    NameEntry *Next;
};

class CNameTable {
public:
    CNameTable()
    {
        for (unsigned int i = 0; i < 7; i++) {
            Entries[i] = 0;
        }
    }
    ~CNameTable();                                                                  // 0x688078
    int Add(const char *name, int reg, int registerCount);                          // 0x6880ec
    NameEntry *Find(const char *name);                                              // 0x686538
    void GetEntries(NameEntry **entries);                                           // 0x68656a

    NameEntry *Entries[7];
};

unsigned int HashEntryName(const char *name);                                       // 0x6864fc

#endif // CAMPAIGN_LIB_D3DX_NAME_TABLE_H
