// prudp_end_point_connect.cpp -- opens a connection of the reliable transport
#include "prudp_end_point.h"

#include "job_scheduler.h"
#include "timeout.h"

namespace Quazal {

// PRUDPEndPoint::Connect -- waits for the result when there is no callback. The name is invented.
Result PRUDPEndPoint::Connect(Buffer *data, Buffer *answer, PendingRequest::Callback callback,
    const CallbackData &callbackData, unsigned int milliseconds)
{
    if (milliseconds == Timeout::NEVER) {
        milliseconds = 10000000;
    }
    if (!IsOpen() && m_state != STATE_DISCONNECTED) {
        return Result(RESULT_WRONG_STATE);
    }
    if (!IsConnecting() && !IsConnected()) {
        m_bConnectSent = false;
        SetState(STATE_CONNECTING);
        m_request.Set(data, answer, callback, callbackData);
        m_pSyn->GetResendTimeout()->SetExpiry((int)milliseconds);
        m_pSyn->SetAddress(m_address);
        Transmit(m_pSyn);
        if (callback == 0) {
            Timeout timeout(50, milliseconds);
            timeout.FailWhenExceeded();
            while (IsConnecting()) {
                Scheduler::RunAllPeriodicJobs();
                if (!timeout.Wait(L"PRUDPEndPoint.cpp", 0x97, L"IsConnecting()")) {
                    break;
                }
            }
            m_request.Clear();
            if (!IsConnected()) {
                SetState(STATE_DISCONNECTED);
                return Result(RESULT_CONNECTION_TIMEOUT);
            }
        }
        return Result(RESULT_SUCCESS);
    }
    return Result(RESULT_WRONG_STATE);
}

} // namespace Quazal
