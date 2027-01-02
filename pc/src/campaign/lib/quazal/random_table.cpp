// random_table.cpp -- random numbers from a table of 624 words
#include "root_object.h"

namespace Quazal {

// VIEW: all of RandomTable, to be joined with global_object_views.h. The names are invented.
class RandomTable : public RootObject {
public:
    enum {
        SIZE = 624,
        DISTANCE = 397,
        NOT_STARTED = SIZE + 1,
        DEFAULT_SEED = 0x1105
    };

    RandomTable();                                                                      // 0x4c7520

    void Start(unsigned int seed);                                                      // 0x4c7380
    unsigned int GetNumber(unsigned int range);                                         // 0x4c73d0

private:
    unsigned int m_words[SIZE];     // +0x000
    unsigned int m_next;            // +0x9c0: the word that comes next
    unsigned int m_masks[2];        // +0x9c4: for an even and an odd word
};

// RandomTable::Start -- fills the table from one number. The name is invented.
void RandomTable::Start(unsigned int seed)
{
    m_words[0] = seed;
    for (m_next = 1; m_next < SIZE; m_next++) {
        m_words[m_next] = 69069 * m_words[m_next - 1];
    }
}

// RandomTable::GetNumber -- a random number below the range. The name is invented.
unsigned int RandomTable::GetNumber(unsigned int range)
{
    unsigned int bits;
    if (m_next >= SIZE) {
        if (m_next == NOT_STARTED) {
            Start(DEFAULT_SEED);
        }
        unsigned int i;
        for (i = 0; i < SIZE - DISTANCE; i++) {
            bits = (m_words[i] & 0x80000000) | (m_words[i + 1] & 0x7fffffff);
            m_words[i] = m_words[i + DISTANCE] ^ (bits >> 1) ^ m_masks[bits & 1];
        }
        for (; i < SIZE - 1; i++) {
            bits = (m_words[i] & 0x80000000) | (m_words[i + 1] & 0x7fffffff);
            m_words[i] = m_words[i + DISTANCE - SIZE] ^ (bits >> 1) ^ m_masks[bits & 1];
        }
        bits = (m_words[SIZE - 1] & 0x80000000) | (m_words[0] & 0x7fffffff);
        m_words[SIZE - 1] = m_words[DISTANCE - 1] ^ (bits >> 1) ^ m_masks[bits & 1];
        m_next = 0;
    }
    bits = m_words[m_next++];
    bits ^= bits >> 11;
    bits ^= (bits << 7) & 0x9d2c5680;
    bits ^= (bits << 15) & 0xefc60000;
    bits ^= bits >> 18;
    return bits % range;
}

// RandomTable::RandomTable -- starts with the number 1. The name follows from the class.
RandomTable::RandomTable()
{
    m_masks[0] = 0;
    m_masks[1] = 0x9908b0df;
    m_next = NOT_STARTED;
    Start(1);
}

} // namespace Quazal
