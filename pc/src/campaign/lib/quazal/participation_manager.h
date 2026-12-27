// participation_manager.h -- the stations that take part in a session and their addresses
#ifndef CAMPAIGN_QUAZAL_PARTICIPATION_MANAGER_H
#define CAMPAIGN_QUAZAL_PARTICIPATION_MANAGER_H

#include "end_point.h"
#include "list.h"
#include "root_object.h"

namespace Quazal {

// One of the stations. The name is invented.
struct Participant;

// ParticipationManager.cpp names the class. The members' names are invented.
class ParticipationManager : public RootObject {
public:
    ParticipationManager();                                                             // 0x4d6540
    virtual ~ParticipationManager();                                                    // slot 0: 0x4d6770

    bool Remove(EndPoint *endPoint);                                                    // 0x4d65c0
    void Write(Message *message);                                                       // 0x4d6470
    bool Add(EndPoint *endPoint, Message *message);                                     // 0x4d68c0

private:
    List<Participant *> m_participants;     // +0x04
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_PARTICIPATION_MANAGER_H
