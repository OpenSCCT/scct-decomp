// archive_values.cpp -- the functions of hkOutArchive that write one value or a list, and two constructors
//
// The names in this file are invented.
#include "archive_views.h"

// Makes an archive that reads from a block of memory. An invented name.
hkInArchive::hkInArchive(void* data, int size, hkBool swapsBytes) : m_swapsBytes(swapsBytes)
{
    m_reader = new hkMemoryReader(data, size, hkMemoryReader::BORROW);
}

// Writes one byte with a sign. An invented name.
void hkOutArchive::writeChar(signed char value)
{
    m_writer->write(&value, sizeof(value));
}

// Writes one byte without a sign. An invented name.
void hkOutArchive::writeUnsignedChar(unsigned char value)
{
    m_writer->write(&value, sizeof(value));
}

// Lets the archive write to another writer. An invented name.
void hkOutArchive::setWriter(hkStreamWriter* writer)
{
    writer->addReference();
    m_writer->removeReference();
    m_writer = writer;
}

// Writes one short number. An invented name.
void hkOutArchive::writeShort(short value)
{
    writeArray(&value, sizeof(value), 1);
}

// Writes one short number without a sign. An invented name.
void hkOutArchive::writeUnsignedShort(unsigned short value)
{
    writeArray(&value, sizeof(value), 1);
}

// Writes one number without a sign. An invented name.
void hkOutArchive::writeUnsigned(unsigned int value)
{
    writeArray(&value, sizeof(value), 1);
}

// Writes one number of 64 bits. An invented name.
void hkOutArchive::writeInt64(__int64 value)
{
    writeArray(&value, sizeof(value), 1);
}

// Writes one number of 64 bits without a sign. An invented name.
void hkOutArchive::writeUnsigned64(unsigned __int64 value)
{
    writeArray(&value, sizeof(value), 1);
}

// Writes one single-precision number. An invented name.
void hkOutArchive::writeFloat(float value)
{
    writeArray(&value, sizeof(value), 1);
}

// Writes one double-precision number. An invented name.
void hkOutArchive::writeDouble(double value)
{
    writeArray(&value, sizeof(value), 1);
}

// Writes some bytes with a sign. An invented name.
void hkOutArchive::writeChars(const signed char* values, int numValues)
{
    writeArray(values, sizeof(*values), numValues);
}

// Writes some bytes without a sign. An invented name.
void hkOutArchive::writeUnsignedChars(const unsigned char* values, int numValues)
{
    writeArray(values, sizeof(*values), numValues);
}

// Writes some short numbers. An invented name.
void hkOutArchive::writeShorts(const short* values, int numValues)
{
    writeArray(values, sizeof(*values), numValues);
}

// Writes some short numbers without a sign. An invented name.
void hkOutArchive::writeUnsignedShorts(const unsigned short* values, int numValues)
{
    writeArray(values, sizeof(*values), numValues);
}

// Writes some numbers. An invented name.
void hkOutArchive::writeInts(const int* values, int numValues)
{
    writeArray(values, sizeof(*values), numValues);
}

// Writes some numbers without a sign. An invented name.
void hkOutArchive::writeUnsigneds(const unsigned int* values, int numValues)
{
    writeArray(values, sizeof(*values), numValues);
}

// Writes some numbers of 64 bits. An invented name.
void hkOutArchive::writeInt64s(const __int64* values, int numValues)
{
    writeArray(values, sizeof(*values), numValues);
}

// Writes some numbers of 64 bits without a sign. An invented name.
void hkOutArchive::writeUnsigned64s(const unsigned __int64* values, int numValues)
{
    writeArray(values, sizeof(*values), numValues);
}

// Writes some single-precision numbers. An invented name.
void hkOutArchive::writeFloats(const float* values, int numValues)
{
    writeArray(values, sizeof(*values), numValues);
}

// Writes some double-precision numbers. An invented name.
void hkOutArchive::writeDoubles(const double* values, int numValues)
{
    writeArray(values, sizeof(*values), numValues);
}

// Makes an archive that writes to an array, which it takes over. An invented name.
hkOutArchive::hkOutArchive(hkArray<char>* array, hkBool swapsBytes) : m_swapsBytes(swapsBytes)
{
    m_writer = new hkArrayWriter(array, hkArrayWriter::BORROW);
}
