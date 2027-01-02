// pool_memory.h -- hkPoolMemory, the memory manager that hands out blocks of fixed sizes
//
// All names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_POOL_MEMORY_H
#define CAMPAIGN_LIB_HAVOK_POOL_MEMORY_H

#include "havok_base.h"

// Keeps free elements in one list for each of 16 sizes (table at 0x11149730). Row 0 is not used.
class hkPoolMemory : public hkMemory {
public:
    enum {
        NUM_ROWS = 17,
        MAX_ELEMENT_SIZE = 8192,
        // Up to this size the row comes from a table with one byte for each size.
        MAX_SMALL_SIZE = 512,
        // Above it the table has one entry for each kilobyte.
        LARGE_STEP_SHIFT = 10,
        NUM_LARGE_STEPS = MAX_ELEMENT_SIZE >> LARGE_STEP_SHIFT,
        BLOCK_SIZE = 8192,
        BLOCK_HEADER_SIZE = 64,
        // As many bytes of a block become free elements at a time.
        REFILL_SIZE = 256,
        STACK_AREA_SIZE = 16384,
        SYSTEM_ALIGNMENT = 64
    };

    struct Element {
        Element* m_next;
    };

    // What stands in front of a block that remembers its size.
    struct Header {
        enum { IN_USE = 0x2345656, FREED = 0xdeadbeef };

        int m_state;
        int m_numBytes;
        int m_use;
        int m_offset;
    };

    hkPoolMemory();

    virtual void* allocate(int numBytes, int use);
    virtual void deallocate(void* p);
    virtual void* allocateAligned(int alignment, int numBytes, int use);
    virtual void deallocateAligned(void* p);
    virtual void* allocateChunk(int numBytes, int use);
    virtual void deallocateChunk(void* p, int numBytes, int use);
    virtual void printStatistics(hkOutStream* stream);
    virtual void getStatistics(hkMemoryStatistics& statistics);
    virtual ~hkPoolMemory();

    int getRow(int numBytes) const;
    int findRow(int numBytes) const;
    int findRowInline(int numBytes) const;
    void addFreeElement(void* p, int row);
    // Takes the first element of new memory. The rest goes to the free list.
    void* refill(int numBytes, int row);
    void* refillInline(int numBytes, int row);

    Element* m_blocks;
    char* m_blockStart;
    char* m_blockEnd;
    char* m_position;
    Element* m_freeElements[NUM_ROWS];
    int m_elementSizes[NUM_ROWS];
    char m_smallRows[MAX_SMALL_SIZE + 4];
    int m_largeRows[NUM_LARGE_STEPS];
    int m_numBlocks;
    int unk_2d8;
    int unk_2dc;
    int unk_2e0;
    int m_blockSize;
    int m_blockHeaderSize;
    int m_numUsed[NUM_ROWS];
    char m_stackArea[STACK_AREA_SIZE + 16];
};

#endif // CAMPAIGN_LIB_HAVOK_POOL_MEMORY_H
