// fetch_context.h -- the call that asks for a copy of an object
#ifndef CAMPAIGN_QUAZAL_FETCH_CONTEXT_H
#define CAMPAIGN_QUAZAL_FETCH_CONTEXT_H

#include "do_call_context.h"

namespace Quazal {

// Asks the master of an object for a copy. The names are invented.
class FetchContext : public MessageCallContext {
public:
    FetchContext(DOHandle station, bool synchronous);                                   // 0x4b7c80
    virtual ~FetchContext();                                                            // slot 0: 0x4b7cc0
    virtual void ProcessResponse(Response response, State *state, ResultCode *code);    // slot 6: 0x4b7d30
    virtual void unk_slot_8(int value);                                                 // slot 8: 0x4b7d80
    virtual int GetKind() { return KIND_FETCH; }                                        // slot 9: 0x4b7cb0

    void RemoveOnFailure();                                                             // 0x4b7d20
    bool Begin(DOHandle object);                                                        // 0x4b7db0
    bool Fetch(DOHandle object);                                                        // 0x4b7f30

private:
    bool m_bRemoveOnFailure;        // +0xa0
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_FETCH_CONTEXT_H
