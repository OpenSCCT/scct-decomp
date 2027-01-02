// bit_stream_class.h -- a buffer that is read and written bit by bit, from BitStream.cpp
#ifndef CAMPAIGN_QUAZAL_BIT_STREAM_CLASS_H
#define CAMPAIGN_QUAZAL_BIT_STREAM_CLASS_H

#include "buffer.h"

namespace Quazal {

// BitStream.cpp names the class. The names of its members are invented. The highest bit of a byte comes first.
class BitStream {
public:
    BitStream();                                                                            // 0x4ef560
    BitStream(Buffer *buffer);                                                              // 0x4ef5b0
    ~BitStream();                                                                           // 0x4ef110

    bool HasFailed() const { return m_bFailed; }
    unsigned int GetPosition() const;                                                       // 0x4ef0d0
    void Reset()                                                                            // 0x4ef130
    {
        m_bFailed = false;
        m_size = 0;
        m_byte = 0;
        m_bit = 0;
    }
    void TakeSize() { m_size = m_pBuffer->GetSize() * 8; }                                  // 0x4ef140
    void Clear();                                                                           // 0x4ef160
    void Seek(unsigned int position);                                                       // 0x4ef180
    bool IsAppendFree(unsigned int bits) const;                                             // 0x4ef2c0
    bool CanRead(unsigned int bits) const;                                                  // 0x4ef300
    void Trace(unsigned int kinds) const;                                                   // 0x4ef4e0
    bool operator==(const BitStream &other) const;                                          // 0x4ef500

    void AppendByte(unsigned char value);                                                   // 0x4ef1a0
    void AppendBit(bool value);                                                             // 0x4ef240
    void AppendBit(const bool *value);                                                      // 0x4ef540
    void AppendBits(const void *data, unsigned int bits);                                   // 0x4ef6c0
    void ReadByte(unsigned char *value);                                                    // 0x4ef5e0
    void ReadBit(bool *value);                                                              // 0x4ef650
    void ReadBits(void *data, unsigned int bits);                                           // 0x4ef760
    void ReadFlag(bool *value);                                                             // 0x4ef870

    // Append, Read -- a row of values.
    void Append(const unsigned char *values, unsigned int count);                           // 0x4ef8a0
    void Append(const unsigned short *values, unsigned int count);                          // 0x4e9070
    void Append(const unsigned int *values, unsigned int count);                            // 0x4e90a0
    void Append(const unsigned __int64 *values, unsigned int count);                        // 0x4e9100
    void Read(unsigned char *values, unsigned int count);                                   // 0x4ef8c0
    void Read(unsigned int *values, unsigned int count);                                    // 0x4e90b0

    BitStream &operator<<(const unsigned short &value);                                     // 0x4e9080
    BitStream &operator<<(const unsigned int &value);                                       // 0x4e90c0
    BitStream &operator<<(const unsigned __int64 &value);                                   // 0x4e9110
    BitStream &operator<<(const Buffer &buffer);                                            // 0x4ef8e0
    BitStream &operator>>(unsigned int &value);                                             // 0x4e90e0
    BitStream &operator>>(Buffer &buffer);                                                  // 0x4ef940
    BitStream &operator>>(BitStream &stream);                                               // 0x4ef9a0

private:
    void Reserve(unsigned int bits);                                                        // 0x4ef320
    static void Trace(unsigned int kinds, const unsigned char *data, unsigned int bits);    // 0x4ef390

    bool m_bFailed;                 // +0x00: more has been read than there is
    Buffer *m_pBuffer;              // +0x04
    unsigned int m_byte;            // +0x08: the next place
    unsigned int m_bit;             // +0x0c: in that byte
    unsigned int m_size;            // +0x10: in bits
};

inline void BitStream::Append(const unsigned short *values, unsigned int count)
{
    AppendBits(values, count * 16);
}

inline void BitStream::Append(const unsigned int *values, unsigned int count)
{
    AppendBits(values, count * 32);
}

inline void BitStream::Append(const unsigned __int64 *values, unsigned int count)
{
    AppendBits(values, count * 64);
}

inline void BitStream::Read(unsigned int *values, unsigned int count)
{
    ReadBits(values, count * 32);
}

inline BitStream &BitStream::operator<<(const unsigned short &value)
{
    Append(&value, 1);
    return *this;
}

inline BitStream &BitStream::operator<<(const unsigned int &value)
{
    Append(&value, 1);
    return *this;
}

inline BitStream &BitStream::operator<<(const unsigned __int64 &value)
{
    Append(&value, 1);
    return *this;
}

inline BitStream &BitStream::operator>>(unsigned int &value)
{
    Read(&value, 1);
    return *this;
}

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_BIT_STREAM_CLASS_H
