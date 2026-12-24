// buffer.h -- a block of bytes of the Quazal Net-Z library that grows as it is filled
#ifndef CAMPAIGN_QUAZAL_BUFFER_H
#define CAMPAIGN_QUAZAL_BUFFER_H

#include "quazal_string.h"
#include "reference_counted.h"

namespace Quazal {

// The names of the class and of its functions are invented.
class Buffer : public ReferenceCounted {
public:
    enum { AT_END = 0xffffffff };

    Buffer(unsigned int capacity);                                                  // 0x4cdff0
    Buffer(const Buffer &other);                                                    // 0x4ce290
    virtual ~Buffer();                                                              // 0x4ce030

    bool Read(void *data, unsigned int size, unsigned int position) const;          // 0x4cdd00
    void Clear();                                                                   // 0x4cdd50
    unsigned char *GetDataAt(unsigned int position) const;                          // 0x4cdd60
    bool operator==(const Buffer &other) const;                                     // 0x4cdd70
    unsigned char *GetData() const;                                                 // 0x4cdda0
    unsigned int GetSize() const;                                                   // 0x4cddb0
    void SetSize(unsigned int size);                                                // 0x4cddc0
    unsigned int GetCapacity() const;                                               // 0x4cddd0
    unsigned char ComputeChecksum(unsigned int size, unsigned char seed) const;     // 0x4cdde0
    unsigned char GetLastByte() const;                                              // 0x4cde40
    void DropLastByte();                                                            // 0x4cde80
    bool IsChecksumValid(unsigned char seed) const;                                 // 0x4cde90
    void Trace(unsigned int unread) const;                                          // 0x4cdef0
    String GetHexText() const;                                                      // 0x4cdf00
    void *AllocateData(unsigned int size) const;                                    // 0x4cdfb0
    void Reserve(unsigned int capacity)
    {
        if (capacity > m_capacity) {
            Resize(capacity);
        }
    }
    void Resize(unsigned int capacity);                                             // 0x4ce060
    bool Append(const void *data, unsigned int size, unsigned int position);        // 0x4ce120
    unsigned char &operator[](unsigned int position);                               // 0x4ce1a0
    Buffer &operator=(const Buffer &other);                                         // 0x4ce1e0
    Buffer &operator+=(const Buffer &other);                                        // 0x4ce220
    Buffer &operator<<(const Buffer &other);                                        // 0x4ce240
    void AppendChecksum(unsigned char seed);                                        // 0x4ce260

private:
    unsigned char *m_data;      // +0x08
    unsigned int m_size;        // +0x0c
    unsigned int m_capacity;    // +0x10
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_BUFFER_H
