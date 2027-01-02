// mopp_code_table.h -- the box trees that a program has ready for the geometries of a Havok 1 .hke
// file
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_IMPORT_MOPP_CODE_TABLE_H
#define CAMPAIGN_LIB_HAVOK_IMPORT_MOPP_CODE_TABLE_H

#include "../mopp_code.h"
#include "../singleton_registry.h"

// Finds a tree by the name of its geometry.
class hkMoppCodeTable : public hkLazySingleton<hkMoppCodeTable> {
public:
    HK_COUNTED_ALLOCATION(HK_USE_IMPORT)

    hkMoppCodeTable() {}
    virtual ~hkMoppCodeTable();

    hkMoppCode* getCode(int index) const;
    const char* getName(int index) const;
    hkBool add(hkMoppCode* code, const char* name);
    hkMoppCode* find(const char* name) const;
    hkBool remove(const char* name);
    void removeAll();

private:
    int findIndex(const char* name) const;

    hkArray<hkMoppCode*> m_codes;
    hkArray<char*> m_names;
};

#endif // CAMPAIGN_LIB_HAVOK_IMPORT_MOPP_CODE_TABLE_H
