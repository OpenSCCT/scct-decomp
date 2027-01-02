// pool_memory.cpp -- hkPoolMemory, the memory manager that hands out blocks of fixed sizes
//
// All names in this file are invented.
#include "hk_streams.h"
#include "pool_memory.h"
#include "text_string.h"

// Where the pools take their memory from (0x111cf35c, 0x111cf360).
extern void* (*hkSystemAllocate)(int numBytes, int alignment);
extern void (*hkSystemFree)(void* p);

inline int hkPoolMemory::getRow(int numBytes) const
{
    if (numBytes <= MAX_SMALL_SIZE) {
        return m_smallRows[numBytes];
    }
    return m_largeRows[(numBytes - 1) >> LARGE_STEP_SHIFT];
}

__forceinline int hkPoolMemory::findRowInline(int numBytes) const
{
    if (numBytes <= 8) {
        return 1;
    } else if (numBytes <= 16) {
        return 2;
    } else if (numBytes <= 32) {
        return 3;
    } else if (numBytes <= 48) {
        return 4;
    } else if (numBytes <= 64) {
        return 5;
    } else if (numBytes <= 96) {
        return 6;
    } else if (numBytes <= 128) {
        return 7;
    } else if (numBytes <= 160) {
        return 8;
    } else if (numBytes <= 192) {
        return 9;
    } else if (numBytes <= 256) {
        return 10;
    } else if (numBytes <= 320) {
        return 11;
    } else if (numBytes <= 512) {
        return 12;
    } else if (numBytes <= 1024) {
        return 13;
    } else if (numBytes <= 2048) {
        return 14;
    } else if (numBytes <= 4096) {
        return 15;
    } else if (numBytes <= 8192) {
        return 16;
    }
    // Larger blocks do not come from the pools: stop at once.
    *(int*)0 = 0;
    return -1;
}

int hkPoolMemory::findRow(int numBytes) const
{
    return findRowInline(numBytes);
}

inline void hkPoolMemory::addFreeElement(void* p, int row)
{
    Element* element = static_cast<Element*>(p);
    --m_numUsed[row];
    element->m_next = m_freeElements[row];
    m_freeElements[row] = element;
}

__forceinline void* hkPoolMemory::refillInline(int numBytes, int row)
{
    int size = m_elementSizes[row];
    if (numBytes <= MAX_SMALL_SIZE) {
        int numTaken = size;
        if (m_position + size > m_blockEnd) {
            Element* block = (Element*)hkSystemAllocate(BLOCK_SIZE + BLOCK_HEADER_SIZE, BLOCK_HEADER_SIZE);
            block->m_next = m_blocks;
            m_blocks = block;
            m_blockStart = (char*)block + BLOCK_HEADER_SIZE;
            m_position = m_blockStart;
            m_blockEnd = m_blockStart + BLOCK_SIZE;
            ++m_numBlocks;
        }
        char* first = m_position;
        m_position += size;
        int numUsed = m_numUsed[row];
        for (; numTaken < REFILL_SIZE; numTaken += size) {
            if (m_position + size >= m_blockEnd) {
                break;
            }
            addFreeElement(m_position, row);
            m_position += size;
        }
        m_numUsed[row] = numUsed;
        return first;
    } else {
        Element* block = (Element*)hkSystemAllocate(BLOCK_SIZE + BLOCK_HEADER_SIZE, BLOCK_HEADER_SIZE);
        if (m_blocks) {
            block->m_next = m_blocks->m_next;
            m_blocks->m_next = block;
        } else {
            block->m_next = 0;
            m_blocks = block;
        }
        ++m_numBlocks;
        int numUsed = m_numUsed[row];
        char* first = (char*)block + BLOCK_HEADER_SIZE;
        char* element = first + size;
        for (int numTaken = size; numTaken < BLOCK_SIZE; numTaken += size) {
            addFreeElement(element, row);
            element += size;
        }
        m_numUsed[row] = numUsed;
        return first;
    }
}

void* hkPoolMemory::refill(int numBytes, int row)
{
    return refillInline(numBytes, row);
}

hkPoolMemory::~hkPoolMemory()
{
    while (m_blocks) {
        Element* block = m_blocks;
        m_blocks = block->m_next;
        hkSystemFree(block);
    }
}

