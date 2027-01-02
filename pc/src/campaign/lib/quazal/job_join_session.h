// job_join_session.h -- the job that makes this station a part of a session, from JobJoinSession.cpp
#ifndef CAMPAIGN_QUAZAL_JOB_JOIN_SESSION_H
#define CAMPAIGN_QUAZAL_JOB_JOIN_SESSION_H

#include "do_handle.h"
#include "message.h"

namespace Quazal {

// JobJoinSession.cpp names the class. The members' names are invented.
class JobJoinSession {
public:
    void OnAccepted(unsigned char answer, DOHandle station, DOHandle master);           // 0x4b5100
    void OnRefused(unsigned char answer);                                               // 0x4b5170
    void OnParticipants(Message *message, bool known);                                  // 0x4b52d0
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_JOB_JOIN_SESSION_H
