// class_record.cpp -- the construction record of a class description
//
// The names are invented.
#include "hk_array.h"
#include "hk_serializable.h"

// VIEW: the constructor of hkClassCinfo, to be joined with hk_serializable.h.
struct hkEmptyClassCinfo : public hkClassCinfo {
    hkEmptyClassCinfo()
    {
        m_name = 0;
        m_cinfoFunctions = 0;
        m_parent = 0;
        m_sizeCinfo = 0;
        m_declaredEnums = 0;
        m_numDeclaredEnums = 0;
        m_declaredMembers = 0;
        m_numDeclaredMembers = 0;
    }
};

// Makes an empty construction record at the place given.
void hkInitClassCinfo(void* cinfo)
{
    new (cinfo) hkEmptyClassCinfo;
}
