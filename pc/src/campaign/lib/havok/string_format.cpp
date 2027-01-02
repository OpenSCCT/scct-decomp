// string_format.cpp -- how hkString prints into itself
//
// The names of the functions are invented. Retail has release and create inside format. They are the same as in
// text_string.cpp, where their records are.
#include "text_string.h"

// Frees the buffer. The name is invented.
void hkString::Buffer::release()
{
    hkMemoryInstance->deallocateChunk(this, getMemorySize(), HK_USE_STRING);
}

// Makes a buffer for a text of a length; at least 51 characters fit. The name is invented.
hkString::Buffer* hkString::Buffer::create(int length)
{
    int capacity = length;
    if (capacity < 51) {
        capacity = 51;
    }
    Buffer* result = (Buffer*)hkMemoryInstance->allocateChunk(capacity + 1 + sizeof(Buffer), HK_USE_STRING);
    result->m_length = length;
    result->m_capacity = capacity;
    result->m_furtherOwners = 0;
    return result;
}

static inline int hkMax(int a, int b)
{
    return a > b ? a : b;
}

// Prints with a format and takes a longer buffer until the text fits. Only half of the buffer is offered.
void hkString::format(hkString& result, const char* format, ...)
{
    if (result.getBuffer()->m_furtherOwners > 0 || result.getBuffer()->getMemorySize() < 51) {
        result.getBuffer()->removeOwner();
        result.m_text = Buffer::create(255)->getText();
    }
    int length;
    for (;;) {
        int size = result.getBuffer()->getMemorySize();
        va_list arguments;
        va_start(arguments, format);
        length = vsnprintf(result.m_text, size / 2, format, arguments);
        if (length >= 0 && length < size) {
            break;
        }
        if (length < 0) {
            result.getBuffer()->removeOwner();
            result.m_text = Buffer::create(hkMax(size * 2, 255))->getText();
        } else {
            result.getBuffer()->removeOwner();
            result.m_text = Buffer::create(length)->getText();
        }
    }
    result.getBuffer()->m_length = length;
}
