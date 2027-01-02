// message.cpp -- a message of the Quazal Net-Z library, written and read value by value, from Message.cpp
#include <wchar.h>

#include "byte_order.h"
#include "last_error.h"
#include "message.h"
#include "text_conversion.h"

namespace Quazal {

// Message::~Message -- lets go of the buffer and the source. Message.cpp names the class.
Message::~Message()
{
    m_pBuffer->ReleaseReference();
    m_pBuffer = 0;
    if (m_pSource != 0) {
        m_pSource->ReleaseReference();
    }
}

// Message::SetSource -- holds on to the source. The name is invented.
void Message::SetSource(MessageSource *source)
{
    if (source != 0) {
        m_pSource = source;
        m_pSource->AddReference();
    }
}

// Message::SetTime -- notes when the message was sent. The name is invented.
void Message::SetTime(const Time &time)
{
    m_time = time;
}

// Message::GetTime -- when the message was sent. The name is invented.
Time Message::GetTime() const
{
    return m_time;
}

// Message::GetBuffer -- the bytes of the message. The name is invented.
Buffer *Message::GetBuffer() const
{
    return m_pBuffer;
}

// Message::GetHeaderSize -- the size of the length in front. The name is invented.
unsigned int Message::GetHeaderSize() const
{
    return sizeof(unsigned int);
}

// Message::GetWrittenLength -- the length that stands in front. The name is invented.
unsigned int Message::GetWrittenLength() const
{
    if (g_bSwapByteOrder) {
        unsigned int length;
        ReadSwapped4(m_pBuffer->GetData(), &length);
        return length;
    }
    return *(unsigned int *)m_pBuffer->GetData();
}

// Message::GetContentSize -- the size without the length in front. The name is invented.
unsigned int Message::GetContentSize() const
{
    return m_pBuffer->GetSize() - sizeof(unsigned int);
}

// Message::GetResult -- the result of the last operation. The name is invented.
Result Message::GetResult() const
{
    return m_result;
}

// Message::ExtractRaw -- reads numbers of 1, 2, 4 or 8 bytes. The name is invented.
bool Message::ExtractRaw(void *data, unsigned int count, unsigned int size)
{
    bool succeeded = true;
    if (g_bSwapByteOrder && size > 1) {
        for (unsigned int i = 0; i < count && succeeded; i++) {
            unsigned __int64 swapped8;
            unsigned int swapped4;
            unsigned short swapped2;
            switch (size) {
            case 8:
                if (!m_pBuffer->Read(&swapped8, sizeof(swapped8), m_position)) {
                    m_result = GetLastErrorCode();
                    succeeded = false;
                }
                ReadSwapped8(&swapped8, data);
                break;
            case 4:
                // BUG: the condition is the wrong way round, so a good read counts as a failure.
                if (m_pBuffer->Read(&swapped4, sizeof(swapped4), m_position)) {
                    m_result = GetLastErrorCode();
                    succeeded = false;
                }
                ReadSwapped4(&swapped4, data);
                break;
            case 2:
                if (!m_pBuffer->Read(&swapped2, sizeof(swapped2), m_position)) {
                    m_result = GetLastErrorCode();
                    succeeded = false;
                }
                ReadSwapped2(&swapped2, data);
                break;
            }
            m_position += size;
            data = (char *)data + size;
        }
    } else {
        unsigned int length = count * size;
        if (!m_pBuffer->Read(data, length, m_position)) {
            m_result = GetLastErrorCode();
            succeeded = false;
        }
        m_position += length;
    }
    return succeeded;
}

// Message::Extract -- reads points in time. The name is invented.
bool Message::Extract(Time *times, unsigned int count)
{
    unsigned __int64 milliseconds;
    bool succeeded = ExtractRaw(&milliseconds, count, sizeof(milliseconds));
    *times = milliseconds;
    return succeeded;
}

// Message::Extract -- reads values of the type unsigned char. The name is invented.
bool Message::Extract(unsigned char *values, unsigned int count)
{
    return ExtractRaw(values, count, sizeof(*values));
}

// Message::Extract -- reads values of the type char. The name is invented.
bool Message::Extract(char *values, unsigned int count)
{
    return ExtractRaw(values, count, sizeof(*values));
}

// Message::Extract -- reads values of the type unsigned short. The name is invented.
bool Message::Extract(unsigned short *values, unsigned int count)
{
    return ExtractRaw(values, count, sizeof(*values));
}

// Message::Extract -- reads values of the type short. The name is invented.
bool Message::Extract(short *values, unsigned int count)
{
    return ExtractRaw(values, count, sizeof(*values));
}

// Message::Extract -- reads values of the type unsigned int. The name is invented.
bool Message::Extract(unsigned int *values, unsigned int count)
{
    return ExtractRaw(values, count, sizeof(*values));
}

// Message::Extract -- reads values of the type int. The name is invented.
bool Message::Extract(int *values, unsigned int count)
{
    return ExtractRaw(values, count, sizeof(*values));
}

// Message::Extract -- reads values of the type float. The name is invented.
bool Message::Extract(float *values, unsigned int count)
{
    return ExtractRaw(values, count, sizeof(*values));
}

// Message::Extract -- reads values of the type double. The name is invented.
bool Message::Extract(double *values, unsigned int count)
{
    return ExtractRaw(values, count, sizeof(*values));
}

// Message::Extract -- reads values of the type __int64. The name is invented.
bool Message::Extract(__int64 *values, unsigned int count)
{
    return ExtractRaw(values, count, sizeof(*values));
}

// Message::Extract -- reads values of the type unsigned __int64. The name is invented.
bool Message::Extract(unsigned __int64 *values, unsigned int count)
{
    return ExtractRaw(values, count, sizeof(*values));
}

// Message::operator>> -- reads a truth value from a byte. Message.cpp names the class.
Message &Message::operator>>(bool &value)
{
    unsigned char raw;
    ExtractRaw(&raw, 1, sizeof(raw));
    value = raw != 0;
    return *this;
}

// Message::operator>> -- reads a value of the type unsigned char. Message.cpp names the class.
Message &Message::operator>>(unsigned char &value)
{
    Extract(&value, 1);
    return *this;
}

// Message::operator>> -- reads a value of the type char. Message.cpp names the class.
Message &Message::operator>>(char &value)
{
    Extract(&value, 1);
    return *this;
}

// Message::operator>> -- reads a value of the type unsigned short. Message.cpp names the class.
Message &Message::operator>>(unsigned short &value)
{
    Extract(&value, 1);
    return *this;
}

// Message::operator>> -- reads a value of the type short. Message.cpp names the class.
Message &Message::operator>>(short &value)
{
    Extract(&value, 1);
    return *this;
}

// Message::operator>> -- reads a value of the type int. Message.cpp names the class.
Message &Message::operator>>(int &value)
{
    Extract(&value, 1);
    return *this;
}

// Message::operator>> -- reads a value of the type unsigned int. Message.cpp names the class.
Message &Message::operator>>(unsigned int &value)
{
    Extract(&value, 1);
    return *this;
}

// Message::operator>> -- reads a value of the type float. Message.cpp names the class.
Message &Message::operator>>(float &value)
{
    Extract(&value, 1);
    return *this;
}

// Message::operator>> -- reads a value of the type double. Message.cpp names the class.
Message &Message::operator>>(double &value)
{
    Extract(&value, 1);
    return *this;
}

// Message::operator>> -- reads a value of the type __int64. Message.cpp names the class.
Message &Message::operator>>(__int64 &value)
{
    Extract(&value, 1);
    return *this;
}

// Message::operator>> -- reads a value of the type unsigned __int64. Message.cpp names the class.
Message &Message::operator>>(unsigned __int64 &value)
{
    Extract(&value, 1);
    return *this;
}

// Message::operator>> -- reads a point in time. Message.cpp names the class.
Message &Message::operator>>(Time &value)
{
    Extract(&value, 1);
    return *this;
}

// Message::SetTarget -- notes who gets the message. The name is a guess.
void Message::SetTarget(const unsigned int &target)
{
    m_target = target;
}

// Message::GetTarget -- who gets the message. The name is a guess.
MessageTarget *Message::GetTarget()
{
    return &m_target;
}

// Message::IsLengthValid -- compares the length in front with the size of the buffer. The name is invented.
bool Message::IsLengthValid() const
{
    return GetWrittenLength() == m_pBuffer->GetSize() - sizeof(unsigned int);
}

// Message::Rewind -- goes back to the first value. The name is invented.
void Message::Rewind()
{
    m_result = Result(RESULT_SUCCESS);
    m_position = sizeof(unsigned int);
}

// Message::UpdateLength -- writes the length in front. The name is invented.
void Message::UpdateLength()
{
    if (g_bSwapByteOrder) {
        unsigned int length = m_pBuffer->GetSize() - sizeof(unsigned int);
        WriteSwapped4(&length, m_pBuffer->GetData());
    } else {
        *(unsigned int *)m_pBuffer->GetData() = m_pBuffer->GetSize() - sizeof(unsigned int);
    }
}

// Message::AppendRaw -- writes numbers of 1, 2, 4 or 8 bytes. The name is invented.
void Message::AppendRaw(const void *data, unsigned int count, unsigned int size)
{
    if (g_bSwapByteOrder && size > 1) {
        for (unsigned int i = 0; i < count; i++) {
            void *number = 0;
            unsigned __int64 swapped8;
            unsigned int swapped4;
            unsigned short swapped2;
            switch (size) {
            case 8:
                number = &swapped8;
                WriteSwapped8(data, number);
                break;
            case 4:
                number = &swapped4;
                WriteSwapped4(data, number);
                break;
            case 2:
                number = &swapped2;
                WriteSwapped2(data, number);
                break;
            }
            m_pBuffer->Append(number, size, Buffer::AT_END);
            data = (const char *)data + size;
        }
    } else {
        m_pBuffer->Append(data, count * size, Buffer::AT_END);
    }
    if (!m_bLengthFixed) {
        UpdateLength();
    }
}

// Message::Append -- writes the first truth value as bytes. The name is invented.
void Message::Append(const bool *values, unsigned int count)
{
    unsigned char raw = *values;
    AppendRaw(&raw, count, sizeof(raw));
}

// Message::Append -- writes a point in time. The name is invented.
void Message::Append(const Time *times, unsigned int count)
{
    unsigned __int64 milliseconds = times->GetValue();
    AppendRaw(&milliseconds, count, sizeof(milliseconds));
}

// Message::Append -- writes values of the type unsigned char. The name is invented.
void Message::Append(const unsigned char *values, unsigned int count)
{
    AppendRaw(values, count, sizeof(*values));
}

// Message::Append -- writes values of the type char. The name is invented.
void Message::Append(const char *values, unsigned int count)
{
    AppendRaw(values, count, sizeof(*values));
}

// Message::Append -- writes values of the type unsigned short. The name is invented.
void Message::Append(const unsigned short *values, unsigned int count)
{
    AppendRaw(values, count, sizeof(*values));
}

// Message::Append -- writes values of the type short. The name is invented.
void Message::Append(const short *values, unsigned int count)
{
    AppendRaw(values, count, sizeof(*values));
}

// Message::Append -- writes values of the type unsigned int. The name is invented.
void Message::Append(const unsigned int *values, unsigned int count)
{
    AppendRaw(values, count, sizeof(*values));
}

// Message::Append -- writes values of the type int. The name is invented.
void Message::Append(const int *values, unsigned int count)
{
    AppendRaw(values, count, sizeof(*values));
}

// Message::Append -- writes values of the type float. The name is invented.
void Message::Append(const float *values, unsigned int count)
{
    AppendRaw(values, count, sizeof(*values));
}

// Message::Append -- writes values of the type double. The name is invented.
void Message::Append(const double *values, unsigned int count)
{
    AppendRaw(values, count, sizeof(*values));
}

// Message::Append -- writes values of the type __int64. The name is invented.
void Message::Append(const __int64 *values, unsigned int count)
{
    AppendRaw(values, count, sizeof(*values));
}

// Message::Append -- writes values of the type unsigned __int64. The name is invented.
void Message::Append(const unsigned __int64 *values, unsigned int count)
{
    AppendRaw(values, count, sizeof(*values));
}

// Message::operator<< -- writes a value of the type unsigned char. Message.cpp names the class.
Message &Message::operator<<(unsigned char value)
{
    AppendRaw(&value, 1, sizeof(value));
    return *this;
}

// Message::operator<< -- writes a truth value as a byte. Message.cpp names the class.
Message &Message::operator<<(bool value)
{
    unsigned char raw = value;
    AppendRaw(&raw, 1, sizeof(raw));
    return *this;
}

// Message::operator<< -- writes a value of the type char. Message.cpp names the class.
Message &Message::operator<<(char value)
{
    AppendRaw(&value, 1, sizeof(value));
    return *this;
}

// Message::operator<< -- writes a value of the type unsigned short. Message.cpp names the class.
Message &Message::operator<<(unsigned short value)
{
    AppendRaw(&value, 1, sizeof(value));
    return *this;
}

// Message::operator<< -- writes a value of the type short. Message.cpp names the class.
Message &Message::operator<<(short value)
{
    AppendRaw(&value, 1, sizeof(value));
    return *this;
}

// Message::operator<< -- writes a value of the type unsigned int. Message.cpp names the class.
Message &Message::operator<<(unsigned int value)
{
    AppendRaw(&value, 1, sizeof(value));
    return *this;
}

// Message::operator<< -- writes a value of the type int. Message.cpp names the class.
Message &Message::operator<<(int value)
{
    AppendRaw(&value, 1, sizeof(value));
    return *this;
}

// Message::operator<< -- writes a value of the type float. Message.cpp names the class.
Message &Message::operator<<(float value)
{
    AppendRaw(&value, 1, sizeof(value));
    return *this;
}

// Message::operator<< -- writes a value of the type double. Message.cpp names the class.
Message &Message::operator<<(double value)
{
    Append(&value, 1);
    return *this;
}

// Message::operator<< -- writes a value of the type __int64. Message.cpp names the class.
Message &Message::operator<<(__int64 value)
{
    Append(&value, 1);
    return *this;
}

// Message::operator<< -- writes a value of the type unsigned __int64. Message.cpp names the class.
Message &Message::operator<<(unsigned __int64 value)
{
    Append(&value, 1);
    return *this;
}

// Message::operator<< -- writes a point in time. Message.cpp names the class.
Message &Message::operator<<(Time value)
{
    Append(&value, 1);
    return *this;
}

// Message::operator<< -- writes a whole message with its length. Message.cpp names the class.
Message &Message::operator<<(const Message &message)
{
    Buffer *buffer = message.m_pBuffer;
    unsigned int size = buffer->GetSize();
    unsigned char *data = buffer->GetData();
    AppendRaw(data, size, 1);
    return *this;
}

// Message::ExtractString -- reads a text that was sent in the Windows code page. The name is invented.
bool Message::ExtractString(wchar_t *text, unsigned short capacity)
{
    unsigned short size;
    if (ExtractRaw(&size, 1, sizeof(size)) && size > 0) {
        int length = size;
        char *narrow = AllocateArray<char>(length, L"Message.cpp", 0x172);
        bool succeeded = ExtractRaw(narrow, length, 1);
        if (capacity < length) {
            narrow[capacity - 1] = 0;
        }
        NarrowToWide(narrow, text, capacity);
        text[capacity - 1] = 0;
        ReleaseArray(narrow);
        if (capacity < size) {
            succeeded = false;
            m_result = Result(RESULT_TEXT_TOO_LONG);
        }
        return succeeded;
    }
    return false;
}

// Message::operator>> -- reads a whole message into another one. Message.cpp names the class.
Message &Message::operator>>(Message &content)
{
    unsigned int length = *(unsigned int *)(m_pBuffer->GetData() + m_position);
    unsigned char *data = m_pBuffer->GetData() + m_position + sizeof(length);
    content.AppendRaw(data, length, 1);
    m_position += sizeof(length) + length;
    return *this;
}

// Message::Message -- reads the message in a buffer. Message.cpp names the class.
Message::Message(Buffer *buffer)
{
    unk_20 = 0;
    m_source = 0;
    m_pSource = 0;
    m_result = Result(RESULT_SUCCESS);
    m_position = sizeof(unsigned int);
    m_pBuffer = buffer;
    m_pBuffer->AddReference();
    m_time = 0;
    m_result = Result(RESULT_SUCCESS);
    m_bLengthFixed = true;
}

// Message::Reset -- makes the message empty. The name is invented.
void Message::Reset()
{
    Rewind();
    if (m_pBuffer == 0) {
        m_pBuffer = new (L"Message.cpp", 0x48) Buffer(0x400);
    } else {
        m_pBuffer->Clear();
    }
    *this << 0u;
    UpdateLength();
    m_time = 0;
    m_result = Result(RESULT_SUCCESS);
    m_bLengthFixed = false;
}

// Message::Clear -- makes the message empty. The name is invented.
void Message::Clear()
{
    Reset();
}

// Message::AppendString -- writes a text in the Windows code page. The name is invented.
bool Message::AppendString(const wchar_t *text, unsigned int capacity, unsigned int length)
{
    if (text != 0) {
        if (capacity > 0x10000) {
            capacity = 0x10000;
        }
        if (length > capacity - 1) {
            m_result = Result(RESULT_TEXT_TOO_LONG);
            return false;
        }
        length++;
        char *narrow = AllocateArray<char>(length, L"Message.cpp", 0xeb);
        WideToNarrow(text, narrow, length);
        narrow[length - 1] = 0;
        *this << (unsigned short)length;
        AppendRaw(narrow, length, 1);
        ReleaseArray(narrow);
    }
    return true;
}

// Message::AppendContent -- writes another message without its length. The name is invented.
void Message::AppendContent(const Message &message)
{
    Buffer *buffer = message.m_pBuffer;
    unsigned int size = buffer->GetSize() - sizeof(unsigned int);
    unsigned char *data = buffer->GetData() + sizeof(unsigned int);
    AppendRaw(data, size, 1);
}

// Message::Message -- makes an empty message. Message.cpp names the class.
Message::Message()
{
    unk_20 = 0;
    m_source = 0;
    m_pSource = 0;
    m_pBuffer = 0;
    m_bLengthFixed = false;
    Reset();
}

// Message::AppendString -- writes a whole text. The name is invented.
void Message::AppendString(const wchar_t *text)
{
    if (text != 0) {
        unsigned int length = wcslen(text);
        AppendString(text, length + 1, length);
    }
}

// Message::AppendString -- writes a text when it fits. The name is invented.
bool Message::AppendString(const wchar_t *text, unsigned int capacity)
{
    return AppendString(text, capacity, wcslen(text));
}

} // namespace Quazal
