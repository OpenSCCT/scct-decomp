// archive_array.cpp -- the function of hkOutArchive that writes values of any size and turns their bytes around
//
// The names in this file are invented.
#include "../text_string.h"
#include "archive_views.h"

static __forceinline void swapBytes(char& a, char& b)
{
    char old = a;
    a = b;
    b = old;
}

static __forceinline void swapArray(void* values, int size, int numValues)
{
    switch (size) {
    case 2: {
        char* bytes = static_cast<char*>(values);
        for (int i = 0; i < numValues; ++i) {
            swapBytes(bytes[0], bytes[1]);
            bytes += 2;
        }
        break;
    }
    case 4: {
        char* bytes = static_cast<char*>(values);
        for (int j = 0; j < numValues; ++j) {
            swapBytes(bytes[0], bytes[3]);
            swapBytes(bytes[1], bytes[2]);
            bytes += 4;
        }
        break;
    }
    case 8: {
        char* bytes = static_cast<char*>(values);
        for (int k = 0; k < numValues; ++k) {
            swapBytes(bytes[0], bytes[7]);
            swapBytes(bytes[1], bytes[6]);
            swapBytes(bytes[2], bytes[5]);
            swapBytes(bytes[3], bytes[4]);
            bytes += 8;
        }
        break;
    }
    }
}

// Writes values of 1, 2, 4 or 8 bytes. When their bytes have to be turned around that happens in a copy of 512
// bytes. An invented name.
void hkOutArchive::writeArray(const void* values, int size, int numValues)
{
    if (!m_swapsBytes) {
        m_writer->write(values, size * numValues);
        return;
    }
    char buffer[512];
    int blockSize = sizeof(buffer);
    int numPerBlock = blockSize / size;
    int numBytes = size * numValues;
    int lastSize = numBytes % (int)sizeof(buffer);
    int numInLast = lastSize / size;
    while (numBytes > 0) {
        if (numBytes < (int)sizeof(buffer)) {
            numPerBlock = numInLast;
            blockSize = lastSize;
        }
        hkString::copyMemory(buffer, values, blockSize);
        swapArray(buffer, size, numPerBlock);
        m_writer->write(buffer, blockSize);
        numBytes -= blockSize;
    }
}
