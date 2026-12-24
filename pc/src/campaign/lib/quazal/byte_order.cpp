// byte_order.cpp -- numbers in network byte order for the Quazal Net-Z library
#include "byte_order.h"

namespace Quazal {

// ReadSwapped2 -- builds a 16-bit number from two bytes, high byte first. The name is invented.
void ReadSwapped2(const void *source, void *number)
{
    const unsigned char *bytes = (const unsigned char *)source;
    *(unsigned short *)number = (unsigned short)((bytes[0] << 8) | bytes[1]);
}

// ReadSwapped4 -- builds a 32-bit number from four bytes, high byte first. The name is invented.
void ReadSwapped4(const void *source, void *number)
{
    const unsigned char *bytes = (const unsigned char *)source;
    *(unsigned int *)number = (((((bytes[0] << 8) | bytes[1]) << 8) | bytes[2]) << 8) | bytes[3];
}

// ReadSwapped8 -- builds a 64-bit number from eight bytes, high byte first. The name is invented.
void ReadSwapped8(const void *source, void *number)
{
    const unsigned char *bytes = (const unsigned char *)source;
    unsigned __int64 value = bytes[0];
    value = (value << 8) | bytes[1];
    value = (value << 8) | bytes[2];
    value = (value << 8) | bytes[3];
    value = (value << 8) | bytes[4];
    value = (value << 8) | bytes[5];
    value = (value << 8) | bytes[6];
    value = (value << 8) | bytes[7];
    *(unsigned __int64 *)number = value;
}

// WriteSwapped2 -- writes a 16-bit number, high byte first. The name is invented.
void WriteSwapped2(const void *number, void *target)
{
    const unsigned char *bytes = (const unsigned char *)number;
    unsigned char *result = (unsigned char *)target;
    result[0] = bytes[1];
    result[1] = bytes[0];
}

// WriteSwapped4 -- writes a 32-bit number, high byte first. The name is invented.
void WriteSwapped4(const void *number, void *target)
{
    const unsigned char *bytes = (const unsigned char *)number;
    unsigned char *result = (unsigned char *)target;
    result[0] = bytes[3];
    result[1] = bytes[2];
    result[2] = bytes[1];
    result[3] = bytes[0];
}

// WriteSwapped8 -- writes a 64-bit number, high byte first. The name is invented.
void WriteSwapped8(const void *number, void *target)
{
    const unsigned char *bytes = (const unsigned char *)number;
    unsigned char *result = (unsigned char *)target;
    result[0] = bytes[7];
    result[1] = bytes[6];
    result[2] = bytes[5];
    result[3] = bytes[4];
    result[4] = bytes[3];
    result[5] = bytes[2];
    result[6] = bytes[1];
    result[7] = bytes[0];
}

} // namespace Quazal
