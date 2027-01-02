// bit_stream_values.cpp -- what a stream of bits takes and gives in one piece
#include "bit_stream_class.h"

namespace Quazal {

// BitStream::ReadFlag -- false when nothing is left. The name is invented.
void BitStream::ReadFlag(bool *value)
{
    unsigned char bit = 0;
    ReadBit((bool *)&bit);
    *value = bit != 0;
}

// BitStream::Append -- a row of bytes. The name is invented.
void BitStream::Append(const unsigned char *values, unsigned int count)
{
    AppendBits(values, count * 8);
}

// BitStream::Read -- a row of bytes. The name is invented.
void BitStream::Read(unsigned char *values, unsigned int count)
{
    ReadBits(values, count * 8);
}

// BitStream::operator<< -- a buffer with its size in front.
BitStream &BitStream::operator<<(const Buffer &buffer)
{
    unsigned int size = buffer.GetSize();
    *this << size;
    if (buffer.GetSize() > 0) {
        Append(buffer.GetData(), buffer.GetSize());
    }
    return *this;
}

// BitStream::operator>> -- a buffer with its size in front.
BitStream &BitStream::operator>>(Buffer &buffer)
{
    unsigned int size;
    *this >> size;
    if (!m_bFailed) {
        if (size > 0) {
            buffer.Resize(size);
            Read(buffer.GetData(), size);
        }
        buffer.SetSize(size);
    }
    return *this;
}

// BitStream::operator>> -- the contents of another stream.
BitStream &BitStream::operator>>(BitStream &stream)
{
    *this >> *stream.m_pBuffer;
    stream.TakeSize();
    return *this;
}

} // namespace Quazal
