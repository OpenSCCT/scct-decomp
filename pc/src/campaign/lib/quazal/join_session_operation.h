// join_session_operation.h -- a station joins the session
#ifndef CAMPAIGN_QUAZAL_JOIN_SESSION_OPERATION_H
#define CAMPAIGN_QUAZAL_JOIN_SESSION_OPERATION_H

#include "object_operation.h"
#include "station_definition.h"

namespace Quazal {

// Something that happens to the session. The names are invented.
class SessionOperation : public Operation {
public:
    SessionOperation(DOHandle station);                                                 // 0x4ae3a0

    void Begin();                                                                       // 0x4ae350
    void End();                                                                         // 0x4ae370
};

// A station leaves the session. The names are invented.
class LeaveSessionOperation : public SessionOperation {
public:
    LeaveSessionOperation(Station *station);                                            // 0x4b1760
    virtual ~LeaveSessionOperation();
    virtual int GetKind();
    virtual const wchar_t *GetName();

private:
    DORefOf<Station, StationClass> m_station;   // +0x10
};

// A station joins the session. Its own text gives the name.
class JoinSessionOperation : public SessionOperation {
public:
    enum Decision { DECISION_NONE = 0, DECISION_POSTPONED = 1, DECISION_APPROVED = 2, DECISION_DENIED = 3 };

    JoinSessionOperation(Station *station);                                             // 0x49bda0
    virtual ~JoinSessionOperation();
    virtual int GetKind();                                                              // slot 1: 0x49bdf0
    virtual const wchar_t *GetName();                                                   // slot 2: 0x49be00
    virtual void Trace();                                                               // slot 3: 0x49bde0

    void Approve();                                                                     // 0x49bd40
    void Deny();                                                                        // 0x49bd50
    void Postpone(unsigned int milliseconds);                                           // 0x49bd60

    // Lets the program decide. The name is invented.
    static void Decide(JoinSessionOperation *operation);                                // 0x480010

    // GetDecision -- the name is invented.
    Decision GetDecision() const { return m_decision; }

    // GetDelay -- how long the decision has to wait, in milliseconds. The name is invented.
    unsigned int GetDelay() const { return m_delay; }

private:
    DORefOf<Station, StationClass> m_station;   // +0x10
    Decision m_decision;                        // +0x1c
    unsigned int m_delay;                       // +0x20
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_JOIN_SESSION_OPERATION_H
