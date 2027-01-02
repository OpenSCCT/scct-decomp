// mopp_code_writer.cpp -- writes the program of a tree of boxes from its end to its start
//
// The names in this file are invented.
#include "../text_string.h"
#include "mopp_code_writer.h"

// Starts with room for some bytes.
hkMoppCodeWriter::hkMoppCodeWriter(int capacity)
{
    m_data = hkAllocate<char>(capacity, HK_USE_MOPP);
    m_capacity = capacity;
    m_size = 0;
}

// Twice as much room. The program stays at the end of it.
void hkMoppCodeWriter::grow()
{
    char* data = hkAllocate<char>(m_capacity * 2, HK_USE_MOPP);
    hkString::copyMemory(data + m_capacity, m_data, m_capacity);
    m_capacity *= 2;
    hkMemoryInstance->deallocate(m_data);
    m_data = data;
}

// Hands over the program in a block of its own size.
char* hkMoppCodeWriter::takeCode()
{
    int size = m_size;
    char* code = hkAllocate<char>(size, HK_USE_MOPP);
    hkString::copyMemory(code, m_data + m_capacity - m_size, size);
    hkMemoryInstance->deallocate(m_data);
    m_capacity = size;
    m_size = 0;
    return code;
}

// One byte, before all that is there.
void hkMoppCodeWriter::add(int value)
{
    m_data[m_capacity - m_size - 1] = (char)value;
    m_size++;
    if (m_size >= m_capacity) {
        grow();
    }
}

// An operand as its distance from some number.
void hkMoppCodeWriter::addOffset(int value, int offset)
{
    add(value + offset);
}

// An instruction whose operand is part of its first byte.
void hkMoppCodeWriter::addShort(int command, int value)
{
    add(command + value);
}

// An instruction with an operand of a byte.
void hkMoppCodeWriter::add8(int command, int value)
{
    add(value);
    add(command);
}

// An instruction with an operand of two bytes, the higher one first.
void hkMoppCodeWriter::add16(int command, int value)
{
    add(value);
    add(value >> 8);
    add(command);
}

// An instruction with an operand of three bytes, the highest one first.
void hkMoppCodeWriter::add24(int command, int value)
{
    add(value);
    add(value >> 8);
    add(value >> 16);
    add(command);
}

// An operand of three bytes, the highest one first.
void hkMoppCodeWriter::add24(int value)
{
    add(value);
    add(value >> 8);
    add(value >> 16);
}

// An instruction with an operand of four bytes, the highest one first.
void hkMoppCodeWriter::add32(int command, unsigned int value)
{
    add(value);
    add(value >> 8);
    add(value >> 16);
    add(value >> 24);
    add(command);
}
