// connect_end_point_job.h -- connects to a station by one of its addresses, from JobConnectEndPoint.cpp
#ifndef CAMPAIGN_QUAZAL_CONNECT_END_POINT_JOB_H
#define CAMPAIGN_QUAZAL_CONNECT_END_POINT_JOB_H

#include "connection_manager_base.h"
#include "step_job.h"

namespace Quazal {

#pragma pack(push, 4)

// The texts of the job name the class and its steps. The other names are invented.
class JobConnectEndPoint : public StepSequenceJob {
public:
    JobConnectEndPoint(ConnectionManager *manager, unsigned int callId, Buffer *data, Buffer *answer,
        const List<StationURL> &urls, EndPoint **result, Time deadline);                // 0x4ea5c0
    virtual ~JobConnectEndPoint();                                                      // slot 0
    virtual void CheckResume();                                                         // slot 4: 0x4e9cf0
    virtual void Trace(unsigned int kinds) const;                                       // slot 5: 0x4e9c70
    virtual void CheckStep();                                                           // slot 8: 0x4ea040

private:
    bool IsCancelled();                                                                 // 0x4e9ca0
    void SetConnectionResult(Result result);                                            // 0x4e9c20
    static void OnConnected(EndPoint *endPoint, Result result, EndPoint::CallbackData &data);   // 0x4e9d40
    bool UpdateCurrentURL();                                                            // 0x4e9df0
    void EndCall(CallContext::State state, Result result);                              // 0x4e9ec0

    void ConnectionFailed();                                                            // 0x4e9f20
    void ConnectionCancelled();                                                         // 0x4e9f70
    void ConnectionSucceeded();                                                         // 0x4e9fc0
    void SelectConnectionTechnique();                                                   // 0x4ea0a0
    void ProcessConnectionResult();                                                     // 0x4ea120
    void SortURLs();                                                                    // 0x4ea280
    void TryCurrentURL();                                                               // 0x4ea2e0
    void PrepareNATTraversal();                                                         // 0x4ea420
    void TestCurrentURL();                                                              // 0x4ea470
    void CheckForUpdatedURL();                                                          // 0x4ea550
    void TryConnectViaURLs();                                                           // 0x4ea5a0

    ComponentUse m_componentUse;    // +0x78
    EndPoint *m_pEndPoint;          // +0x84
    Result m_result;                // +0x88
    ConnectionManager *m_pManager;  // +0x94
    Time m_deadline;                // +0x98
    unsigned int m_timeout;         // +0xa0: for each of the addresses
    List<Step> m_techniques;        // +0xa4
    List<StationURL>::iterator m_url;   // +0xb4
    unsigned int unk_b8;            // +0xb8
    CallContext m_call;             // +0xbc
    unsigned int m_callId;          // +0x118
    Buffer *m_pData;                // +0x11c
    Buffer *m_pAnswer;              // +0x120
    List<StationURL> m_urls;        // +0x124
    EndPoint **m_ppResult;          // +0x134
};

#pragma pack(pop)

// GetTimeLeft -- how many milliseconds it is until then. The name is invented.
unsigned int GetTimeLeft(Time deadline);                                                // 0x496320

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_CONNECT_END_POINT_JOB_H
