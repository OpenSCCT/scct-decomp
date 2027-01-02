// io_completion.h -- a transfer that Windows carries out in the background
#ifndef CAMPAIGN_QUAZAL_IO_COMPLETION_H
#define CAMPAIGN_QUAZAL_IO_COMPLETION_H

#include "buffer.h"
#include "inet_address.h"
#include "root_object.h"
#include "socket_api.h"

namespace Quazal {

// A buffer that is 0 from the start. The names are invented.
class BufferPointer {
public:
    BufferPointer() : m_pBuffer(0) {}
    BufferPointer &operator=(Buffer *buffer)
    {
        m_pBuffer = buffer;
        return *this;
    }
    operator Buffer *() const { return m_pBuffer; }

private:
    Buffer *m_pBuffer;              // +0x00
};

// IOCompletionNotifier.cpp gives the word. The names of the members are invented.
class IOCompletion : public RootObject {
public:
    enum State {
        STATE_IDLE = 0,
        STATE_PENDING = 1,
        STATE_COMPLETE = 2
    };

    IOCompletion()                                                                          // 0x4e5fe0
    {
        m_data = 0;
        m_transferred = 0;
        m_error = 0;
        m_bSending = false;
        m_state = STATE_IDLE;
        unk_3c = 0;
        m_pBuffer = 0;
    }
    ~IOCompletion() {}

    void SetData(unsigned char *data, unsigned int size)                                    // 0x4e5210
    {
        m_data = data;
        m_size = size;
        if (data != 0) {
            m_buffers.buf = (char *)data;
            m_buffers.len = size;
        }
    }
    bool IsComplete() const { return m_state == STATE_COMPLETE; }                           // 0x4e5240
    void SetIdle() { m_state = STATE_IDLE; }                                                // 0x4e5250
    void SetComplete() { m_state = STATE_COMPLETE; }                                        // 0x4e5e40
    void SetEvent(WSAEVENT event) { m_overlapped.hEvent = event; }                          // 0x4e5e50
    void SetPending() { m_state = STATE_PENDING; }                                          // 0x4e6280
    WSABUF *GetBuffers() { return &m_buffers; }                                             // 0x4e62a0

    WSAEVENT GetEvent() const { return m_overlapped.hEvent; }
    WSAOVERLAPPED *GetOverlapped() { return &m_overlapped; }
    Buffer *GetBuffer() const { return m_pBuffer; }
    void SetBuffer(Buffer *buffer) { m_pBuffer = buffer; }
    unsigned int GetTransferred() const { return m_transferred; }
    unsigned long *GetTransferredCounter() { return &m_transferred; }
    void SetTransferred(unsigned int size) { m_transferred = size; }
    void SetError(int error) { m_error = error; }
    void SetSending(bool bSending) { m_bSending = bSending; }
    InetAddress *GetAddress() const { return m_pAddress; }
    void SetAddress(InetAddress *address) { m_pAddress = address; }

private:
    unsigned char *m_data;          // +0x00
    unsigned int m_size;            // +0x04
    unsigned long m_transferred;    // +0x08: bytes that have been sent or received
    int m_error;                    // +0x0c: of Windows
    bool m_bSending;                // +0x10
    InetAddress *m_pAddress;        // +0x14: of the other station
    unsigned char m_state;          // +0x18
    BufferPointer m_pBuffer;        // +0x1c
    WSAOVERLAPPED m_overlapped;     // +0x20
    WSABUF m_buffers;               // +0x34
    unsigned int unk_3c;            // +0x3c
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_IO_COMPLETION_H
