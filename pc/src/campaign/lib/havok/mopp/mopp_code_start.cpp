// mopp_code_start.cpp -- the two ways in which a program of a tree of boxes starts its life
//
// The names are invented.
#include "../hk_math.h"

// VIEW: the constructors of hkMoppCode, to be joined with mopp_code.h.
struct hkMoppCode {
    enum { THIS_ORDER = 0xff };

    hkMoppCode();

    // Takes over a program from a file. Its numbers may still have the order of another machine.
    void start(int size);

    hkVector4 m_offset; // the last number is the scale of the numbers in the program
    int m_byteOrder;    // THIS_ORDER once the numbers are in the order of this machine
    int unk_14[3];
    int m_size; // with the program
    int m_numReferences;
    int unk_28[2];
};

// The four bytes of a word, the lowest one first.
struct hkWordBytes {
    unsigned int m_byte0 : 8;
    unsigned int m_byte1 : 8;
    unsigned int m_byte2 : 8;
    unsigned int m_byte3 : 8;
};

// Writes the bytes of a word the other way around.
inline void hkSwapBytes(const void* from, unsigned char* to)
{
    const hkWordBytes* word = static_cast<const hkWordBytes*>(from);
    to[0] = (unsigned char)word->m_byte3;
    to[1] = (unsigned char)word->m_byte2;
    to[2] = (unsigned char)word->m_byte1;
    to[3] = (unsigned char)word->m_byte0;
}

// Turns the bytes of a number around.
hkReal hkSwapReal(hkReal value)
{
    hkReal swapped;
    hkSwapBytes(&value, reinterpret_cast<unsigned char*>(&swapped));
    return swapped;
}

// Takes over a program from a file. Its numbers may still have the order of another machine.
void hkMoppCode::start(int size)
{
    m_size = size;
    m_numReferences = 1;
    if (m_byteOrder != THIS_ORDER) {
        m_offset.x = hkSwapReal(m_offset.x);
        m_offset.y = hkSwapReal(m_offset.y);
        m_offset.z = hkSwapReal(m_offset.z);
        m_offset.w = hkSwapReal(m_offset.w);
        m_byteOrder = THIS_ORDER;
    }
}

// Starts a program that this machine writes.
hkMoppCode::hkMoppCode()
{
    m_numReferences = 1;
    m_byteOrder = THIS_ORDER;
}
