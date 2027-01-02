// bit_stream_data.cpp -- a buffer that is read and written bit by bit
#include "bit_stream_class.h"

namespace Quazal {

// BitStream::GetPosition -- in bits. The name is invented.
unsigned int BitStream::GetPosition() const
{
    return m_byte * 8 + m_bit;
}

// BitStream::Seek -- goes to a bit. The name is invented.
void BitStream::Seek(unsigned int position)
{
    m_byte = position >> 3;
    m_bit = position & 7;
}

// BitStream::IsAppendFree -- whether the place is the end and the buffer has room without growing.
// The name is invented.
bool BitStream::IsAppendFree(unsigned int bits) const
{
    return m_byte * 8 + m_bit == m_size && bits + m_byte * 8 + m_bit <= m_pBuffer->GetCapacity() * 8;
}

// BitStream::CanRead -- whether so many bits follow. The name is invented.
bool BitStream::CanRead(unsigned int bits) const
{
    return m_byte * 8 + m_bit + bits <= m_size;
}

// BitStream::Reserve -- goes to the end and makes room for more bits. The name is invented.
void BitStream::Reserve(unsigned int bits)
{
    Seek(m_size);
    unsigned int needed = m_byte + ((m_bit + bits) >> 3);
    if (m_pBuffer->GetCapacity() < needed) {
        if (m_pBuffer->GetCapacity() / 2 + m_pBuffer->GetCapacity() > needed) {
            m_pBuffer->Resize(m_pBuffer->GetCapacity() / 2 + m_pBuffer->GetCapacity());
        } else {
            m_pBuffer->Resize(needed);
        }
    }
}

// BitStream::Trace -- the ones and zeros of up to 128 bits. The text goes nowhere. The name is invented.
void BitStream::Trace(unsigned int kinds, const unsigned char *data, unsigned int bits)
{
    if (bits == 0) {
        return;
    }
    String text(L"");
    String::Format(&text, L"Stream of %d bits: ", bits);
    unsigned int mask = 0x80;
    for (unsigned int i = 0; i < bits;) {
        {
            String digit((*data & mask) == mask ? L"1" : L"0");
            text = text + digit.GetText();
        }
        mask >>= 1;
        i++;
        if (mask == 0) {
            {
                String gap(L" ");
                text = text + gap.GetText();
            }
            mask = 0x80;
            data++;
        }
        if (i == 128) {
            String rest(L"...");
            text = text + rest.GetText();
            break;
        }
    }
}

// BitStream::Trace -- the name is invented.
void BitStream::Trace(unsigned int kinds) const
{
    Trace(kinds, m_pBuffer->GetData(), m_size);
}

// BitStream::operator== -- compares the contents.
bool BitStream::operator==(const BitStream &other) const
{
    return *m_pBuffer == *other.m_pBuffer && m_size == other.m_size;
}

// BitStream::AppendBit -- the name is invented.
void BitStream::AppendBit(const bool *value)
{
    AppendBit(*value);
}

// BitStream::BitStream -- with a buffer of its own.
BitStream::BitStream()
{
    m_pBuffer = new (L"BitStream.cpp", 0x15) Buffer(0x400);
    Reset();
}

// BitStream::BitStream -- shares the buffer and starts to read at its first bit.
BitStream::BitStream(Buffer *buffer)
{
    m_pBuffer = buffer;
    m_pBuffer->AddReference();
    Reset();
    TakeSize();
}

// BitStream::AppendBits -- whole bytes go in one piece where possible. The name is invented.
void BitStream::AppendBits(const void *data, unsigned int bits)
{
    Reserve(bits);
    unsigned int index = 0;
    if (m_bit == 0) {
        unsigned int bytes = bits >> 3;
        m_pBuffer->Append(data, bytes, m_byte);
        m_byte += bytes;
        m_size += bytes * 8;
        index = bytes;
    } else {
        while ((index + 1) * 8 <= bits) {
            AppendByte(((const unsigned char *)data)[index]);
            index++;
        }
    }
    unsigned char rest = (unsigned char)(bits & 7);
    if (rest > 0) {
        unsigned char value = ((const unsigned char *)data)[index];
        unsigned char mask = 0x80;
        while (rest > 0) {
            AppendBit((value & mask) != 0);
            mask >>= 1;
            rest--;
        }
    }
}

// BitStream::ReadBit -- leaves the value alone when nothing is left. The name is invented.
inline void BitStream::ReadBit(bool *value)
{
    if (m_byte * 8 + m_bit + 1 > m_size) {
        m_bFailed = true;
        return;
    }
    unsigned char mask = (unsigned char)(1 << (7 - m_bit));
    *value = ((*m_pBuffer)[m_byte] & mask) == mask;
    m_bit++;
    if (m_bit == 8) {
        m_bit = 0;
        m_byte++;
    }
}

// BitStream::ReadBits -- whole bytes come in one piece where possible. The name is invented.
void BitStream::ReadBits(void *data, unsigned int bits)
{
    if (m_byte * 8 + m_bit + bits > m_size) {
        m_bFailed = true;
        return;
    }
    unsigned int index = 0;
    if (m_bit == 0) {
        unsigned int bytes = bits >> 3;
        m_pBuffer->Read(data, bytes, m_byte);
        index = bytes;
        m_byte += bytes;
    } else {
        while ((index + 1) * 8 <= bits) {
            ReadByte((unsigned char *)data + index);
            index++;
        }
    }
    unsigned char rest = (unsigned char)(bits & 7);
    if (rest > 0) {
        unsigned char value = 0;
        unsigned char mask = 0x80;
        while (rest > 0) {
            bool bit = false;
            ReadBit(&bit);
            if (bit) {
                value |= mask;
            }
            mask >>= 1;
            rest--;
        }
        ((unsigned char *)data)[index] = value;
    }
}

} // namespace Quazal
