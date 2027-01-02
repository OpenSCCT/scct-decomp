// mopp_code_writer.h -- writes the program of a tree of boxes from its end to its start
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_MOPP_MOPP_CODE_WRITER_H
#define CAMPAIGN_LIB_HAVOK_MOPP_MOPP_CODE_WRITER_H

#include "../block_allocation.h"
#include "../havok_base.h"

enum { HK_USE_MOPP = 0x23 };

// The first byte of each instruction follows its operands, since the program grows towards its
// start.
class hkMoppCodeWriter : public hkBaseObject {
public:
    hkMoppCodeWriter(int capacity); // 0x53e510

    int getSize() const { return m_size; }

    // One byte, before all that is there.
    void add(int value);
    // An operand as its distance from some number.
    void addOffset(int value, int offset);
    // An instruction whose operand is part of its first byte.
    void addShort(int command, int value);
    // An instruction with an operand of 8 to 32 bits.
    void add8(int command, int value);
    void add16(int command, int value);
    void add24(int command, int value);
    void add24(int value);
    void add32(int command, unsigned int value);

    // Hands over the program, for the caller to free.
    char* takeCode();

private:
    void grow();

    int m_capacity;
    int m_size;
    char* m_data;
};

#endif // CAMPAIGN_LIB_HAVOK_MOPP_MOPP_CODE_WRITER_H
