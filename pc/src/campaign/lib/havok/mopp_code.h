// mopp_code.h -- hkMoppCode, the program of a tree of boxes
//
// The type names follow the type table of the library. The names of the members are invented.
#ifndef CAMPAIGN_LIB_HAVOK_MOPP_CODE_H
#define CAMPAIGN_LIB_HAVOK_MOPP_CODE_H

#include "hk_array.h"
#include "hk_math.h"

struct hkMoppCode {
    int getProgramSize() const { return m_size - PROGRAM_START; }
    const unsigned char* getProgram() const
    {
        return reinterpret_cast<const unsigned char*>(this) + PROGRAM_START;
    }

    void addReference();    // 0x5073f0
    void removeReference(); // 0x507450

    enum { PROGRAM_START = 0x30 };

    hkVector4 m_offset; // the last number is the scale of the numbers in the program
    int unk_10[4];
    int m_size; // with the program
    int m_numReferences;
    int unk_28[2];
};

#endif // CAMPAIGN_LIB_HAVOK_MOPP_CODE_H