void hkPoolMemory::printStatistics(hkOutStream* stream)
{
    stream->printf("Statistics are disabled, please enable them in hkbase/config/hkConfigMemoryStats.h\n");
}

void* hkPoolMemory::allocate(int numBytes, int use)
{
    Header* header = (Header*)allocateChunk(numBytes + sizeof(Header), use);
    header->m_state = Header::IN_USE;
    header->m_numBytes = numBytes;
    header->m_use = use;
    return header + 1;
}

void hkPoolMemory::deallocate(void* p)
{
    if (p) {
        Header* header = (Header*)p - 1;
        header->m_state = Header::FREED;
        deallocateChunk(header, header->m_numBytes + sizeof(Header), header->m_use);
    }
}

void* hkPoolMemory::allocateAligned(int alignment, int numBytes, int use)
{
    int numAligned = alignment + numBytes;
    char* start = (char*)allocateChunk(numAligned + sizeof(Header), use);
    char* p = (char*)((int)(start + alignment + sizeof(Header) - 1) & ~(alignment - 1));
    Header* header = (Header*)p - 1;
    header->m_state = Header::IN_USE;
    header->m_numBytes = numAligned;
    header->m_use = use;
    header->m_offset = p - start;
    return p;
}

void hkPoolMemory::deallocateAligned(void* p)
{
    if (p) {
        Header* header = (Header*)p - 1;
        header->m_state = Header::FREED;
        deallocateChunk((char*)p - header->m_offset, header->m_numBytes + sizeof(Header), header->m_use);
    }
}

void* hkPoolMemory::allocateChunk(int numBytes, int use)
{
    if (numBytes <= MAX_ELEMENT_SIZE) {
        int row = getRow(numBytes);
        ++m_numUsed[row];
        Element* element = m_freeElements[row];
        if (element) {
            m_freeElements[row] = element->m_next;
            return element;
        }
        return refillInline(numBytes, row);
    }
    return hkSystemAllocate(numBytes, SYSTEM_ALIGNMENT);
}

void hkPoolMemory::deallocateChunk(void* p, int numBytes, int use)
{
    if (p) {
        if (numBytes <= MAX_ELEMENT_SIZE) {
            addFreeElement(p, getRow(numBytes));
        } else {
            hkSystemFree(p);
        }
    }
}

void hkPoolMemory::getStatistics(hkMemoryStatistics& statistics)
{
    statistics.unk_08 = unk_2dc;
    statistics.unk_0c = unk_2e0;
    int numUsedBytes = 0;
    for (int row = 1; row < NUM_ROWS; ++row) {
        numUsedBytes += m_numUsed[row] * m_elementSizes[row];
    }
    statistics.m_allocated = (m_blockSize + m_blockHeaderSize) * m_numBlocks;
    statistics.m_inUse = numUsedBytes;
}

hkPoolMemory::hkPoolMemory()
{
    for (int i = 0; i < NUM_ROWS; ++i) {
        m_numUsed[i] = 0;
    }
    m_blockStart = 0;
    m_blockEnd = 0;
    m_position = 0;
    m_blocks = 0;
    for (int row = NUM_ROWS - 1; row >= 0; --row) {
        m_freeElements[row] = 0;
    }
    for (int size = 0; size <= MAX_SMALL_SIZE; ++size) {
        int smallRow = findRowInline(size);
        m_smallRows[size] = (char)smallRow;
        m_elementSizes[smallRow] = size;
    }
    for (int step = 0; step < NUM_LARGE_STEPS; ++step) {
        int largeSize = (step + 1) << LARGE_STEP_SHIFT;
        int largeRow = findRowInline(largeSize);
        m_largeRows[step] = largeRow;
        m_elementSizes[largeRow] = largeSize;
    }
    m_numBlocks = 0;
    unk_2d8 = 0;
    unk_2dc = 0;
    unk_2e0 = 0;
    m_blockSize = BLOCK_SIZE;
    m_blockHeaderSize = BLOCK_HEADER_SIZE;
    setStackArea((void*)((int)(m_stackArea + 15) & ~15), STACK_AREA_SIZE);
}
