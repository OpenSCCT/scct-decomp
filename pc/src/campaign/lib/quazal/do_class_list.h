// do_class_list.h -- the table of all classes of duplicated objects
#ifndef CAMPAIGN_QUAZAL_DO_CLASS_LIST_H
#define CAMPAIGN_QUAZAL_DO_CLASS_LIST_H

#include "do_class.h"

namespace Quazal {

// DOClassesTable.cpp names the class. The members' names are invented.
class DOClassesTable : public RootObject {
public:
    enum { GROWTH = 0x80 };

    DOClassesTable();                                                                   // 0x4b3b00
    ~DOClassesTable() { Clear(); }                                                      // 0x4b3b70

    void Clear();                                                                       // 0x4b3b10
    unsigned int GetCount() const;                                                      // 0x4b3b90
    unsigned int GetHighest() const;                                                    // 0x4b3bb0
    void Set(unsigned int id, DOClass *description);                                    // 0x4b3be0
    DOClass *Get(unsigned int id) const;                                                // 0x4b3c90
    void CreateIDGenerators();                                                          // 0x4b3ce0

    // GetSize, GetAt -- the entries of the table, some of them empty. The names are invented.
    unsigned int GetSize() const { return m_size; }
    DOClass *GetAt(unsigned int index) const { return m_classes[index]; }               // 0x47fe60

    // GetInstance -- the table, which is made at the first use.
    static DOClassesTable *GetInstance()                                                // 0x47fe20
    {
        if (s_pInstance == 0) {
            s_pInstance = new (L"..\\ObjDup/DOClassesTable.h", 0x24) DOClassesTable;
        }
        return s_pInstance;
    }

private:
    unsigned int m_size;            // +0x00
    DOClass **m_classes;            // +0x04

    static DOClassesTable *s_pInstance;     // 0x1131b198
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_DO_CLASS_LIST_H
