// do_protocol.h -- the protocol that makes copies of objects on other stations
#ifndef CAMPAIGN_QUAZAL_DO_PROTOCOL_H
#define CAMPAIGN_QUAZAL_DO_PROTOCOL_H

#include "buffer.h"
#include "do_handle.h"
#include "duplication_protocol.h"
#include "list.h"
#include "protocol.h"

namespace Quazal {

// The numbers of the calls. The names are invented.
enum DOProtocolMethod {
    METHOD_MIGRATE = 1,
    METHOD_CREATE = 2,
    METHOD_CREATE_FOR_MIGRATION = 3,
    METHOD_RESPONSE = 0x8000            // is added for the answer
};

// Makes the calls. The names are invented.
class DOProtocolClient : public ClientProtocol {
public:
    virtual void ExtractResults(Message *message, CallContext *context);                // slot 22: 0x4bc860

    // 0x4bcbd0
    bool Migrate(DuplicationProtocol *context, const unsigned short &callId, const DOHandle &source,
        const DOHandle &object, const DOHandle &station, const unsigned char &generation, List<DOHandle> *duplicas);
    // 0x4bcd20
    bool Create(DuplicationProtocol *context, const DOHandle &object, const DOHandle &master,
        const unsigned char &generation, Buffer *data);
    // 0x4bce60
    bool CreateForMigration(DuplicationProtocol *context, const unsigned short &callId, const DOHandle &object,
        const DOHandle &master, const unsigned char &generation, Buffer *data, List<DOHandle> *duplicas);
};

// Answers the calls. The names are invented.
class DOProtocolServer : public ServerProtocol {
public:
    virtual void Dispatch(Message *request, Message *response, bool *handled, EndPoint *endPoint);
                                                                                        // slot 22: 0x4bd240
    virtual void OnMigrate(const unsigned short &callId, const DOHandle &source, const DOHandle &object,
        const DOHandle &station, const unsigned char &generation, List<DOHandle> *duplicas) = 0;    // slot 23
    virtual void OnCreate(const DOHandle &object, const DOHandle &master, const unsigned char &generation,
        Buffer *data) = 0;                                                              // slot 24
    virtual void OnCreateForMigration(const unsigned short &callId, const DOHandle &object, const DOHandle &master,
        const unsigned char &generation, Buffer *data, List<DOHandle> *duplicas) = 0;   // slot 25

private:
    static void AnswerMigrate(Message *request, Message *response, DOProtocolServer *server);   // 0x4bd050
    static void AnswerCreate(Message *request, Message *response, DOProtocolServer *server);    // 0x4bc7a0
    // 0x4bd120
    static void AnswerCreateForMigration(Message *request, Message *response, DOProtocolServer *server);
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_DO_PROTOCOL_H
