// binary_input_stream.cpp -- takes the bytes of a value as they are in the file
#include "streams.h"

namespace magma {

// BinaryInputStream::BinaryInputStream
BinaryInputStream::BinaryInputStream()
{
}

// BinaryInputStream::~BinaryInputStream
BinaryInputStream::~BinaryInputStream()
{
}

// BinaryInputStream::operator>>
InputStream &BinaryInputStream::operator>>(int &value)
{
    file->Read(&value, sizeof(value));
    return *this;
}

// BinaryInputStream::operator>>
InputStream &BinaryInputStream::operator>>(unsigned int &value)
{
    file->Read(&value, sizeof(value));
    return *this;
}

// BinaryInputStream::operator>>
InputStream &BinaryInputStream::operator>>(short &value)
{
    file->Read(&value, sizeof(value));
    return *this;
}

// BinaryInputStream::operator>>
InputStream &BinaryInputStream::operator>>(unsigned short &value)
{
    file->Read(&value, sizeof(value));
    return *this;
}

// BinaryInputStream::operator>>
InputStream &BinaryInputStream::operator>>(unsigned char &value)
{
    file->Read(&value, sizeof(value));
    return *this;
}

// BinaryInputStream::operator>>
InputStream &BinaryInputStream::operator>>(char &value)
{
    file->Read(&value, sizeof(value));
    return *this;
}

// BinaryInputStream::operator>>
InputStream &BinaryInputStream::operator>>(float &value)
{
    file->Read(&value, sizeof(value));
    return *this;
}

// BinaryInputStream::operator>>
InputStream &BinaryInputStream::operator>>(bool &value)
{
    file->Read(&value, sizeof(value));
    return *this;
}

// BinaryInputStream::Read
void BinaryInputStream::Read(char *buffer, unsigned int count)
{
    if (count > 0)
        file->Read(buffer, count);
}

// BinaryInputStream::Read
void BinaryInputStream::Read(wchar_t *buffer, unsigned int count)
{
    if (count > 0)
        file->Read(buffer, count * sizeof(wchar_t));
}

} // namespace magma
