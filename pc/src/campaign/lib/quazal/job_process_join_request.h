// job_process_join_request.h -- the job that lets a station join the session
#ifndef CAMPAIGN_QUAZAL_JOB_PROCESS_JOIN_REQUEST_H
#define CAMPAIGN_QUAZAL_JOB_PROCESS_JOIN_REQUEST_H

#include "authentication_info.h"
#include "end_point.h"
#include "station_definition.h"
#include "step_sequence_job.h"
#include "system_component.h"

namespace Quazal {

class JoinSessionOperation;

// The texts of the job name the class and its steps. The other names are invented.
class JobProcessJoinRequest : public StepSequenceJob {
public:
    JobProcessJoinRequest(EndPoint *endPoint, AuthenticationInfo *info,
        StationIdentification *identification);                                         // 0x4d9b80
    virtual ~JobProcessJoinRequest();                                                   // slot 0
    virtual void Trace(unsigned int kinds) const;                                       // slot 5: 0x4d9010
    virtual void CheckStep();                                                           // slot 8: 0x4d9280

private:
    void JoinSuccess();                                                                 // 0x4d8f60
    void AddStationToSession();                                                         // 0x4d9060
    void JoinDenied();                                                                  // 0x4d90d0
    void JoinFailed();                                                                  // 0x4d9150
    void CompleteConnection(Result result);                                             // 0x4d91b0
    void WaitForParticipating();                                                        // 0x4d91f0
    static void OnConnected(EndPoint *endPoint, Result result, EndPoint::CallbackData &data);   // 0x4d9300
    void DuplicateOnSessionMaster();                                                    // 0x4d93c0
    void MigrateStation();                                                              // 0x4d94c0
    void WelcomeStation();                                                              // 0x4d9520
    void CompleteConnection();                                                          // 0x4d9690
    void InitiateConnection();                                                          // 0x4d96e0
    void ApproveJoinOperation();                                                        // 0x4d97c0
    void CreateStation();                                                               // 0x4d9890
    void AuthenticateRequest();                                                         // 0x4d99d0
    void CheckStationState();                                                           // 0x4d9a70
    void ReceivedRequest();                                                             // 0x4d9b60

    static unsigned int s_connectTimeout;       // 0x111ca7b0: invented name

    bool m_bJoining;                            // +0x78
    EndPoint *m_pEndPoint;                      // +0x7c
    AuthenticationInfo *m_pInfo;                // +0x80
    StationIdentification *m_pIdentification;   // +0x84
    DORefOf<Station, StationClass> m_station;   // +0x88
    JoinSessionOperation *m_pOperation;         // +0x94
    ComponentUse m_componentUse;                // +0x98
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_JOB_PROCESS_JOIN_REQUEST_H
