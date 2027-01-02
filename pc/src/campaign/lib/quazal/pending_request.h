// pending_request.h -- a connection that is being made or closed, with the callback that hears the result
#ifndef CAMPAIGN_QUAZAL_PENDING_REQUEST_H
#define CAMPAIGN_QUAZAL_PENDING_REQUEST_H

#include "buffer.h"
#include "result_class.h"

namespace Quazal {

class EndPoint;

// What the owner of a callback gets back. The name is invented.
struct CallbackData {
    CallbackData(void *pointer) : m_pointer(pointer) {}

    void *m_pointer;
};

// The names of the class and of its members are invented.
class PendingRequest {
public:
    typedef void (*Callback)(EndPoint *endPoint, Result result, CallbackData &data);

    PendingRequest() : m_callbackData(0)                                                    // 0x4e7420
    {
        m_pData = 0;
        m_pAnswer = 0;
        m_callback = 0;
    }
    ~PendingRequest() { Clear(); }                                                          // 0x4e7430

    void Clear();                                                                           // 0x4e73f0
    void Set(Buffer *data, Buffer *answer, Callback callback, const CallbackData &callbackData)     // 0x4e7460
    {
        if (data != 0) {
            m_pData = (Buffer *)data->AddReference();
        } else {
            m_pData = 0;
        }
        m_pAnswer = answer;
        m_callback = callback;
        m_callbackData = callbackData;
    }
    bool IsSet() const { return m_callback != 0; }                                          // 0x4e74a0
    Buffer *GetData() const { return m_pData; }
    Buffer *GetAnswer() const { return m_pAnswer; }
    void SetAnswer(Buffer *answer) { m_pAnswer = answer; }
    void Call(EndPoint *endPoint, Result result);                                           // 0x4e74e0

private:
    Buffer *m_pAnswer;              // +0x00: takes what the other station sends back
    Buffer *m_pData;                // +0x04: goes to the other station
    Callback m_callback;            // +0x08
    CallbackData m_callbackData;    // +0x0c
};

// PendingRequest::Clear -- releases the data.
inline void PendingRequest::Clear()
{
    if (m_pData != 0) {
        m_pData->ReleaseReference();
    }
    m_pData = 0;
    m_pAnswer = 0;
    m_callback = 0;
}

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_PENDING_REQUEST_H
