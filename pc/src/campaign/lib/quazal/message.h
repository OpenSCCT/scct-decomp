// message.h -- a message of the Quazal Net-Z library, written and read value by value, from Message.cpp
#ifndef CAMPAIGN_QUAZAL_MESSAGE_H
#define CAMPAIGN_QUAZAL_MESSAGE_H

#include "buffer.h"
#include "net_time.h"
#include "result.h"

namespace Quazal {

class MessageSource;

// Who gets a message. The name is a guess.
struct MessageTarget {
    MessageTarget() : m_handle(0) {}
    MessageTarget &operator=(const unsigned int &handle)
    {
        m_handle = handle;
        return *this;
    }

    unsigned int m_handle;      // +0x00
};

// Its length stands in the first four bytes. Message.cpp names the class; its members' names are invented.
class Message {
public:
    Message(Buffer *buffer);                                                        // 0x49ec70
    Message();                                                                      // 0x49ef20
    ~Message();                                                                     // 0x49d610

    void SetSource(MessageSource *source);                                          // 0x49d630
    void SetTime(const Time &time);                                                 // 0x49d650
    Time GetTime() const;                                                           // 0x49d660
    // GetPosition, Skip -- where the next value is read. The names are invented.
    unsigned int GetPosition() const { return m_position; }
    void Skip(unsigned int count) { m_position += count; }

    void SetPosition(unsigned int position) { m_position = position; }

    unsigned int GetSource() const { return m_source; }
    // SetSourceStation, GetMessageSource -- who has sent the message. The names are invented.
    void SetSourceStation(unsigned int station) { m_source = station; }
    MessageSource *GetMessageSource() const { return m_pSource; }
    Buffer *GetBuffer() const;                                                      // 0x49d680
    unsigned int GetHeaderSize() const;                                             // 0x49d690
    unsigned int GetWrittenLength() const;                                          // 0x49d6a0
    unsigned int GetContentSize() const;                                            // 0x49d6d0
    Result GetResult() const;                                                       // 0x49d6e0

    bool ExtractRaw(void *data, unsigned int count, unsigned int size);             // 0x49d700
    bool Extract(Time *times, unsigned int count);                                  // 0x49d8b0
    bool Extract(unsigned char *values, unsigned int count);                        // 0x49d990
    bool Extract(char *values, unsigned int count);                                 // 0x49d9b0
    bool Extract(unsigned short *values, unsigned int count);                       // 0x49d9d0
    bool Extract(short *values, unsigned int count);                                // 0x49d9f0
    bool Extract(unsigned int *values, unsigned int count);                         // 0x49da10
    bool Extract(int *values, unsigned int count);                                  // 0x49da30
    bool Extract(float *values, unsigned int count);                                // 0x49da50
    bool Extract(double *values, unsigned int count);                     // 0x49da70
    bool Extract(__int64 *values, unsigned int count);                              // 0x49db40
    bool Extract(unsigned __int64 *values, unsigned int count);                               // 0x49dc10

    Message &operator>>(bool &value);                                               // 0x49dce0
    Message &operator>>(unsigned char &value);                                      // 0x49dd10
    Message &operator>>(char &value);                                               // 0x49dd30
    Message &operator>>(unsigned short &value);                                     // 0x49dd50
    Message &operator>>(short &value);                                              // 0x49de10
    Message &operator>>(int &value);                                                // 0x49ded0
    Message &operator>>(unsigned int &value);                                       // 0x49df90
    Message &operator>>(float &value);                                              // 0x49e050
    Message &operator>>(double &value);                                   // 0x49e110
    Message &operator>>(__int64 &value);                                            // 0x49e130
    Message &operator>>(unsigned __int64 &value);                                             // 0x49e150
    Message &operator>>(Time &value);                                               // 0x49e170
    Message &operator>>(Message &content);                                          // 0x49ec30
    bool ExtractString(wchar_t *text, unsigned short capacity);                       // 0x49eab0

    void SetTarget(const unsigned int &target);                                     // 0x49e190
    MessageTarget *GetTarget();                                                      // 0x49e1a0
    bool IsLengthValid() const;                                                     // 0x49e1b0
    void Rewind();                                                                  // 0x49e200
    void UpdateLength();                                                            // 0x49e240
    void Reset();                                                                   // 0x49ed10
    void Clear();                                                                   // 0x49ee00

    void AppendRaw(const void *data, unsigned int count, unsigned int size);        // 0x49e290
    void Append(const bool *values, unsigned int count);                            // 0x49e390
    void Append(const Time *times, unsigned int count);                             // 0x49e3b0
    void Append(const unsigned char *values, unsigned int count);                   // 0x49e480
    void Append(const char *values, unsigned int count);                            // 0x49e4a0
    void Append(const unsigned short *values, unsigned int count);                  // 0x49e4c0
    void Append(const short *values, unsigned int count);                           // 0x49e4e0
    void Append(const unsigned int *values, unsigned int count);                    // 0x49e500
    void Append(const int *values, unsigned int count);                             // 0x49e520
    void Append(const float *values, unsigned int count);                           // 0x49e540
    void Append(const double *values, unsigned int count);                // 0x49e560
    void Append(const __int64 *values, unsigned int count);                         // 0x49e620
    void Append(const unsigned __int64 *values, unsigned int count);                          // 0x49e6e0

    Message &operator<<(bool value);                                                // 0x49e7c0
    Message &operator<<(unsigned char value);                                       // 0x49e7a0
    Message &operator<<(char value);                                                // 0x49e7f0
    Message &operator<<(unsigned short value);                                      // 0x49e810
    Message &operator<<(short value);                                               // 0x49e830
    Message &operator<<(unsigned int value);                                        // 0x49e850
    Message &operator<<(int value);                                                 // 0x49e8e0
    Message &operator<<(float value);                                               // 0x49e970
    Message &operator<<(double value);                                    // 0x49ea00
    Message &operator<<(__int64 value);                                             // 0x49ea20
    Message &operator<<(unsigned __int64 value);                                              // 0x49ea40
    Message &operator<<(Time value);                                                // 0x49ea60
    Message &operator<<(const Message &message);                                    // 0x49ea80
    bool AppendString(const wchar_t *text, unsigned int capacity, unsigned int length);// 0x49ee10
    void AppendContent(const Message &message);                                     // 0x49eee0
    void AppendString(const wchar_t *text);                                         // 0x49ef50
    bool AppendString(const wchar_t *text, unsigned int capacity);                  // 0x49ef80

private:
    Buffer *m_pBuffer;          // +0x00
    unsigned int m_position;    // +0x04: where the next value is read
    Result m_result;            // +0x08
    bool m_bLengthFixed;        // +0x14: the length in front is not kept up to date
    Time m_time;                // +0x18
    unsigned int unk_20;        // +0x20
    unsigned int m_source;      // +0x24: the station that has sent the message
    MessageTarget m_target;     // +0x28
    MessageSource *m_pSource;   // +0x2c
};

// What a message holds on to while it lives. The names are invented.
class MessageSource {
public:
    virtual void AddReference();        // slot 0
    void ReleaseReference();            // 0x4d28f0
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_MESSAGE_H
