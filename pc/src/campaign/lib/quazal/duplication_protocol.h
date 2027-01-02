// duplication_protocol.h -- the messages that make a copy of an object on another station
#ifndef CAMPAIGN_QUAZAL_DUPLICATION_PROTOCOL_H
#define CAMPAIGN_QUAZAL_DUPLICATION_PROTOCOL_H

#include "call_context.h"
#include "duplicated_object.h"
#include "message.h"
#include "vector.h"

namespace Quazal {

// Writes the messages that carry a new object to another station. The names are invented.
class DuplicationProtocol : public CallContext {
public:
    DuplicationProtocol();                                                              // 0x4bc680
    virtual ~DuplicationProtocol();                                                     // slot 0: 0x4bc580
    virtual void OnStateChange(State oldState, State newState);                         // slot 4: 0x4bc620

    // 0x4bc9f0
    static bool WriteCreation(DuplicationProtocol *context, Message *message, const DOHandle &object,
        const DOHandle &master, const unsigned char &generation, Buffer *data);
    // 0x4bcad0
    static bool WriteCreationForMigration(DuplicationProtocol *context, Message *message,
        const unsigned short &callId, const DOHandle &object, const DOHandle &master,
        const unsigned char &generation, Buffer *data, List<DOHandle> *duplicas);

    // 0x4bc910
    static bool WriteMigration(DuplicationProtocol *context, Message *message, const unsigned short &callId,
        const DOHandle &source, const DOHandle &object, const DOHandle &station, const unsigned char &generation,
        List<DOHandle> *duplicas);

private:
    Vector<void *> m_results;       // +0x5c
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_DUPLICATION_PROTOCOL_H
