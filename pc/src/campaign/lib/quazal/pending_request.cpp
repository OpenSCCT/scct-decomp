// pending_request.cpp -- tells the owner of a request what has become of it
#include "pending_request.h"

namespace Quazal {

// PendingRequest::Call -- the request is over before its callback runs. The name is invented.
void PendingRequest::Call(EndPoint *endPoint, Result result)
{
    Callback callback = m_callback;
    Clear();
    callback(endPoint, result, m_callbackData);
}

} // namespace Quazal
